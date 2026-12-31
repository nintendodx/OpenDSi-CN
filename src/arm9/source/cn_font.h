// UTF-8 display only; never modify a path or the save identifier.
static unsigned cn_next(const char **cursor)
{
    const unsigned char *p = (const unsigned char *)*cursor;
    unsigned c = *p++;
    *cursor = (const char *)p;
    if (c < 128) return c;
    if (c < 194 || c > 244) return '?';
    int len = c < 224 ? 1 : c < 240 ? 2 : 3;
    unsigned u = c & (63u >> len);
    for (int i=0; i<len; ++i) {
        if ((*p & 192) != 128) return '?';
        u = (u << 6) | (*p++ & 63);
    }
    *cursor = (const char *)p;
    if ((len == 2 && u < 2048) || len == 3 || (u >= 0xd800 && u < 0xe000)) return '?';
    return u;
}
static int cn_adv(const ui_font_t *f, unsigned cp)
{
    if (cp < 32) return 0;
    if (cp < 127) return f->g[cp-32].adv;
    return f == &ui_font_m ? 17 : f == &ui_font_xs ? 12 : 14;
}
// round.cnf: BMP -> record index, then 5-bit alpha maps at 16, 13 and 11 px.
enum { CN_SIZE=256+169+121, CN_PIN=512, CN_SLOTS=256, CN_INDEX=65536*2 };
static FILE *cn_file;
static u16 *cn_table;
static u8 *cn_scratch;
static u8 *cn_maps;
static u16 cn_tag[CN_SLOTS];
static unsigned cn_hand;

static void cn_close(void)
{
    if (cn_file) fclose(cn_file);
    cn_file=NULL;
    if ((void *)cn_table != cn_scratch) free(cn_table);
    cn_table=NULL;
    cn_maps=NULL;
}
static void cn_open(void)
{
    if (cn_table) return;
    cn_file=fopen("/OpenDSi/round.cnf","rb");
    if (!cn_file) return;
    if (fseek(cn_file,0,SEEK_END)) { cn_close(); return; }
    long size=ftell(cn_file);
    if (size<CN_INDEX+CN_PIN*CN_SIZE || (size-CN_INDEX)%CN_SIZE ||
        fseek(cn_file,0,SEEK_SET)) { cn_close(); return; }
    cn_table=cn_scratch ? (u16 *)cn_scratch : malloc(CN_INDEX+(CN_PIN+CN_SLOTS)*CN_SIZE);
    const size_t bytes=CN_INDEX+CN_PIN*CN_SIZE;
    if (!cn_table || fread(cn_table,1,bytes,cn_file)!=bytes) {
        cn_close(); return;
    }
    for (unsigned cp=0; cp<65536; ++cp) {
        if (cn_table[cp]>=(unsigned)(size-CN_INDEX)/CN_SIZE) { cn_close(); return; }
    }
    cn_maps=(u8 *)cn_table+CN_INDEX;
    memset(cn_tag,0,sizeof(cn_tag));
    cn_hand=0;
}
static const u8 *cn_record(unsigned index)
{
    if (index<CN_PIN) return cn_maps+index*CN_SIZE;
    for (unsigned i=0;i<CN_SLOTS;++i)
        if (cn_tag[i]==index) return cn_maps+(CN_PIN+i)*CN_SIZE;
    unsigned slot=cn_hand++ % CN_SLOTS;
    u8 *dst=cn_maps+(CN_PIN+slot)*CN_SIZE;
    cn_tag[slot]=0;
    if (fseek(cn_file,CN_INDEX+index*CN_SIZE,SEEK_SET) ||
        fread(dst,1,CN_SIZE,cn_file)!=CN_SIZE) return cn_maps;
    cn_tag[slot]=(u16)index;
    return dst;
}
static void cn_draw(u16 *fb,unsigned cp,int x,int y,int n,u16 col,u32 ga)
{
    if (!cn_table) {
        const ui_glyph_t *g=&ui_font_s.g['?'-32];
        mask(fb,ui_font_s.d+g->off,x,y,g->w,g->h,col,ga);
        return;
    }
    const u8 *a=cn_record(cn_table[cp])+(n==16?0:n==13?256:425);
    mask(fb,a,x,y,n,n,col,ga);
}
