// Snapshot only after gba_run returns. Restore only on a fresh core.
static u8 *snap;
static u32 snap_n, snap_capacity;
static bool snap_pause, slot_enabled;
// Same game, same run_common cache. Reserve its tail only during core rebuild.
static u8 *resume_data;
static u32 resume_n, resume_crc;
enum { RESERVE_PAGES=(GBA_STATE_MAX+PAGE-1)/PAGE };
#define RESUME_FILE "/OpenDSi/cn3-resume.tmpstate"
extern int ui_slots(const char *path, const u32 *dates, u8 *scratch, u32 bytes);
static bool slot_verify(const char *path)
{
    u8 *part=snap+GBA_STATE_MAX;
    FILE *f=fopen(path,"rb");
    if (!f) return false;
    u32 crc=0, tail=0, left=snap_n;
    while(left) {
        u32 n=left>4096?4096:left;
        if(fread(part,1,n,f)!=n || (left==snap_n && memcmp(part,snap,16))) break;
        crc=odsi_crc32(crc,part,n);
        left-=n;
        crash_main_beat++;
    }
    bool ok=!left && fread(&tail,1,4,f)==4 && tail==crc && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    return ok;
}
static bool slot_write(const char *path)
{
    char tmp[96],bak[96];
    snprintf(tmp,sizeof tmp,"%s.tmp",path);
    snprintf(bak,sizeof bak,"%.71s.bak",path);
    FILE *f=fopen(tmp,"wb");
    if(!f) return false;
    u32 crc=odsi_crc32(0,snap,snap_n);
    u32 pos=0;
    while(pos<snap_n){
        u32 n=snap_n-pos;
        if(n>16384)n=16384;
        if(fwrite(snap+pos,1,n,f)!=n)break;
        pos+=n;
        crash_main_beat++;
    }
    bool ok=pos==snap_n && fwrite(&crc,1,4,f)==4;
    if(fclose(f) || !ok || !slot_verify(tmp)) {remove(tmp);return false;}
    bool old=access(path,F_OK)==0;
    if(old) {
        remove(bak);
        if(rename(path,bak)) { remove(tmp);return false; }
    }
    if(rename(tmp,path)) {if(old)rename(bak,path);remove(tmp);return false;}
    if(old) remove(bak);
    return true;
}
static char slot_path[5][72];

int gba_slot_action(int i,bool load)
{
    if(i<0 || i>5 || (i==5 && load) || !snap || !snap_n)return 0;
    if(i==5 && snap_capacity >= (RESERVE_PAGES+4)*PAGE) {
        snprintf(gba_state_file,sizeof gba_state_file,"@memory");
        return 1;
    }
    bool wp=crash_wd_pause;
    crash_wd_pause=true;
    const char *p=i==5?RESUME_FILE:slot_path[i];
    bool ok=load?slot_verify(p):slot_write(p);
    if(ok)snprintf(gba_state_file,sizeof gba_state_file,"%s",p);
    crash_main_beat++;
    crash_wd_pause=wp;
    return ok;
}
static int slot_menu(const char *path)
{
    u32 dates[5]={0};
    u32 id=odsi_crc32(0,snap+8,4);
    id=odsi_crc32(id,path,strlen(path));
    // The launcher already created /OpenDSi for its logs and save journal.
    for(int i=0;i<5;i++){
        char *p=slot_path[i],bak[96];
        snprintf(p,72,"/OpenDSi/%08lx-%d.gst",(unsigned long)id,i+1);
        snprintf(bak,sizeof bak,"%.71s.bak",p);
        struct stat st;
        if(stat(p,&st) && (access(bak,F_OK) || rename(bak,p) || stat(p,&st))) continue;
        dates[i]=st.st_mtime?st.st_mtime:1;
    }
    // Keep both the snapshot and the 4 KiB verification buffer intact.
    const u32 offset=GBA_STATE_MAX+4096;
    if (snap_capacity<offset) return -1;
    int result=ui_slots(path,dates,snap+offset,snap_capacity-offset);
    if(result==0 && !strcmp(gba_state_file,"@memory")) {
        resume_n=snap_n;
        resume_crc=odsi_crc32(0,snap,snap_n);
        resume_data=snap+snap_capacity-RESERVE_PAGES*PAGE;
        memmove(resume_data,snap,snap_n);
    }
    return result;
}
