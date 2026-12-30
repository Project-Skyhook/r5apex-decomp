#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntInfoSlot
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

extern "C" EntInfoSlot g_EntInfo_141F33F58[];

struct StatusOwner
{
    u8 m_pad00[0x9D0];
    void* m_pPlugin; // +0x9D0
};

extern "C" void Entity_OnInit_14061E8E0(void* subObj);
extern "C" void Status_Notify_14089E300(StatusOwner* owner, bool bAdded, s32 flags);
}

// @decomp va=0x14089bd30 symbol=C_StatusEffectPlugin_OnInit_14089BD30 status=cleaned name=C_StatusEffectPlugin::vfunc_22 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_StatusEffectPlugin_OnInit_14089BD30(u8* subObj)
{
    Entity_OnInit_14061E8E0(subObj);
    u32 hInput = *reinterpret_cast<u32*>(subObj + 0x424);
    unsigned hBits;
    _addcarry_u32(0, static_cast<unsigned>(hInput), 0, &hBits);
    u32 h = static_cast<u32>(hBits);
    if (h != 0xFFFFFFFFu)
    {
        EntInfoSlot* slot = &g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (slot->m_nSerial == (h >> 16))
        {
            StatusOwner* owner = static_cast<StatusOwner*>(slot->m_pEntity);
            if (owner)
            {
                owner->m_pPlugin = subObj - 0x18;
                Status_Notify_14089E300(owner, true, 0);
            }
        }
    }
}
