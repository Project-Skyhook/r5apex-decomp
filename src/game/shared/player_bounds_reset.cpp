#include "mathlib/vector.h"
extern "C" u32 g_BoundsOffset_1423864AC;
extern "C" u32 g_MinOffset_142387D60;
extern "C" u32 g_MaxOffset_142387E38;
extern "C" void SetCollisionBounds_140B73330(void*, const Vector*, const Vector*);

template<bool Max>
static FORCEINLINE Vector* GetBounds(u8* self)
{
    int mode = *reinterpret_cast<int*>(self + 0x6280);
    const u32 bounds = g_BoundsOffset_1423864AC;
    if (mode && mode != 5)
    {
        const u32 offset = Max ? g_MaxOffset_142387E38 : g_MinOffset_142387D60;
        auto* data = *reinterpret_cast<u8**>(self + 0x5f08);
        return reinterpret_cast<Vector*>(data + offset + bounds);
    }
    u8 bits = u8(*reinterpret_cast<u32*>(self + 0x234) >> 1);
    if (bits & 1)
        return reinterpret_cast<Vector*>(self + (Max ? 0x6620 : 0x6614));
    return reinterpret_cast<Vector*>(self + (Max ? 0x6608 : 0x65fc));
}

// @decomp va=0x140be1e40 symbol=ResetPlayerBounds_140BE1E40 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ResetPlayerBounds_140BE1E40(u8* self)
{
    auto mins = GetBounds<false>(self);
    auto maxs = GetBounds<true>(self);
    SetCollisionBounds_140B73330(self + 0x328, mins, maxs);
}
