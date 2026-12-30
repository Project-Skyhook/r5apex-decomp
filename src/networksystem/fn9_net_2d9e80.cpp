#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

struct ConVarParent {
    u8 pad00[0x58];
    const char* m_pszString;
};

struct ConVarRef {
    int m_nFlags;
    u8 pad04[0x0c];
    ConVarParent* m_pParent;
};

struct ConVarVtbl {
    void* pad00[14];
    void (*SetValue)(void* self, const char* pszVal); // 0x70
};

struct ConVarObj {
    ConVarVtbl* vtbl;
};

struct MD5Context {
    u32 buf[4];
    u32 bits[2];
    u8 in[64];
};

extern "C" {
    void sub_1402706C0();
    void sub_1403174E0(const u8* digest, int len, char* out);
    void sub_14046E150(u32 buf[4], const u8 in[64]);
    void sub_14046E940(MD5Context* ctx, const void* data, size_t len);
    void sub_14119FFD0(void* dst, int val, size_t size);

    extern const char g_Global_141324120[];
    extern const char g_Global_14171A4B8[];
    extern ConVarObj* g_Global_141742488;
    extern ConVarObj* g_Global_141840458;
    extern ConVarRef g_Global_141840588;
}

static FORCEINLINE const char* GetConVarString(const ConVarRef& cv)
{
    if (cv.m_nFlags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* s = cv.m_pParent->m_pszString;
    return s ? s : g_Global_141324120;
}

// @decomp va=0x1402d9e80 symbol=Func_1402D9E80 status=cleaned name=sub_1402d9e80 subsys=network
extern "C" DECOMP_NOINLINE void Func_1402D9E80()
{
    const char* val = GetConVarString(g_Global_141840588);

    MD5Context ctx;
    ctx.buf[0] = 0x67452301u;
    ctx.buf[1] = 0xefcdab89u;
    ctx.buf[2] = 0x98badcfeu;
    ctx.buf[3] = 0x10325476u;
    ctx.bits[0] = 0;
    ctx.bits[1] = 0;

    sub_14046E940(&ctx, "f8P[56qx,70:", 12);
    size_t len = strlen(val);
    sub_14046E940(&ctx, val, len);

    u32 count = (ctx.bits[0] >> 3) & 0x3Fu;
    u8* p = ctx.in + count;
    *p++ = 0x80;
    u32 rem = 0x3Fu - count;
    if (rem < 8) {
        sub_14119FFD0(p, 0, rem);
        sub_14046E150(ctx.buf, ctx.in);
        memset(ctx.in, 0, 56);
    } else {
        sub_14119FFD0(p, 0, rem - 8);
    }

    *reinterpret_cast<u32*>(ctx.in + 56) = ctx.bits[0];
    *reinterpret_cast<u32*>(ctx.in + 60) = ctx.bits[1];
    sub_14046E150(ctx.buf, ctx.in);

    u8 digest[16];
    memcpy(digest, ctx.buf, 16);

    char hex[33];
    sub_1403174E0(digest, 9, hex);
    hex[12] = '\0';

    g_Global_141840458->vtbl->SetValue(g_Global_141840458, hex);
    g_Global_141840458->vtbl->SetValue(g_Global_141840458, GetConVarString(g_Global_141840588));
    g_Global_141742488->vtbl->SetValue(g_Global_141742488, g_Global_14171A4B8);
    sub_1402706C0();
}
