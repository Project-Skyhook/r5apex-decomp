#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CBaseEntity
{
    void** vftable;
    byte pad08[0x314 - 8];
    u32 m_hChild;
    u32 m_hNextSibling;
    byte pad31c[0x34];
    u32 m_nFlags350;
    u8 m_bFlag354;
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity;
    int m_SerialNumber;
    byte reserved[36];
};
extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" void ChildPre_140B5E900(CBaseEntity*, int);
extern "C" void Player_vfunc_351_140BF7F30(CBaseEntity*);

static FORCEINLINE CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        CBaseEntity* child = info->m_SerialNumber == static_cast<s32>(h >> 16) ? info->m_pEntity : nullptr;
        return child;
    }
    return nullptr;
}
}

// @decomp va=0x140cfc470 symbol=Entity_UnlinkChildren_140CFC470 status=cleaned name=UnlinkChildren subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_UnlinkChildren_140CFC470(CBaseEntity* self)
{
    for (CBaseEntity* child = ResolveHandle(self->m_hChild); child;)
    {
        u8* c = reinterpret_cast<u8*>(child);
        if (*reinterpret_cast<s32*>(c + 0x2f8) == 1)
        {
            CBaseEntity* owner = nullptr;
            if (reinterpret_cast<bool (*)(CBaseEntity*)>(child->vftable[0x380 / 8])(child) &&
                (owner = ResolveHandle(*reinterpret_cast<u32*>(c + 0x3a0))) != nullptr &&
                reinterpret_cast<bool (*)(CBaseEntity*)>(owner->vftable[0x2e8 / 8])(owner))
            {
                Player_vfunc_351_140BF7F30(owner);
            }
            else
            {
                reinterpret_cast<void (*)(CBaseEntity*, void*, s32)>(child->vftable[0xf8 / 8])(child, nullptr, -1);
            }
        }
        child = ResolveHandle(child->m_hNextSibling);
    }
}

// @decomp va=0x140cf8a70 symbol=Entity_PropagateFloatToChildren_140CF8A70 status=cleaned name=PropagateFloatToChildren subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_PropagateFloatToChildren_140CF8A70(CBaseEntity* self, float val)
{
    for (CBaseEntity* child = ResolveHandle(self->m_hChild); child; child = ResolveHandle(child->m_hNextSibling))
    {
        if (!child->m_bFlag354 || (child->m_nFlags350 & 0x44))
        {
            if (u8(child->m_nFlags350 >> 3) & 1)
                ChildPre_140B5E900(child, 0);
        }
        else
        {
            ChildPre_140B5E900(child, 0);
        }
        (*reinterpret_cast<void (**)(CBaseEntity*, float)>(reinterpret_cast<u8*>(child->vftable) + 0x5b0))(child, val);
        u32 handle;
        _addcarry_u32(0, 0, child->m_hChild, &handle);
        if (ResolveHandle(handle))
            Entity_PropagateFloatToChildren_140CF8A70(child, val);
    }
}
