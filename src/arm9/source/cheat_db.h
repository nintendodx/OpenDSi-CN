// R4 usrcheat.dat. Never write to the database. Identity includes the ROM header CRC.
#pragma once
#include "../../cardeng/cheats.h"
#define CHEAT_DB "/_nds/TWiLightMenu/extras/usrcheat.dat"
#define CH_LIMIT 4096
typedef struct {
    const char *name,*note;
    const uint32_t *code;
    int parent,words,cost;
    bool folder,one,on;
} ChEntry;
typedef struct {
    char path[64]; unsigned char *data;
    uint32_t hash; int count; ChEntry *entries;
} ChList;

static uint32_t ch_crc(const unsigned char *s,size_t len)
{
    uint32_t c=~0u;
    while(len--) {
        c^=*s++;
        for(int j=0;j<8;j++) c=(c>>1)^((c&1)?0xedb88320u:0);
    }
    return c;
}
static uint32_t ch_word(const unsigned char *p)
{
    uint32_t x; memcpy(&x,p,4);return x;
}
// Restrict one frame to a bounded amount of work. Do not partially enable an unsupported item.
static int ch_cost(const uint32_t *p,int n)
{
    int cost=0,loop=0,reps=0;
    if (!n || (n&1) || n+2>AR_MAX) return 0;
    for(int j=0;j<n;j+=2) {
        unsigned a=p[j],sub=a>>24,op=a>>28,v=p[j+1];
        // Each item starts with offset zero. Reject a known-invalid first write.
        if (!j && op<=2 && !ar_area(a&0x0fffffffu,4u>>op)) return 0;
        ++cost;
        if (op<12) continue;
        if (sub==0xc0 && a==0xc0000000u && !loop && v<=512) { loop=cost;reps=v; }
        else if (sub==0xd1 || sub==0xd2) {
            if(loop) cost+=reps*(cost-loop);
            loop=0;
        } else if(sub!=0xd0 && (sub<0xd3 || sub>0xdc || (a&0xffffff))) return 0;
        if (cost>1024) return 0;
    }
    return loop || cost>=1024 ? 0 : cost;
}
static int ch_parse(ChList *l,size_t size)
{
    const unsigned char *b=l->data,*end=b+size,*zero=memchr(b,0,size);
    if(!zero) return 0;
    size_t pos=(zero-b+4)&~3u;
    if(pos+36>size) return 0;
    unsigned n=ch_word(b+pos)&0xfffffff; pos+=36;
    if(!n || n>CH_LIMIT) return 0;
    l->entries=calloc(n,sizeof(ChEntry));
    if(!l->entries) return 0;
    l->count=n;
    int folder=-1,remaining=0;
    for(unsigned i=0;i<n;i++) {
        if(pos+4>size) return 0;
        ChEntry *e=l->entries+i;
        unsigned info=ch_word(b+pos),len=info&0xffffff;
        size_t next=pos+4+len*4;
        e->folder=(info&0x10000000)!=0;
        if (!e->folder && next>size) return 0;
        const unsigned char *limit=e->folder?end:b+next;
        const unsigned char *s=b+pos+4,*z=memchr(s,0,limit-s);
        if(!z) return 0;
        e->name=(const char*)s;e->note=(const char*)z+1;
        z=memchr(z+1,0,limit-z-1);
        if(!z) return 0;
        pos=(z-b+4)&~3u;
        e->parent=remaining?folder:-1;
        if(e->folder) {
            if(remaining || len>n-i-1) return 0;
            e->one=(info>>24)==0x11;folder=i;remaining=len;
        } else {
            if(pos+4>next) return 0;
            unsigned words=ch_word(b+pos);
            if(words>(next-pos-4)/4) return 0;
            e->code=(const uint32_t*)(b+pos+4);e->words=words;
            e->cost=ch_cost(e->code,e->words);
            pos=next;if(remaining) --remaining;
        }
    }
    return !remaining;
}
static void ch_free(ChList *l) { free(l->data);free(l->entries); }
static int ch_load(ChList *l,const char *path,bool menu)
{
    unsigned char h[512];
    FILE *f=fopen(path,"rb");
    if(!f) return -1;
    size_t got=fread(h,1,512,f);fclose(f);
    if(got!=512) return -1;
    uint32_t tid=ch_word(h+12),crc=ch_crc(h,512);
    snprintf(l->path,sizeof l->path,"/OpenDSi/%08lx-%08lx.cht",(unsigned long)tid,(unsigned long)crc);
    FILE *cfg=fopen(l->path,"rb");
    if(!menu && !cfg) return 0;
    unsigned char bits[4+CH_LIMIT/8]={0};
    size_t nb=0;
    if(cfg){ nb=fread(bits,1,sizeof bits,cfg);fclose(cfg); }
    f=fopen(CHEAT_DB,"rb");
    if(!f) return -2;
    int ret=-3;
    if(fread(h,1,256,f)!=256 || memcmp(h,"R4 CheatCode",12)) goto done;
    for(unsigned i=0;i<65536;i++) {
        if(fread(h,1,16,f)!=16) break;
        uint32_t pos=ch_word(h+8);
        if(!pos){ret=-4;break;}
        if(ch_word(h)!=tid || ch_word(h+4)!=crc) continue;
        if(ch_word(h+12) || fread(h,1,16,f)!=16 || ch_word(h+12)) break;
        unsigned stop=ch_word(h+8);
        if(!stop){if(fseek(f,0,SEEK_END)) break;stop=ftell(f);}
        if(pos>=stop || stop-pos>1024*1024 || fseek(f,pos,SEEK_SET)) break;
        unsigned size=stop-pos;
        l->data=malloc(size);
        if(!l->data || fread(l->data,1,size,f)!=size || !ch_parse(l,size)) break;
        l->hash=ch_crc(l->data,size);
        if(nb==4+(l->count+7)/8 && ch_word(bits)==l->hash)
            for(int k=0;k<l->count;k++) l->entries[k].on=l->entries[k].cost && (bits[4+k/8]&(1u<<(k%8)));
        ret=1;break;
    }
done: fclose(f);return ret;
}
static ar_program ch_program;
static int ch_pack(const ChList *l,ar_program *out)
{
    unsigned words=0,cost=0; int total=0,last=-1;
    for(int i=0;i<l->count;i++) {
        const ChEntry *e=&l->entries[i];
        if(!e->on) continue;
        if(!e->cost || words+e->words+2>AR_MAX || cost+e->cost+1>1024) return -1;
        if(e->parent>=0 && e->parent==last && l->entries[last].one) return -1;
        last=e->parent;cost+=e->cost+1;++total;
        // Prefix with the word count so the ARM7 can skip a failed item
        // without confusing an internal D2 loop terminator with its end.
        if(out) {
            out->words[words]=0xd2000000;
            out->words[words+1]=e->words;
            memcpy(out->words+words+2,e->code,e->words*4);
        }
        words+=e->words+2;
    }
    if(out)out->count=words;
    return total;
}
__attribute__((noinline)) static bool ch_save(const ChList *l)
{
    unsigned char bits[4+CH_LIMIT/8]={0};
    memcpy(bits,&l->hash,4);
    for(int i=0;i<l->count;i++) if(l->entries[i].on) bits[4+i/8]|=1u<<(i%8);
    FILE *f=fopen(l->path,"wb");
    if(!f)return false;
    size_t n=4+(l->count+7)/8;
    bool ok=fwrite(bits,1,n,f)==n;
    return fclose(f)==0 && ok;
}
