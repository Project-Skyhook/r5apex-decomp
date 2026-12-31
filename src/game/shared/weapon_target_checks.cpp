#include "game/client/entity_root_parent.h"

namespace
{
struct ConVarInt
{
    uint8_t pad_0000[0x6c];
    int32_t m_iVal; // 0x6c
};

struct ClientTarget
{
    void** vtbl;
    uint8_t pad_0008[0x1a2c];
    int32_t m_idx1a34; // 0x1a34
};

struct ClientTableElem
{
    uint8_t pad_0000[0xf90];
    int32_t m_stateF90; // 0xf90
    uint8_t pad_0f94[0xb34];
};

struct ServerTarget
{
    void** vtbl;
    uint8_t pad_0008[0x5b38];
    int32_t m_idx5b40; // 0x5b40
};

struct ServerTableElem
{
    uint8_t pad_0000[0x10e0];
    int32_t m_state10e0; // 0x10e0
    uint8_t pad_10e4[0xd2c];
};
}

extern "C" ConVarInt* g_ConVar_1422E9F68;
extern "C" ClientTableElem* g_ClientTable_16570C5C0;
extern "C" ServerTableElem* g_ServerTable_165E4B850;
extern "C" bool Client_CanAttack_1409DC7A0(void*, void*);
extern "C" bool Sub_140FA4A20(void*, void*);

// @decomp va=0x1409d7300 size=223 symbol=Client_CanTarget_1409D7300 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Client_CanTarget_1409D7300(ClientTarget* self, ClientTarget* target)
{
    if (!g_ConVar_1422E9F68->m_iVal)
        return false;
    if (self)
    {
        void* owner = reinterpret_cast<void*(*)(void*)>(self->vtbl[0x550 / 8])(self);
        if (owner && !Client_CanAttack_1409DC7A0(owner, target))
            return false;
    }
    if (reinterpret_cast<bool(*)(void*)>(target->vtbl[0x4c0 / 8])(target))
    {
        if (!reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4c0 / 8])(self))
            return false;
    }
    if (reinterpret_cast<bool(*)(void*)>(target->vtbl[0x598 / 8])(target))
    {
        int32_t st = g_ClientTable_16570C5C0[target->m_idx1a34].m_stateF90;
        switch (st)
        {
        case 0xb:
        case 0x13:
            return false;
        case 0xe:
            return reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4c0 / 8])(self);
        }
    }
    else if (!reinterpret_cast<bool(*)(void*)>(target->vtbl[0x4b8 / 8])(target))
        return false;
    return true;
}

// @decomp va=0x140f9eb50 size=222 symbol=Server_CanTarget_140F9EB50 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Server_CanTarget_140F9EB50(ServerTarget* self, ServerTarget* target)
{
    if (!g_ConVar_1422E9F68->m_iVal)
        return false;
    if (self && reinterpret_cast<bool(*)(void*)>(self->vtbl[0x2e8 / 8])(self))
    {
        if (!Sub_140FA4A20(self, target))
            return false;
    }
    if (reinterpret_cast<bool(*)(void*)>(target->vtbl[0x2f0 / 8])(target))
    {
        if (!reinterpret_cast<bool(*)(void*)>(self->vtbl[0x2f0 / 8])(self))
            return false;
    }
    if (reinterpret_cast<bool(*)(void*)>(target->vtbl[0x230 / 8])(target))
    {
        int32_t st = g_ServerTable_165E4B850[target->m_idx5b40].m_state10e0;
        switch (st)
        {
        case 0xb:
        case 0x13:
            return false;
        case 0xe:
            return reinterpret_cast<bool(*)(void*)>(self->vtbl[0x2f0 / 8])(self);
        }
    }
    else if (!reinterpret_cast<bool(*)(void*)>(target->vtbl[0x2e8 / 8])(target))
        return false;
    return true;
}

namespace
{
struct Grapple
{
    byte reserved[0x3140];
    u32 attached;
};

struct AttachedEntity
{
    byte reserved[0x118];
    u32 parent;
};

static FORCEINLINE u8* GetClientEntity(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    EntSlot* slot = &g_entList_141f33f58[handle & 0xffffu];
    if (slot->serial == (handle >> 16))
        return slot->ent;
    return nullptr;
}

}

// @decomp va=0x1409d73e0 symbol=ClientGrapple_GetTarget_1409D73E0 status=cleaned name=ClientGrapple_GetTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClientGrapple_GetTarget_1409D73E0(Grapple* self)
{
    auto* attached = reinterpret_cast<AttachedEntity*>(GetClientEntity(self->attached));
    if (!attached)
        return nullptr;
    u8* target = GetClientEntity(attached->parent);
    if (!target)
        return nullptr;
    if (!Client_CanTarget_1409D7300(reinterpret_cast<ClientTarget*>(self), reinterpret_cast<ClientTarget*>(target)))
        return nullptr;
    return target;
}
