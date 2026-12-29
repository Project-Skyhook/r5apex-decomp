// Server CBaseViewModel transmit mask accessor.
// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace ServerEntityVariants
{
struct WeaponName
{
    u8 reserved[6];
    char name[64];
};

struct OffhandWeapon
{
    u8 reserved[0x15a8];
    WeaponName* info;
    u8 gap[0x2750 - 0x15b0];
    int mode;
    u8 gap2[0x2948 - 0x2754];
    u16 weaponIndex;
};

struct Entity;
struct EntityMethods
{
    void* reserved[74];
    OffhandWeapon* (*GetWeapon)(Entity*);
    void* gap[18];
    bool (*IsPlayer)(Entity*);
};
struct Entity
{
    EntityMethods* methods;
};

struct EntityAngles
{
    u8 reserved[0x560];
    Vector localAngles;
};

struct ServerEntry
{
    Entity* entity;
    u32 serial;
    u8 reserved[0x24];
};

extern ServerEntry entities_14241F1A8[65536];
extern void RaiseError_1408DDB70(const char*, ...);
extern u16 InvalidWeaponIndex_140C73030();
extern void SelectOffhand_140B534A0(Entity*, int, OffhandWeapon*, u8);
extern float FMod_141201D94(float, float);

static FORCEINLINE Entity* ResolveHandle(const u32& handle)
{
    const u32 value = handle;
    if (value != 0xffffffffu)
    {
        if (entities_14241F1A8[u16(value)].serial == (value >> 16))
            return entities_14241F1A8[u16(value)].entity;
    }
    return nullptr;
}
}
using namespace ServerEntityVariants;

// @decomp va=0x140b53590 symbol=ServerCombatChar_SetSelectedOffhand status=cleaned name=sub_140b53590 subsys=particles
extern "C" DECOMP_NOINLINE void ServerCombatChar_SetSelectedOffhand(
    Entity* pThis, u32 nSlot, Entity* pEnt)
{
    if (nSlot >= 3u)
    {
        RaiseError_1408DDB70("SetSelectedOffhand(): Invalid weapon slot specified: %d", nSlot);
        return;
    }
    OffhandWeapon* pWep;
    if (pEnt && (pWep = pEnt->methods->GetWeapon(pEnt)) != nullptr)
    {
        if ((u32)(pWep->mode - 1) > 4u)
        {
            u16 weaponIndex = pWep->weaponIndex;
            if (weaponIndex == InvalidWeaponIndex_140C73030())
                RaiseError_1408DDB70("SetSelectedOffhand(): Weapon %s is not an offhand.", "");
            else
                RaiseError_1408DDB70("SetSelectedOffhand(): Weapon %s is not an offhand.", pWep->info->name);
            return;
        }
        SelectOffhand_140B534A0(pThis, (s32)nSlot, pWep, 0);
        return;
    }
    RaiseError_1408DDB70("SetSelectedOffhand(): Entity was not a weapon or null.");
}

// @decomp va=0x140b5eeb0 symbol=ServerEntity_NormalizeLocalAngles status=cleaned name=sub_140b5eeb0 subsys=particles
extern "C" DECOMP_NOINLINE Vector* ServerEntity_NormalizeLocalAngles(EntityAngles* pThis, Vector* pOut)
{
    f32 x = FMod_141201D94(pThis->localAngles.x, 360.0f);
    if (x > 180.0f)
        x += -360.0f;
    else if (x < -180.0f)
        x += 360.0f;
    pOut->x = x;

    f32 y = FMod_141201D94(pThis->localAngles.y, 360.0f);
    if (y > 180.0f)
        y += -360.0f;
    else if (y < -180.0f)
        y += 360.0f;
    pOut->y = y;

    f32 z = FMod_141201D94(pThis->localAngles.z, 360.0f);
    if (z > 180.0f)
        z += -360.0f;
    else if (z < -180.0f)
        z += 360.0f;
    pOut->z = z;
    return pOut;
}

// @decomp va=0x140d0c880 symbol=CBaseViewModel_GetTransmitMask_140D0C880 status=cleaned name=CBaseViewModel::GetTransmitMask subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseViewModel_GetTransmitMask_140D0C880(u8* self, u64* outMask)
{
    outMask[0] = 0;
    outMask[1] = 0;
    Entity* owner = ResolveHandle(*(const u32*)(self + 0x15b0));
    if (owner && owner->methods->IsPlayer(owner))
    {
        u32 bit = (u32)(*(s16*)(reinterpret_cast<u8*>(owner) + 0x58) - 1);
        outMask[bit >> 6] |= (1ull << (bit & 0x3fu));
    }
}
