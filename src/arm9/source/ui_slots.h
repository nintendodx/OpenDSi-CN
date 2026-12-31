extern int gba_slot_action(int i,bool load);
__attribute__((noinline)) static int slot_list(const char *path,const u32 *dates)
{
    static row_t rows[6];
    memset(rows,0,sizeof rows);
    strcpy(rows[0].label,"继续游戏");
    for(int i=0;i<5;i++){
        row_t *r=&rows[i+1];
        snprintf(r->label,sizeof r->label,"存档位 %d",i+1);
        time_t t=dates[i];
        struct tm *tm=t>1?localtime(&t):NULL;
        if(tm) strftime(r->val,sizeof r->val,"%m/%d %H:%M",tm);
        else strcpy(r->val,t?"已保存":"空");
    }
    char title[96];
    snprintf(title,sizeof title,"%.91s",base(path));
    fit(&ui_font_s,title,220);
    memcpy(top_buf+TOP_H*256,bg_top+TOP_H*256,(168-TOP_H)*512);
    card(top_buf,8,47,240,100,12,false);
    text_mid(top_buf,&ui_font_m,128,61,28,"游戏已暂停",C_TEXT);
    text_mid(top_buf,&ui_font_s,128,98,24,title,C_SOFT);
    int sel=0,n=6;
    for(;;){
        int k=list_run("即时存档","A 选择     B 继续游戏",rows,&n,sel,NULL);
        if(k<=0){
            if(gba_slot_action(5,false))return 0;
            const char *msg[]={"无法写入临时进度","退出将丢失未保存的进度"};
            if(ask("空间不足或写入失败",msg,2,"返回","退出游戏")==1)return -1;
            continue;
        }
        sel=k;
        bool used=dates[k-1]!=0;
        const char *info[]={rows[k].label,rows[k].val};
        int op=ask("即时存档",info,2,"保存",used?"读取":NULL);
        if(op<0)continue;
        const char *warn[]={op?"读取后将回到此时的进度":"原有即时存档将被替换",op?"后续游戏存档也可能回退":rows[k].label};
        if(used && ask(op?"读取存档":"覆盖存档",warn,2,"取消",op?"读取":"覆盖")!=1)continue;
        if(gba_slot_action(k-1,op)){
            if(!op){const char *ok[]={"即时存档已保存"};ask("即时存档",ok,1,"继续游戏",NULL);}
            return op?2:1;
        }
        const char *err[]={op?"存档损坏或版本不匹配":"请检查 SD 卡剩余空间"};
        ask(op?"读取失败":"保存失败",err,1,"返回",NULL);
    }
}
int ui_slots(const char *path,const u32 *dates, u8 *scratch, u32 bytes)
{
    // The game is stopped. Borrow unused ROM pages until ui_close.
    bool old_nonet=ui_nonet;
    ui_nonet=true;
    cn_scratch=bytes>=CN_INDEX+(CN_PIN+CN_SLOTS)*CN_SIZE ? scratch : NULL;
    ui_video(); polled=false; ui_hints=0;
    top_home(); setBrightness(3,0);
    int result=slot_list(path,dates);
    while(keysHeld()&(KEY_X|KEY_A|KEY_B|KEY_TOUCH)){frame_wait();scanKeys();}
    ui_hints=1; ui_close();
    cn_scratch=NULL; ui_nonet=old_nonet;
    // Match video_init on initial launch. Do not leave the slot menu on the sub LCD.
    videoSetModeSub(MODE_0_2D);
    BG_PALETTE_SUB[0]=0;
    return result;
}
