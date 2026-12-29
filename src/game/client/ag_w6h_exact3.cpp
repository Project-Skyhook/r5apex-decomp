// Client entity exact-matched validation and notification helpers (wave 6H).
#include "tier0/platform.h"

namespace
{
struct Range
{
    u16 pad00;
    u16 start;
    u16 count;
};

struct Item16
{
    u16 typeIdx;
    u16 flags;
    u16 off;
    u8 pad06[0x0A];
};

struct SysVtbl_702
{
    void* pad[0x220 / 8];
    void (*Call)(void*, s32, s32, s32);
};

struct SysObj_702
{
    SysVtbl_702* vtbl;
};

extern "C" {
    void sub_1408ddb70(const char* fmt, ...);
    extern SysObj_702 g_SysObj_702;

    extern u8 g_TypeTable_8e9[];
    extern void* g_pSys_8e9;
}
} // namespace

// @decomp va=0x140702b90 size=157 status=cleaned symbol=ValidatePow2AndCall_702b90
extern "C" DECOMP_NOINLINE void ValidatePow2AndCall_702b90(s32 a, s32 b, s32 c)
{
    s32 vals[3] = { a, b, c };
    for (s32 i = 0; i < 3; ++i)
    {
        bool ok = false;
        for (s32 bit = 0; bit < 32; ++bit)
        {
            if (vals[i] == (1 << bit))
            {
                ok = true;
                break;
            }
        }
        if (!ok && vals[i] != -1)
            sub_1408ddb70("Button code not found when linking on parameter %i\n", i);
    }
    g_SysObj_702.vtbl->Call(&g_SysObj_702, a, b, c);
}

// @decomp va=0x1408e9f90 size=160 status=cleaned symbol=NotifyType7_8e9f90
extern "C" DECOMP_NOINLINE void NotifyType7_8e9f90(u8* self, Range* range)
{
    for (u64 i = 0; i < range->count; ++i)
    {
        Item16* it = reinterpret_cast<Item16*>(self + 0x2538 + static_cast<size_t>(range->start + i) * 0x10);
        if (it->flags != 0 && g_TypeTable_8e9[static_cast<size_t>(it->typeIdx) * 0x20] == 7 && it->off != 0)
        {
            using Fn = void (*)(void*, void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(g_pSys_8e9))[0x10 / 8])(g_pSys_8e9, self + 0x6E4 + it->off);
        }
    }
}
