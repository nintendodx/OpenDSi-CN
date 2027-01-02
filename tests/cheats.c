/* Host regression test. Compile with assertions enabled, e.g.
   gcc -std=gnu11 -O2 tests/cheats.c -o cheats-test */
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#define AR_RUNTIME
#define R32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define R16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#include "../src/arm9/source/cheat_db.h"
#define RAM 0x02000000u
#define KEYS 0x04000130u
static void reserve(uintptr_t addr,size_t len)
{
#ifdef _WIN32
    void *p=VirtualAlloc((void*)addr,len,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
#else
    void *p=mmap((void*)addr,len,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
#endif
    assert(p==(void*)addr);
}
static ChEntry entry(uint32_t *code,int words)
{
    return (ChEntry){.code=code,.words=words,.cost=ch_cost(code,words),.on=true,.parent=-1};
}
#define ITEM(x) entry(x,sizeof(x)/sizeof(*x))
static void execute(ChEntry e)
{
    ChList l={.entries=&e,.count=1};
    assert(ch_pack(&l,&ch_program)==1);
    ar_tick(&ch_program);
}
int main(void)
{
    reserve(RAM,0x400000);reserve(0x04000000,0x10000);
    uint32_t width[]={RAM,0xaabbccdd,0x12000002,0x1122,0x22000001,0x44};
    execute(ITEM(width));assert(R32(RAM)==0x112244dd);
    uint32_t conditional[]={0x94000130,0xfdff0000, RAM,7,0xd0000000,0};
    R16(KEYS)=0x3ff;execute(ITEM(conditional));assert(R32(RAM)!=7);
    R16(KEYS)=0x1ff;execute(ITEM(conditional));assert(R32(RAM)==7);
    uint32_t seq[]={0xd5000000,10,0xc0000000,2,0xd4000000,1,0xd6000000,RAM,0xd2000000,0};
    execute(ITEM(seq));assert(R32(RAM)==11&&R32(RAM+4)==12&&R32(RAM+8)==13);
    uint32_t ptr[]={0xb2000000,0,0x00000000,42};
    R32(RAM)=RAM+32;execute(ITEM(ptr));assert(R32(RAM+32)==42);
    R32(RAM)=0;
    ChEntry e[]={ITEM(ptr),ITEM(width)};
    ChList list={.entries=e,.count=2};
    assert(ch_pack(&list,&ch_program)==2);
    ar_tick(&ch_program);assert(R32(RAM)==0x112244dd);
    uint32_t invalid[]={KEYS,0},odd[]={RAM+1,1},tooLong[]={0xc0000000,512,RAM,1,0xd1000000,0};
    assert(!ITEM(invalid).cost&&!ITEM(odd).cost&&!ITEM(tooLong).cost);
    assert(!ch_cost(width,3));
    ChEntry one[3]={{.one=true},ITEM(width),ITEM(width)};
    one[1].parent=one[2].parent=0;
    ChList group={.entries=one,.count=3};
    assert(ch_pack(&group,NULL)<0);
    ch_program.words[1]=UINT32_MAX;R32(RAM)=0;ar_tick(&ch_program);assert(!R32(RAM));
    puts("PASS: writes, key conditions, loops, pointer, isolation, limits, exclusive groups, invalid length");
}
