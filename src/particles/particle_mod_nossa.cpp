// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>
#include <intrin.h>

// --- Merged from fp8_xml_write_attr.cpp ---
namespace src_m0 {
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
} // namespace src_m0

// --- Merged from zqpt_entity_state.cpp ---
namespace src_m1 {
namespace
{
struct Highlight { u8 reserved[0x1e0]; u32 slots[8]; };
struct Entity
{
    u8 reserved[0x3a4];
    int type;
    u32 contents;
    u8 gap[0xae8-0x3ac];
    u64 channels;
};
}

extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140b5a590 symbol=ServerState_HighlightIndex status=cleaned name=ServerState_HighlightIndex subsys=particles
extern "C" DECOMP_NOINLINE int ServerState_HighlightIndex(Highlight* self, int index)
{
    if (u32(index) <= 7)
    {
        u32 packed;
        _addcarry_u32(0, self->slots[index], 0, &packed);
        return (packed >> 24) & 63;
    }
    Error_1408DDB70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, index);
    return 0;
}

// @decomp va=0x140b5cb00 symbol=ServerState_CanCollide_140B5CB00 status=cleaned name=ServerState_CanCollide_140B5CB00 subsys=particles
extern "C" DECOMP_NOINLINE bool ServerState_CanCollide_140B5CB00(Entity* self, Entity* other, int, u32 mask)
{
    if ((mask & 0xeb0000) && !(self->contents & mask))
        return false;
    if (self->type == 1 && !(mask & 0x4000000))
        return false;
    if (other)
    {
        u64 channels;
        _addcarry_u64(0, other->channels, 0, &channels);
        if (!(self->channels & channels))
            return false;
    }
    return true;
}
} // namespace src_m1

// --- Merged from zqpt_timed_index.cpp ---
namespace src_m2 {
// Particles: advances a timed index entry.

namespace
{
extern "C" const float g_One_1415BB7F4;
}

// @decomp va=0x140b51ef0 symbol=AdvanceTimedIndex_140B51EF0 status=cleaned name=AdvanceTimedIndex subsys=particles
extern "C" DECOMP_NOINLINE int AdvanceTimedIndex_140B51EF0(float rate, int current, int end, float now, float* lastUpdate)
{
    const int direction = current < end ? 1 : -1;
    const float elapsed = (now - *lastUpdate) * rate;
    if (g_One_1415BB7F4 > elapsed)
        return -1;
    const int steps = int(elapsed);
    int next = current + steps * direction;
    if (next < 0)
        next = 0;
    const int directionalNext = next * direction;
    *lastUpdate = now - (elapsed - float(steps)) / rate;
    if (directionalNext >= end * direction)
        next = end;
    const int result = next * direction;
    return result * direction;
}
} // namespace src_m2
