// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct ClientWep
{
    u8 base[0x1300];
    u32 m_hOwner;
    u8 reserved[0x28];
    s32 m_i132c;
};
struct ClientEntInfo { void* pEntity; s32 serial; u8 reserved[20]; };
struct ClientOwnerSub
{
    uint8_t pad_0000[0xf00];
    bool m_bF00;  // 0xf00
    uint8_t pad_0f01[0x2b];
    int32_t m_iF2C;  // 0xf2c
    uint8_t pad_0f30[0x4f4];
    uint8_t m_b1424; // 0x1424
    uint8_t pad_1425[0x173];
    float m_f1598;   // 0x1598
};
extern "C" ClientEntInfo g_ClientEntList_141F33F58[];
extern "C" ClientOwnerSub* CPlayer_GetViewModelByName_140678300(void*, void*);
extern "C" int32_t Entity_GetSequenceActivity_1405FA690(void*, int32_t);

static inline void* ClientLookupEntity(uint32_t handle)
{
    if (handle == 0xFFFFFFFF)
        return nullptr;
    ClientEntInfo* p = &g_ClientEntList_141F33F58[static_cast<uint16_t>(handle)];
    if (p->serial != static_cast<int32_t>(handle >> 16))
        return nullptr;
    return p->pEntity;
}

static FORCEINLINE bool IsReloadGroupA(int act)
{
    return act >= 0x1cc && (act <= 0x1cf || u32(act - 0x243) <= 3);
}

static FORCEINLINE bool IsReloadGroupB(int act)
{
    return act >= 0x1d0 && (act <= 0x1d3 || u32(act - 0x247) <= 3);
}
}

// @decomp va=0x140a393d0 size=235 symbol=ClientWep_CheckActivity_140A393D0 status=cleaned name=sub_140a393d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWep_CheckActivity_140A393D0(ClientWep* self)
{
    if (static_cast<uint32_t>(self->m_i132c + 1) <= 1u)
        return true;
    void* owner = ClientLookupEntity(self->m_hOwner);
    if (!owner)
        return true;
    void* player = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
    if (!player)
        return true;
    ClientOwnerSub* sub = CPlayer_GetViewModelByName_140678300(player, self);
    if (!sub)
        return true;
    int32_t act = Entity_GetSequenceActivity_1405FA690(sub, sub->m_iF2C);
    if (IsReloadGroupA(act) || IsReloadGroupB(act))
    {
        if (!sub->m_b1424)
            return true;
        return sub->m_f1598 >= 1.0f;
    }
    return sub->m_bF00;
}
