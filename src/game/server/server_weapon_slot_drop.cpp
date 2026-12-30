// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BaseServerEnt
{
    void** vtbl;
    u8 pad[0x11f0 - 8];
    u32 m_hOwner;
    u8 reserved[0x1688 - 0x11f4];
    u8 m_weaponInventory[0x6390 - 0x1688];
    u32 m_slots[3];
};

struct ServerEntInfo
{
    void* pEntity;
    int32_t serial;
    u8 pad[0x24];
};
}

extern "C" ServerEntInfo g_ServerEntList_14241F1A8[];
extern "C" int32_t GetWeaponSlot_140B545F0(void* inventory, void* weapon);
extern "C" void Sub_140B69CC0(void* ent, int32_t a, int32_t b);
extern "C" void Sub_140B6A2D0(void* ent);

static inline BaseServerEnt* LookupAssignedHandle(uint32_t handle)
{
    ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(handle)];
    if (p->serial != static_cast<int32_t>(handle >> 16))
        return nullptr;
    return static_cast<BaseServerEnt*>(p->pEntity);
}

static inline BaseServerEnt* ServerLookupEntity(uint32_t handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    return LookupAssignedHandle(handle);
}

// @decomp va=0x140ffcc80 size=188 symbol=DropWeaponSlot_140FFCC80 status=cleaned name=sub_140ffcc80 subsys=weapons_and_combat
extern "C" void DropWeaponSlot_140FFCC80(BaseServerEnt* self)
{
    BaseServerEnt* owner = ServerLookupEntity(self->m_hOwner);
    if (!owner)
        return;
    if (!reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner))
        return;

    int32_t slot = GetWeaponSlot_140B545F0(owner->m_weaponInventory, self);
    if (static_cast<uint32_t>(slot) >= 3)
        return;

    uint32_t h = owner->m_slots[slot];
    BaseServerEnt* target;
    if (h == 0xFFFFFFFFu)
        target = nullptr;
    else
    {
        ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(h)];
        target = p->serial == static_cast<int32_t>(h >> 16) ? static_cast<BaseServerEnt*>(p->pEntity) : nullptr;
    }
    _ReadBarrier();
    if (target)
    {
        Sub_140B69CC0(target, 0, 0);
        Sub_140B6A2D0(target);
    }
}

extern "C" void* CBaseEntity_EnsureObjFD8_140B38A40(BaseServerEnt*);

// @decomp va=0x140ffc8e0 size=209 symbol=GetWeaponViewModel_140FFC8E0 status=cleaned name=sub_140ffc8e0 subsys=weapons_and_combat
extern "C" BaseServerEnt* GetWeaponViewModel_140FFC8E0(BaseServerEnt* self)
{
    BaseServerEnt* owner = ServerLookupEntity(self->m_hOwner);
    if (!owner)
        return nullptr;
    if (!reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner))
        return nullptr;

    int32_t slot = GetWeaponSlot_140B545F0(owner->m_weaponInventory, self);
    if (static_cast<uint32_t>(slot) >= 3)
        return nullptr;

    uint32_t h = owner->m_slots[slot];
    BaseServerEnt* target;
    if (h == 0xFFFFFFFFu)
        target = nullptr;
    else
    {
        ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(h)];
        target = p->serial == static_cast<int32_t>(h >> 16) ? static_cast<BaseServerEnt*>(p->pEntity) : nullptr;
    }
    _ReadBarrier();
    if (!target)
        return nullptr;
    if (!CBaseEntity_EnsureObjFD8_140B38A40(target))
        target = nullptr;
    return target;
}

// Keep the original 32-bit handle intact for the slot lookup after the sentinel check.
static FORCEINLINE BaseServerEnt* WeaponOwnerFromHandle(u32 handle)
{
    if (u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle))) == ~0u)
        return nullptr;
    return LookupAssignedHandle(handle);
}

// @decomp va=0x141013c30 size=199 symbol=IsWeaponViewModelVisible_141013C30 status=cleaned name=sub_141013c30 subsys=weapons_and_combat
extern "C" bool IsWeaponViewModelVisible_141013C30(BaseServerEnt* self)
{
    BaseServerEnt* owner = WeaponOwnerFromHandle(self->m_hOwner);
    if (!owner)
        return false;
    if (!reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner))
        return false;

    int32_t slot = GetWeaponSlot_140B545F0(owner->m_weaponInventory, self);
    if (static_cast<uint32_t>(slot) >= 3)
        return false;

    uint32_t h = owner->m_slots[slot];
    BaseServerEnt* target;
    if (h == 0xFFFFFFFFu)
        target = nullptr;
    else
    {
        ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(h)];
        target = p->serial == static_cast<int32_t>(h >> 16) ? static_cast<BaseServerEnt*>(p->pEntity) : nullptr;
    }
    _ReadBarrier();
    if (!target)
        return false;
    return (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(target) + 0xc8) & 32) == 0;
}

extern "C" byte* Entity_GetActiveSlotEntity_140DB61C0(BaseServerEnt*, byte*);
extern "C" int Entity_LookupSeq_140CCB100(byte*, int);

// @decomp va=0x140ffc9c0 size=270 symbol=WeaponSequenceComplete_140FFC9C0 status=cleaned name=sub_140ffc9c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponSequenceComplete_140FFC9C0(byte* self)
{
    int state = *reinterpret_cast<int*>(self + 0x121c);
    if (state == -1 || state == 0)
        return true;
    BaseServerEnt* owner = WeaponOwnerFromHandle(*reinterpret_cast<u32*>(self + 0x11f0));
    if (!owner || !reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner))
        return true;
    byte* model = Entity_GetActiveSlotEntity_140DB61C0(owner, self);
    if (!model)
        return true;

    int activity = Entity_LookupSeq_140CCB100(model, *reinterpret_cast<int*>(model + 0xfe0));
    auto inGroup = [activity](int base)
    {
        if (activity < base)
            return false;
        return activity <= base + 3 || unsigned(activity - base - 0x77) <= 3;
    };
    if (inGroup(0x1cc) || inGroup(0x1d0))
    {
        if (model[0x13b5])
            return *reinterpret_cast<float*>(model + 0x1408) >= 1.0f;
        return true;
    }
    return *reinterpret_cast<bool*>(model + 0xcf4);
}

extern "C" float Weapon_GetChargeFrac_sv_w3d(void*);

// @decomp va=0x14100ef00 size=133 symbol=Server_CanFireCharged_14100EF00 status=cleaned name=sub_14100ef00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Server_CanFireCharged_14100EF00(BaseServerEnt* self)
{
    if (reinterpret_cast<u8*>(self)[0x1ccf] && Weapon_GetChargeFrac_sv_w3d(self) < 1.0f)
        return false;
    BaseServerEnt* owner = WeaponOwnerFromHandle(self->m_hOwner);
    if (!owner)
        return true;
    typedef bool (*BoolFn)(void*);
    if (!reinterpret_cast<BoolFn>(owner->vtbl[0x2e8 / 8])(owner))
        return true;
    return *reinterpret_cast<void**>(reinterpret_cast<u8*>(owner) + 0x6578) != nullptr;
}
