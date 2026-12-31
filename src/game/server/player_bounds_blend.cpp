#include "mathlib/vector.h"

extern "C" u32 g_OffBase_1423864ac, g_OffA_142387d60, g_OffB_142387e38;
extern "C" void Blend_14086bd70(const Vector*, const Vector*, const Vector*);

// @decomp va=0x140bf7830 symbol=CPlayer_vfunc361_140BF7830 status=cleaned name=CPlayer::vfunc_361 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_vfunc361_140BF7830(u8* self)
{
    Vector normal{0.0f, 0.0f, 1.0f};
    const s32 mode = *reinterpret_cast<const s32*>(self + 0x6280);
    const u32 base = g_OffBase_1423864ac;
    const Vector* first;
    if (mode != 0 && mode != 5)
    {
        const u32 offset = g_OffA_142387d60;
        const u8* data = *reinterpret_cast<u8* const*>(self + 0x5f08);
        first = reinterpret_cast<const Vector*>(data + offset + base);
    }
    else
    {
        const u32 flags = *reinterpret_cast<const u32*>(self + 0x234);
        first = reinterpret_cast<const Vector*>(self + 0x6614);
        if (!(static_cast<u8>(flags >> 1) & 1))
            first = reinterpret_cast<const Vector*>(self + 0x65fc);
    }
    const Vector* second;
    if (mode != 0 && mode != 5)
    {
        const u8* data = *reinterpret_cast<u8* const*>(self + 0x5f08);
        const u32 offset = g_OffB_142387e38;
        second = reinterpret_cast<const Vector*>(data + offset + base);
    }
    else
    {
        const u32 flags = *reinterpret_cast<const u32*>(self + 0x234);
        second = reinterpret_cast<const Vector*>(self + 0x6620);
        if (!(static_cast<u8>(flags >> 1) & 1))
            second = reinterpret_cast<const Vector*>(self + 0x6608);
    }
    Blend_14086bd70(&normal, second, first);
}
