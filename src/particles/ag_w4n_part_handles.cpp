// @decomp-flags /fp:precise
// Source Engine particles: weapon handle array lookup.
#include "tier0/platform.h"

namespace AgW4nPartHandles
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct EntInv_b5
{
    u8 pad00[0x1690];
    u32 m_hA[9]; // +0x1690..+0x16b3
    u32 m_hB[6]; // +0x16b4..+0x16cb
    u32 m_hActive; // +0x16cc
};

extern "C" EntInfo_48 g_EntList_14241F1A8[];

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4nPartHandles

using namespace AgW4nPartHandles;

// @decomp va=0x140b54740 size=198 status=cleaned symbol=EntInv_FindWeaponIndex_140B54740 name=sub_140b54740 subsys=particles
extern "C" DECOMP_NOINLINE s32 EntInv_FindWeaponIndex_140B54740(EntInv_b5* self, u8* target)
{
    if (!target)
        return -1;
    u32 kind = *reinterpret_cast<u32*>(target + 0x2750) - 1;
    if (kind <= 4)
    {
        for (s32 i = 0; i < 6; ++i)
        {
            u8* ent = (static_cast<u32>(i) < 6) ? ResolveHandle(self->m_hB[i]) : nullptr;
            if (ent == target)
                return i;
        }
        return -1;
    }
    for (s32 i = 0; i < 9; ++i)
    {
        u8* ent = (static_cast<u32>(i) < 9) ? ResolveHandle(self->m_hA[i]) : nullptr;
        if (ent == target)
            return i;
    }
    return -1;
}
