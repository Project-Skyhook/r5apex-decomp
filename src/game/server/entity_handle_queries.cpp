// @decomp-flags /d2SSAOptimizer-
// Server entity handle, active weapon, viewmodel, damage info, and target query helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerHandles
{
struct Entity;
struct Inventory
{
    u8 reserved[8];
    u32 normal[9];
    u32 offhand[6];
    u32 active[3];
};

struct Methods
{
    void* unused[331];
    Inventory* (*inventory)(Entity*);
    Inventory* (*activeInventory)(Entity*);
};

struct Entity
{
    Methods* methods;
};

struct Entry
{
    Entity* entity;
    u32 serial;
    u8 reserved[36];
};

extern "C" const char InvalidSlot_141433AB0[];
extern "C" const char NoWeapon_141433A60[];
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const char BadActive_141432F38[];
extern "C" const char BadNormal_141432F70[];
extern "C" const char NotMelee_14145A400[];

template<class T>
static FORCEINLINE T& Field(Entity* entity, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<u8*>(entity) + offset);
}

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        u32 index = u16(handle);
        auto* ptr = g_Entries_14241F1A8;
        auto& entry = ptr[index];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE Entity* ResolveMasked(u32 handle)
{
    if (handle != ~0u)
    {
        u32 index;
        // Keep the masked entry index separate from the serial number.
        _addcarry_u32(0, handle & 0xffffu, 0, &index);
        auto* ptr = g_Entries_14241F1A8;
        auto& entry = ptr[index];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct DamageInfo
{
    u8 reserved[0x28];
    u32 handles[3];
};

struct Instance
{
    void* reserved;
    DamageInfo* data;
};

extern "C" char DamageType_142348D70;
extern "C" Instance* Instance_141056980(void*, void*, void*);
extern "C" const char BadDamageInfo_14143F260[];
}

using namespace ServerHandles;

// @decomp va=0x140b38d70 symbol=Server_ResolveEntityHandle status=cleaned name=Server_ResolveEntityHandle subsys=particles
extern "C" DECOMP_NOINLINE Entity* Server_ResolveEntityHandle(void*, u32* handle)
{
    u32 value;
    _addcarry_u32(0, *handle, 0, &value);
    if (Entity* result = Resolve(value))
        return result;
    return nullptr;
}

// @decomp va=0x140b52ec0 symbol=Server_GetActiveWeapon status=cleaned name=Server_GetActiveWeapon subsys=particles
extern "C" DECOMP_NOINLINE Entity* Server_GetActiveWeapon(Entity* self, int slot)
{
    if (u32(slot) >= 3)
    {
        Error_1408DDB70(BadActive_141432F38, slot);
        return nullptr;
    }
    return ResolveMasked(self->methods->inventory(self)->active[slot]);
}

// @decomp va=0x140b54180 symbol=Server_GetNormalWeapon status=cleaned name=Server_GetNormalWeapon subsys=particles
extern "C" DECOMP_NOINLINE Entity* Server_GetNormalWeapon(Entity* self, int slot)
{
    if (u32(slot) >= 9)
    {
        Error_1408DDB70(BadNormal_141432F70, slot);
        return nullptr;
    }
    return ResolveMasked(self->methods->inventory(self)->normal[slot]);
}

// @decomp va=0x140b54880 symbol=FindActive_140B54880 status=cleaned name=FindActive subsys=particles
extern "C" DECOMP_NOINLINE Entity* FindActive_140B54880(Entity* self)
{
    for (u32 handle : self->methods->activeInventory(self)->active)
    {
        if (Entity* weapon = Resolve(handle))
            return weapon;
    }
    return nullptr;
}

// @decomp va=0x140b559f0 symbol=Server_ReadActiveWeaponData status=cleaned name=Server_ReadActiveWeaponData subsys=particles
extern "C" DECOMP_NOINLINE int Server_ReadActiveWeaponData(Entity* self, int slot)
{
    if (u32(slot) >= 3)
    {
        Error_1408DDB70(InvalidSlot_141433AB0, slot);
        return 0;
    }
    Entity* weapon = Resolve(self->methods->inventory(self)->active[slot]);
    if (weapon)
        return Field<int>(weapon, 0x1224);
    Error_1408DDB70(NoWeapon_141433A60);
    return 0;
}

// @decomp va=0x140b6c410 symbol=Server_ViewModelGetIndex status=cleaned name=CBaseViewModel::vfunc_138 subsys=particles
extern "C" DECOMP_NOINLINE int Server_ViewModelGetIndex(Entity* self)
{
    Entity* target = Resolve(Field<u32>(self, 0x15b8));
    if (!target)
        return -1;
    return Field<int>(self, 0x15bc + 4 * s64(Field<int>(target, 0x1320)));
}

// @decomp va=0x140bb2bd0 symbol=DamageInfo_GetEntity1 status=cleaned name=DamageInfo_GetEntity1 subsys=particles
extern "C" DECOMP_NOINLINE Entity* DamageInfo_GetEntity1(void* value)
{
    Instance* instance;
    if (value && (instance = Instance_141056980(value, value, &DamageType_142348D70)))
        return ResolveMasked(instance->data->handles[1]);
    Error_1408DDB70(BadDamageInfo_14143F260);
    return nullptr;
}

// @decomp va=0x140bb2c30 symbol=DamageInfo_GetEntity0 status=cleaned name=DamageInfo_GetEntity0 subsys=particles
extern "C" DECOMP_NOINLINE Entity* DamageInfo_GetEntity0(void* value)
{
    Instance* instance;
    if (value && (instance = Instance_141056980(value, value, &DamageType_142348D70)))
        return ResolveMasked(instance->data->handles[0]);
    Error_1408DDB70(BadDamageInfo_14143F260);
    return nullptr;
}

// @decomp va=0x140bb2c90 symbol=DamageInfo_GetEntity2 status=cleaned name=DamageInfo_GetEntity2 subsys=particles
extern "C" DECOMP_NOINLINE Entity* DamageInfo_GetEntity2(void* value)
{
    Instance* instance;
    if (value && (instance = Instance_141056980(value, value, &DamageType_142348D70)))
        return ResolveMasked(instance->data->handles[2]);
    Error_1408DDB70(BadDamageInfo_14143F260);
    return nullptr;
}

// @decomp va=0x140bf3200 symbol=Server_MeleeGetAttackHitEntity status=cleaned name=Server_MeleeGetAttackHitEntity subsys=particles
extern "C" DECOMP_NOINLINE Entity* Server_MeleeGetAttackHitEntity(Entity* self)
{
    if (!Field<bool>(self, 0x6ecc) && Field<int>(self, 0x6ee0) <= 0)
    {
        Error_1408DDB70(NotMelee_14145A400);
        return nullptr;
    }
    return ResolveMasked(Field<u32>(self, 0x6ed4));
}

// @decomp va=0x140bf5810 symbol=Server_TargetValid status=cleaned name=Server_TargetValid subsys=particles
extern "C" DECOMP_NOINLINE bool Server_TargetValid(Entity* self)
{
    if (Resolve(Field<u32>(self, 0x6890)))
        return true;
    return false;
}

// @decomp va=0x140bf5850 symbol=Server_TargetInactive status=cleaned name=Server_TargetInactive subsys=particles
extern "C" DECOMP_NOINLINE bool Server_TargetInactive(Entity* self)
{
    if (Resolve(Field<u32>(self, 0x6890)))
        return Field<int>(self, 0x68c0) <= 0;
    return false;
}

// @decomp va=0x140bf5890 symbol=Server_TargetActive status=cleaned name=Server_TargetActive subsys=particles
extern "C" DECOMP_NOINLINE bool Server_TargetActive(Entity* self)
{
    if (Resolve(Field<u32>(self, 0x6890)))
        return Field<int>(self, 0x68c0) > 0;
    return false;
}
