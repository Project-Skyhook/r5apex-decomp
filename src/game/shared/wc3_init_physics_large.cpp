// Source Engine game/shared: CWeaponX::WeaponInitPhysics implementation.
#include "tier0/platform.h"

struct PhysicsObject
{
    struct Methods
    {
        void* pad[0xb8 / 8];
        void (*Wake)(PhysicsObject*);
    }* methods;
};

extern "C" void DestroyPhysics_140B5D750(byte*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" const void* GetAngles_140B38640(byte*);
extern "C" const void* GetOrigin_140B38600(byte*);
extern "C" PhysicsObject* CreatePhysics_140BD60B0(byte*, int, const void*, const void*, void*);
extern "C" void SetPhysics_140B5D5E0(byte*, PhysicsObject*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);

static FORCEINLINE PhysicsObject* CreateObject(byte* weapon, int flags)
{
    if (*reinterpret_cast<short*>(weapon + 0x58) == -1 || (weapon[0x230] & 1))
        return nullptr;
    using Prepare = void (*)(byte*);
    (*reinterpret_cast<Prepare**>(weapon))[0x570 / 8](weapon);
    int oldSolid = weapon[0x354];
    int oldFlags = *reinterpret_cast<int*>(weapon + 0x350);
    SetSolid_140B72690(weapon + 0x328, 3);
    SetFlags_140B72A90(weapon + 0x328, flags);
    int model = *reinterpret_cast<short*>(weapon + 0xde);
    PhysicsObject* object = CreatePhysics_140BD60B0(weapon, model, GetOrigin_140B38600(weapon), GetAngles_140B38640(weapon), nullptr);
    if (object)
    {
        SetPhysics_140B5D5E0(weapon, object);
        SetMoveType_140CFA4A0(weapon, 7, 0);
        object->methods->Wake(object);
    }
    else
    {
        SetSolid_140B72690(weapon + 0x328, oldSolid);
        SetFlags_140B72A90(weapon + 0x328, oldFlags);
    }
    return object;
}

// @decomp va=0x140ffdd90 symbol=WeaponInitPhysics_140FFDD90 status=cleaned name=CWeaponX::WeaponInitPhysics subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponInitPhysics_140FFDD90(byte* weapon)
{
    DestroyPhysics_140B5D750(weapon);
    int flags = *reinterpret_cast<int*>(weapon + 0x350);
    return CreateObject(weapon, flags | 8) != nullptr;
}
