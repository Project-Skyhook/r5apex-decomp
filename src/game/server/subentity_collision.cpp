// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct HandlePair8
{
    u32 id;
    u32 handle;
};

struct CEntInfo48
{
    u8* m_pEntity;          // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0C[0x24];
};

extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" void SetCollisionType_140B72690(u8*, s32);
extern "C" void SubEntToggleB_140B5E900(u8*, s32);

static inline u8* ResolveHandle(u32 h)
{
    if (h == ~0u || g_EntList_14241F1A8[u16(h)].m_SerialNumber != (h >> 16))
        return nullptr;
    return g_EntList_14241F1A8[u16(h)].m_pEntity;
}
}

// @decomp va=0x140df9510 size=244 symbol=Ent_ToggleSubEntities_140DF9510 status=cleaned name=ToggleSubEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ToggleSubEntities_140DF9510(u8* self, bool bEnable)
{
    s32 count = *reinterpret_cast<s32*>(self + 0x12f8);
    for (s32 i = 0; i < count; ++i)
    {
        HandlePair8* pair = (i >= 0 && i < count) ? (*reinterpret_cast<HandlePair8**>(self + 0x1300) + i) : nullptr;
        u8* ent = ResolveHandle(pair->handle);
        if (ent)
        {
            u8 active = ent[0x354];
            if (bEnable)
            {
                if (!active && *reinterpret_cast<s32*>(ent + 0x3b0) != 0)
                {
                    SetCollisionType_140B72690(ent + 0x328, *reinterpret_cast<s32*>(ent + 0x3b0));
                    *reinterpret_cast<s32*>(ent + 0x3b0) = 0;
                    SubEntToggleB_140B5E900(ent, 0);
                }
            }
            else if (active)
            {
                *reinterpret_cast<s32*>(ent + 0x3b0) = active;
                SetCollisionType_140B72690(ent + 0x328, 0);
            }
        }
        count = *reinterpret_cast<s32*>(self + 0x12f8);
    }
}
