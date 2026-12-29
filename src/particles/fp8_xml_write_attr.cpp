// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

// Referenced callees:
extern "C" void sub_1401DBD00(char* dst, const char* fmt, ...);
extern "C" void sub_140B25130(void* self, const char* text);
extern "C" void sub_140B2A4B0(void* buf, size_t needed);
extern "C" char* sub_14108D990(char* ptr, int oldSize, int newSize, u32 allocFlags);

struct CAttrScratch
{
    u8 pad_0[0x4430];
    u32 allocFlags;
    u8 pad_4434[0xC];
    char* buffer;
    int capacity;
};

struct CAttrHolder
{
    u8 pad_0[0x60];
    CAttrScratch* scratch;
};

struct CXmlWriter
{
    u8 pad_0[0xA10];
    CAttrHolder* holder;
    u8 pad_A18[0x78];
    char* outBuf;
};

// @decomp va=0x140b294a0 symbol=Func_140B294A0 status=cleaned name=sub_140b294a0 subsys=particles
extern "C" DECOMP_NOINLINE void Func_140B294A0(CXmlWriter* self, const char* key, const char* value)
{
    int needed = static_cast<int>(strlen(value)) * 6 + 1;
    CAttrScratch* scratch = self->holder->scratch;
    if (needed > 0 && scratch->capacity < needed)
    {
        int newCap = (needed >> 1) + needed;
        scratch->buffer = sub_14108D990(scratch->buffer, scratch->capacity, newCap, scratch->allocFlags);
        scratch->capacity = newCap;
    }

    char* dst = scratch->buffer;
    char* out = dst;
    const char* src = value;
    char ch = *src;
    while (ch != '\0')
    {
        const char* rep = nullptr;
        size_t copyLen;
        switch (ch)
        {
        case '<':    rep = "&lt;";   break;
        case '>':    rep = "&gt;";   break;
        case '&':    rep = "&amp;";  break;
        case '\'':   rep = "&apos;"; break;
        case '"':    rep = "&quot;"; break;
        case '\n':   rep = "\\n";    break;
        case '\r':   rep = "\\r";    break;
        case '\x1b': rep = "&#27;";  break;
        default:
            *out = ch;
            copyLen = 1;
            goto next_char;
        }

        strcpy(out, rep);
        copyLen = strlen(rep);
    next_char:
        out += copyLen;
        ++src;
        ch = *src;
    }
    *out = '\0';

    sub_140B2A4B0(&self->outBuf, strlen(key) + strlen(dst) + 10);
    sub_1401DBD00(self->outBuf, " %s=\"%s\"", key, dst);
    sub_140B25130(self, self->outBuf);
}
