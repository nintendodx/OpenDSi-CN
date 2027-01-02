/* Host tests: gcc -std=gnu11 -O2 tests/nds_unpack.c src/arm9/source/nds_patch.c -o test-unpack */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/arm9/source/nds_patch.h"
unsigned long rep_info;
enum { RAM = 0x02000000, LEN = 256 };
static uint32_t image[LEN/4];
static uint32_t *setup(void)
{
    memset(image,0,sizeof image);
    uint32_t *m=image+1;
    m[0]=RAM+LEN-12; m[1]=RAM+LEN; m[2]=m[3]=m[0]-64;
    m[4]=RAM+LEN+1024; m[5]=RAM+112;
    m[7]=0xDEC00621; m[8]=0x2106C0DE;
    image[LEN/4-3]=0x01ff8000; image[LEN/4-2]=64;
    return m;
}
static bool unpack(void)
{
    uint32_t len=LEN;
    return nds_unpack9((uint8_t*)image,&len,LEN,RAM);
}
int main(void)
{
    uint32_t *m=setup();
    assert(unpack() && !m[5]); assert(unpack());
    setup(); image[LEN/4-2]++; assert(!unpack() && m[5]);
    setup(); image[LEN/4-3]=0x04000000; assert(!unpack());
    setup(); image[LEN/4-1]=0xffffffff; assert(!unpack());
    setup(); m[1]+=4; assert(!unpack());
    setup(); m[0]-=4; assert(!unpack());
    setup(); m[2]--; assert(!unpack());
    setup(); m[5]=RAM+LEN+1; assert(!unpack());
    setup(); image[26]=0x08000008; image[27]=0xfffffff0; assert(!unpack());
    puts("PASS expanded module, repeat load, malformed table, invalid destination, overflow, invalid end");
}
