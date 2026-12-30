#include "tier0/platform.h"

extern "C" u8 g_SubRectMaskTable_14130A0D0[];

struct SubRectEntry
{
    u16 a, b;
    u8 mask;
    u8 pad05;
};
static_assert(sizeof(SubRectEntry) == 6, "SubRectEntry");

struct MaterialSubRectObj
{
    u64 pad00;
    void* baseMat;        // +0x08
    u8 pad10[0x30];
    SubRectEntry* rects;  // +0x40
    u8 pad48[0x10];
    u16 count;            // +0x58
};

// @decomp va=0x1403b6610 symbol=CMaterialSubRect_vfunc103 status=cleaned name=CMaterialSubRect::vfunc_103 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s16 CMaterialSubRect_vfunc103(MaterialSubRectObj* self, s32 row, s16 start)
{
    s32 idx = (s32)start - 1000;
    if (idx < 0)
    {
        s16 res = ((s16 (*)(void*, s32))(*(void***)self->baseMat)[0x338 / 8])(self->baseMat, row);
        if (res != -1)
            return res;
        idx = 0;
    }
    u64 count = self->count;
    for (u64 i = idx; i != count; ++i)
    {
        if (g_SubRectMaskTable_14130A0D0[(s64)row * 10 + self->rects[i].mask])
            return (s16)(i + 1000);
    }
    return -1;
}
