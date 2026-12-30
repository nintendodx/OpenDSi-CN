// Snapshot only after gba_run returns. Restore only on a fresh core.
static u8 *snap;
static u32 snap_n;
static bool snap_pause, snap_resume;
extern int ui_slots(const char *path, const u32 *dates);
static bool slot_verify(const char *path)
{
    static u8 part[4096];
    FILE *f=fopen(path,"rb");
    if (!f) return false;
    u32 crc=0, tail=0, left=snap_n;
    while(left) {
        u32 n=left>sizeof part?sizeof part:left;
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
    bool ok=fwrite(snap,1,snap_n,f)==snap_n && fwrite(&crc,1,4,f)==4;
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
static int slot_status;
int gba_slot_action(int i,bool load)
{
    if(i<0 || i>=5)return 0;
    bool wp=crash_wd_pause;
    crash_wd_pause=true;
    const char *p=slot_path[i];
    bool ok=load?slot_verify(p):slot_write(p);
    if(ok && load)snprintf(gba_state_file,sizeof gba_state_file,"%s",p);
    crash_main_beat++;
    crash_wd_pause=wp;
    return ok;
}
static void slot_menu(const char *path)
{
    u32 dates[5]={0};
    u32 id=odsi_crc32(0,snap+8,4);
    id=odsi_crc32(id,path,strlen(path));
    mkdir("/OpenDSi",0777);
    for(int i=0;i<5;i++){
        char *p=slot_path[i],bak[96];
        snprintf(p,72,"/OpenDSi/%08lx-%d.gst",(unsigned long)id,i+1);
        snprintf(bak,sizeof bak,"%.71s.bak",p);
        if(access(p,F_OK) && !access(bak,F_OK))rename(bak,p);
        struct stat st;
        if(!stat(p,&st))dates[i]=st.st_mtime?st.st_mtime:1;
    }
    slot_status=ui_slots(path,dates);
    snap_resume=slot_status!=2;
}
