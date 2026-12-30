// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client weapon helpers: first-person proxy, overrides, links, and owner checks.
// ---------------------------------------------------------------------------

namespace WeaponHandle
{
struct Entity;
struct Methods
{
    void* reserved[170];
    u8* (*asPlayer)(Entity*);
};
struct Entity { Methods* methods; };
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
struct Handle { union { u32 raw; struct { u16 index, serial; }; }; };
extern Entry g_entries_141F33F58[];
extern Handle g_handle_14172E9CC;

template<class T>
static FORCEINLINE T& Field(void* base, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + offset);
}

static FORCEINLINE Entity* Resolve(void* base, size_t offset)
{
    u32 handle;
    _addcarry_u32(0, Field<u32>(base, offset), 0, &handle);
    if (handle != 0xffffffff)
    {
        Entry& slot = g_entries_141F33F58[u16(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

static FORCEINLINE Entity* ResolveGlobal(const Handle& handle)
{
    u32 raw = handle.raw;
    if (raw != 0xffffffff)
    {
        Entry& slot = g_entries_141F33F58[u16(raw)];
        if (slot.serial == handle.serial)
            return slot.entity;
    }
    return nullptr;
}

extern "C" bool HudQuery_1406F0D40(void*, void*);
extern "C" bool ReadPlayerValue_14088B250(Entity*, void*, float*);
extern "C" void ReleaseLinked_1406207F0(Entity*);
extern "C" u8* FindWeaponModel_140678300(u8*, u8*);
extern "C" void SetModelFlag_140628EB0(u8*, bool);

static FORCEINLINE u8* PlayerFor(void* self, size_t offset = 0x1300)
{
    Entity* owner = Resolve(self, offset);
    return owner ? owner->methods->asPlayer(owner) : nullptr;
}

static FORCEINLINE u8* ModelFor(u8* weapon)
{
    u8* player = PlayerFor(weapon);
    return player ? FindWeaponModel_140678300(player, weapon) : nullptr;
}
}

using namespace WeaponHandle;

// @decomp va=0x14097a250 symbol=HudScriptElements_Query8_97A250 status=cleaned name=CHudScriptElements::vfunc_8 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudScriptElements_Query8_97A250(void* self, void* arg)
{
    if (ResolveGlobal(g_handle_14172E9CC))
        return HudQuery_1406F0D40(self, arg);
    return false;
}

// @decomp va=0x140905ad0 symbol=Hud_ReadPlayerValue_905AD0 status=cleaned name=Hud_ReadPlayerValue subsys=client_entities
extern "C" DECOMP_NOINLINE float Hud_ReadPlayerValue_905AD0(void*, void* param)
{
    float result;
    if (ReadPlayerValue_14088B250(ResolveGlobal(g_handle_14172E9CC), param, &result))
        return result;
    return 0.0f;
}

// @decomp va=0x1409cb150 symbol=FirstPersonProxy_Query37_9CB150 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool FirstPersonProxy_Query37_9CB150(u8* self)
{
    if (self[0x430])
    {
        u8* player = PlayerFor(self, 0x1320);
        if (player && player[0x452] != 12)
            return true;
    }
    return false;
}

// @decomp va=0x140a3ac40 symbol=Weapon_GetOverrideValue_A3AC40 status=cleaned name=Weapon_GetOverrideValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Weapon_GetOverrideValue_A3AC40(u8* self)
{
    if (!Resolve(self, 0x1300))
    {
        int fallback = Field<int>(self, 0x1320);
        if (fallback)
        {
            int value = Field<int>(self, 0x1314);
            if (value <= 0)
                value = fallback;
            return value;
        }
    }
    int value = Field<int>(self, 0x1314);
    return value > 0 ? value : Field<int>(self, 0x1318);
}

// @decomp va=0x140a41400 symbol=Weapon_ReleaseLink_A41400 status=cleaned name=Weapon_ReleaseLink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ReleaseLink_A41400(u8* self)
{
    Entity* linked = Resolve(self, 0x6400);
    if (linked)
    {
        ReleaseLinked_1406207F0(linked);
        Field<u32>(self, 0x6400) = 0xffffffff;
    }
}

// @decomp va=0x140a59be0 symbol=Weapon_CheckOwnerTimers_A59BE0 status=cleaned name=Weapon_CheckOwnerTimers subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_CheckOwnerTimers_A59BE0(u8* self)
{
    Entity* owner = Resolve(self, 0x1300);
    if (owner && Field<float>(owner, 0x16a0) != 0.0f)
        return Field<float>(owner, 0x169c) > -1.0f;
    return false;
}

// @decomp va=0x140a5a6a0 symbol=Weapon_CheckPlayer_A5A6A0 status=cleaned name=Weapon_CheckPlayer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Weapon_CheckPlayer_A5A6A0(u8* self)
{
    if (self[0x1b90] && PlayerFor(self))
        return 1;
    return 0;
}

// @decomp va=0x140a616b0 symbol=Weapon_ReadLinkedFlag_A616B0 status=cleaned name=Weapon_ReadLinkedFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_ReadLinkedFlag_A616B0(Entity* self)
{
    if (self)
    {
        u8* player = self->methods->asPlayer(self);
        if (player)
        {
            Entity* weapon = Resolve(player, 0x16f4);
            if (weapon)
                return Field<bool>(weapon, 0x3930);
        }
    }
    return false;
}

// @decomp va=0x140a50fe0 symbol=Weapon_IsModelEnabled_A50FE0 status=cleaned name=Weapon_IsModelEnabled subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsModelEnabled_A50FE0(u8* self)
{
    u8* model = ModelFor(self);
    if (model)
        return !((Field<u32>(model, 0x3ec) >> 5) & 1);
    return false;
}

// @decomp va=0x140a5c2e0 symbol=Weapon_SetModelFlag_A5C2E0 status=cleaned name=Weapon_SetModelFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetModelFlag_A5C2E0(u8* self)
{
    u8* model = ModelFor(self);
    if (model)
        SetModelFlag_140628EB0(model, true);
}

// @decomp va=0x140a5c350 symbol=Weapon_ClearModelFlag_A5C350 status=cleaned name=Weapon_ClearModelFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ClearModelFlag_A5C350(u8* self)
{
    u8* model = ModelFor(self);
    if (model)
        SetModelFlag_140628EB0(model, false);
}

namespace
{
extern "C" void*** g_ClientMode_14D415040;
extern "C" void** g_Input_1422D0710;
}

// @decomp va=0x140905ac0 symbol=Hud_QueryClientMode_140905AC0 status=cleaned name=Hud_QueryClientMode subsys=client_entities
extern "C" DECOMP_NOINLINE bool Hud_QueryClientMode_140905AC0()
{
    using Query = bool (*)(void*);
    return reinterpret_cast<Query>((*g_ClientMode_14D415040)[0x20 / sizeof(void*)])(g_ClientMode_14D415040);
}

// @decomp va=0x140905f10 symbol=Hud_QueryInput_140905F10 status=cleaned name=Hud_QueryInput subsys=client_entities
extern "C" DECOMP_NOINLINE bool Hud_QueryInput_140905F10()
{
    using Query = bool (*)(void*);
    return reinterpret_cast<Query>(g_Input_1422D0710[0x250 / sizeof(void*)])(&g_Input_1422D0710);
}

// @decomp va=0x140905f30 symbol=Hud_EntityValue_140905F30 status=cleaned name=Hud_EntityValue subsys=client_entities
extern "C" DECOMP_NOINLINE float Hud_EntityValue_140905F30(void* entity)
{
    return Field<float>(entity, 0x954);
}

// @decomp va=0x140905f40 symbol=Hud_PlayerScale_140905F40 status=cleaned name=Hud_PlayerScale subsys=client_entities
extern "C" DECOMP_NOINLINE float Hud_PlayerScale_140905F40()
{
    const volatile Handle& handle = g_handle_14172E9CC;
    u32 raw = handle.raw;
    Entity* player = nullptr;
    if (raw != 0xffffffff)
    {
        Entry& slot = g_entries_141F33F58[u16(raw)];
        if (slot.serial == handle.serial)
            player = slot.entity;
    }
    return player ? Field<float>(player, 0x4030) : 1.0f;
}
