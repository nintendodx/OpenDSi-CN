// Included after ui_setup.h. Share settings' card list, touch behavior and focus transitions.
static void ch_message(const char *s)
{
    const char *lines[]={s};
    ask("金手指",lines,1,"返回",NULL);
}
static char ch_game[100];
static void ch_info(const ChEntry *e)
{
    memcpy(top_buf+TOP_H*256,bg_top+TOP_H*256,(168-TOP_H)*512);
    text_mid(top_buf,&ui_font_s,128,25,16,ch_game,C_SOFT);
    card(top_buf,8,47,240,112,12,false);
    const char *s=e?e->name:"关闭本游戏的全部金手指";
    const char *note=e?e->note:"其他游戏保持不变";
    const char *state=!e?"本游戏":e->folder?(e->one?"单选分组":"多选分组"):
        !e->cost?"不支持":e->on?"已开启":"已关闭";
    int n=text_w(&ui_font_s,state)+20;
    rfill(top_buf,128-n/2,55,n,21,10,e && e->on?C_CYAN:C_PALE,31);
    text_mid(top_buf,&ui_font_s,128,55,21,state,e && e->on?C_WHITE:C_TEXT);
    int rows=0;
    char lines[4][100];bool muted[4];bool detail=false;
    while(rows<4 && (*s || *note)) {
        if(!*s){s=note;note="";detail=true;}
        const char *start=s;
        int w=0;
        while(*s && *s!='\n') {
            const char *next=s;
            unsigned c=cn_next(&next);
            w+=cn_adv(&ui_font_s,c);
            if(w>216 || next-start>95)break;
            s=next;
        }
        memcpy(lines[rows],start,s-start);lines[rows][s-start]=0;
        muted[rows++]=detail;
        if(*s=='\n')s++;
    }
    if(rows==4 && (*s || *note)) {
        strcat(lines[3],"...");
        fit(&ui_font_s,lines[3],216);
    }
    for(int k=0;k<rows;k++)
        text_mid(top_buf,&ui_font_s,128,116-9*rows+18*k,18,lines[k],muted[k]?C_SOFT:C_TEXT);
    top_rows(TOP_H,168);
}
static ChList *ch_active;
static int *ch_ids;
static void ch_focus(int row)
{
    int i=ch_ids[row];
    ch_info(i<0?NULL:&ch_active->entries[i]);
}
__attribute__((noinline)) static void ch_menu(const char *path)
{
    snprintf(ch_game,sizeof ch_game,"%.95s",base(path));
    char *ext=strrchr(ch_game,'.');if(ext)*ext=0;
    fit(&ui_font_s,ch_game,230);
    ChList l={0};
    int ok=ch_load(&l,path,true);
    if(ok!=1){
        ch_message(ok==-4?"此版本没有匹配的金手指":ok==-2?"未找到 usrcheat.dat":ok==-3?"无法解析金手指库":"无法读取游戏");
        ch_free(&l);return;
    }
    row_t *rows=calloc(l.count+1,sizeof(row_t));
    int *ids=malloc((l.count+1)*sizeof(int));
    int folder=-1,sel=0,back=0;
    bool changed=false;
    if(!rows || !ids){ch_message("可用内存不足");goto done;}
    ch_active=&l;ch_ids=ids;
    while(!polled) {
        int n=0,total=ch_pack(&l,NULL);
        if(folder<0) {
            ids[n]=-1;
            strcpy(rows[n].label,"全部关闭");
            snprintf(rows[n++].val,36,"%d 项已开",total);
        }
        for(int i=0;i<l.count;i++){
            ChEntry *e=l.entries+i;
            if(e->parent!=folder)continue;
            row_t *r=&rows[n];ids[n++]=i;
            char name[132];snprintf(name,sizeof(name),"%.126s",e->name);
            fit(&ui_font_s,name,149);
            if(strlen(name)>=sizeof r->label) {
                int cut=30;while(cut && ((unsigned char)name[cut]&192)==128)--cut;
                strcpy(name+cut,"...");
            }
            strcpy(r->label,name);
            if(e->folder) {
                int active=0,j=i+1;
                while(j<l.count && l.entries[j].parent==i)active+=l.entries[j++].on;
                snprintf(r->val,36,"%d/%d >",active,j-i-1);
            } else strcpy(r->val,!e->cost?"不支持":e->on?"开":"关");
        }
        char title[96];
        if(folder<0)strcpy(title,"金手指");
        else snprintf(title,sizeof title,"%s%.72s",l.entries[folder].one?"单选 ":"",l.entries[folder].name);
        fit(&ui_font_m,title,230);
        if(!n){folder=-1;sel=back;continue;}
        ch_listing=true;
        int k=list_run(title,"A 选择   左右翻页   B 返回",rows,&n,sel,NULL);
        ch_listing=false;
        if(k==-2)break;
        if(k<0) {
            if(folder<0)break;
            sel=back;folder=-1;continue;
        }
        sel=k;
        int id=ids[k];
        if(id<0) {
            if(total>0){
                const char *msg[]={"关闭本游戏的全部金手指？"};
                if(ask("全部关闭",msg,1,"取消","关闭")==1){
                    for(int j=0;j<l.count;j++)l.entries[j].on=false;
                    changed=true;
                }
            }
            continue;
        }
        ChEntry *e=l.entries+id;
        if(e->folder){back=sel;folder=id;sel=0;continue;}
        if(!e->cost){ch_message("此项含不支持的指令或过长");continue;}
        int previous=-1;
        if(!e->on && folder>=0 && l.entries[folder].one)
            for(int j=folder+1;j<l.count && l.entries[j].parent==folder;j++)
                if(l.entries[j].on){previous=j;l.entries[j].on=false;}
        e->on=!e->on;
        if(ch_pack(&l,NULL)<0){
            e->on=!e->on;
            if(previous>=0)l.entries[previous].on=true;
            ch_message("请先关闭部分金手指");
        } else changed=true;
    }
    if(changed && !ch_save(&l))ch_message("保存失败，请检查 SD 卡");
done:
    ch_active=NULL;ch_ids=NULL;
    free(ids);free(rows);ch_free(&l);
}
