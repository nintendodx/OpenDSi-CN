// DS games only. Validated value codes, no executable blocks or peripheral writes.
#pragma once
#define AR_MAX 1024u
typedef struct { uint32_t count, words[AR_MAX]; } ar_program;
#ifdef AR_RUNTIME
static inline int ar_area(uint32_t addr, unsigned bytes)
{
    return addr>=0x02000000u && addr<=0x02400000u-bytes && !(addr&(bytes-1));
}
__attribute__((noinline,optimize("Os"))) static void ar_tick(const ar_program *p)
{
    uint32_t off=0,data=0,loop=0,left=0,skip=0;
    unsigned budget=1024;
    for (unsigned i=0;i+1<p->count && budget--;i+=2) {
        uint32_t a=p->words[i],v=p->words[i+1], op=a>>28,sub=a>>24;
        uint32_t base=a&0xfffffff,addr=base+off;
        if (sub==0xd2 || sub==0xd1) {
            if (left) { --left; i=loop; continue; }
            if (sub==0xd2) off=data=skip=0;
            continue;
        }
        if (sub==0xd0) { if(skip) --skip; continue; }
        if (skip) { if(op>=3 && op<=10) ++skip; continue; }
        if (op<=2) {
            if (!ar_area(addr,4u>>op)) return;
            if (op==0) R32(addr)=v;
            else if (op==1) R16(addr)=v;
            else *(volatile uint8_t*)addr=v;
        } else if (op<=10) {
            addr=base?base:off;
            uint32_t x;
            if (op<7) { if(!ar_area(addr,4)) return; x=R32(addr); }
            else {
                if (!ar_area(addr,2) && addr!=0x04000130u && addr!=0x04000136u) return;
                x=R16(addr)&~(v>>16); v&=65535;
            }
            unsigned cmp=(op-3)&3;
            skip=!(cmp==0?v>x:cmp==1?v<x:cmp==2?v==x:v!=x);
        } else if (op==11) {
            if(!ar_area(addr,4)) return;
            off=R32(addr);
        } else if (sub==0xc0) { loop=i; left=v; }
        else if (sub==0xd3) off=v;
        else if (sub==0xd4) data+=v;
        else if (sub==0xd5) data=v;
        else if (sub==0xdc) off+=v;
        else {
            addr=off+v;
            unsigned k=sub>=0xd9?sub-0xd9:sub-0xd6;
            if(!ar_area(addr,4u>>k)) return;
            if (sub>=0xd9) data=k==0?R32(addr):k==1?R16(addr):*(volatile uint8_t*)addr;
            else {
                if (!k) R32(addr)=data;
                else if (k==1) R16(addr)=data;
                else *(volatile uint8_t*)addr=data;
                off+=4u>>k;
            }
        }
    }
}
#endif
