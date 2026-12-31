#include "game/client/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
struct HierarchyNode
{
    void** vtbl;
    uint8_t pad_0008[0x804];
    uint32_t m_hChild80c;     // 0x80c
    uint32_t m_hSibling810;   // 0x810
    uint8_t pad_0814[0x5d0];
    uint32_t m_hOwnerDE4;     // 0xde4
};

struct ClientWeaponCommon
{
    void** vtbl;
    uint8_t pad_0008[0x12f8];
    uint32_t m_hOwner;      // 0x1300
};

struct ClientOwnerSubObj
{
    uint8_t pad_0000[0x16dc];
    uint8_t m_b16dc; // 0x16dc
};

struct ChainChild
{
    u8 m_pad00[0x1300];
    u32 m_hNext; // +0x1300
};

struct ChainOwner
{
    u8 m_pad00[0x2800];
    u8 m_bEnabled;  // +0x2800
    u8 m_pad2801[0x93F];
    u32 m_hChild;   // +0x3140
};
}

extern "C"
{
    void Sub_1408865C0(void* p);
    ClientOwnerSubObj* ClientOwnerGetSub_140678300(void* owner, void* wep);
    void Sub_14061A4D0(ClientOwnerSubObj* sub);
}

static inline void* LookupClientEntity(uint32_t handle)
{
    unsigned copiedHandle;
    _addcarry_u32(0, handle, 0, &copiedHandle);
    if (copiedHandle == 0xFFFFFFFFu)
        return nullptr;
    const ClientHandles::Entry* p = &ClientHandles::g_ClientEntList_141F33F58[static_cast<uint16_t>(copiedHandle)];
    if (p->serial != static_cast<uint32_t>(copiedHandle >> 16))
        return nullptr;
    return p->entity;
}

// @decomp va=0x140a16380 size=238 symbol=UpdateChildHierarchy_140A16380 status=cleaned name=UpdateChildHierarchy subsys=weapons_and_combat
extern "C" void UpdateChildHierarchy_140A16380(HierarchyNode* self)
{
    uint32_t h = self->m_hChild80c;
    if (h == 0xFFFFFFFFu)
        return;
    const ClientHandles::Entry* p = &ClientHandles::g_ClientEntList_141F33F58[static_cast<uint16_t>(h)];
    HierarchyNode* child = (p->serial == static_cast<uint32_t>(h >> 16))
        ? reinterpret_cast<HierarchyNode*>(p->entity) : nullptr;
    _ReadWriteBarrier();
    while (PointerOps::ThroughCarry(child) != nullptr)
    {
        HierarchyNode* obj = static_cast<HierarchyNode*>(
            reinterpret_cast<void* (*)(void*)>(child->vtbl[0x128 / 8])(child));
        if (obj)
        {
            Sub_1408865C0(obj);
            HierarchyNode* owner = static_cast<HierarchyNode*>(LookupClientEntity(obj->m_hOwnerDE4));
            if (owner)
            {
                void* ownerObj = reinterpret_cast<void* (*)(void*)>(owner->vtbl[0x128 / 8])(owner);
                if (ownerObj)
                {
                    Sub_1408865C0(ownerObj);
                }
            }
        }
        UpdateChildHierarchy_140A16380(child);
        uint32_t nh = child->m_hSibling810;
        if (nh == 0xFFFFFFFFu)
            break;
        const ClientHandles::Entry* np = &ClientHandles::g_ClientEntList_141F33F58[static_cast<uint16_t>(nh)];
        child = (np->serial == static_cast<uint32_t>(nh >> 16))
            ? reinterpret_cast<HierarchyNode*>(np->entity) : nullptr;
    }
}

// @decomp va=0x140a360c0 symbol=ClientWeapon_SetOwnerFlag16DC_140A360C0 status=cleaned name=ClientWeapon_SetOwnerFlag16DC subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_SetOwnerFlag16DC_140A360C0(ClientWeaponCommon* self, bool val)
{
    void* owner = LookupClientEntity(self->m_hOwner);
    if (!owner)
        return;
    void* player = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
    if (!player)
        return;
    ClientOwnerSubObj* sub = ClientOwnerGetSub_140678300(player, self);
    if (!sub)
        return;
    uint8_t b = val ? 1 : 0;
    if (b != sub->m_b16dc)
    {
        sub->m_b16dc = b;
        Sub_14061A4D0(sub);
    }
}

// @decomp va=0x1408717d0 symbol=ChainOwner_IsValid_1408717D0 status=cleaned name=ChainOwner_IsValid subsys=client_entities
extern "C" DECOMP_NOINLINE bool ChainOwner_IsValid_1408717D0(ChainOwner* self)
{
    if (!self->m_bEnabled)
        return false;
    ChainChild* child = reinterpret_cast<ChainChild*>(ClientHandles::ResolveByIndex(self->m_hChild));
    if (!child)
        return false;
    if (ClientHandles::ResolveByIndex(child->m_hNext) != nullptr)
        goto result;
    return false;
result:
    return true;
}
