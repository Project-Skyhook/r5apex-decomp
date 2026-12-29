// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CreateWeapon implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
}
extern "C" byte* Create_140CF9780(const char*, const Vector*, const Vector*, byte*);
extern "C" void Remove_140E37010(byte*);
extern "C" void InitWeapon_140FFB010(byte*, const char*);
extern "C" void UpdateWeapon_14101E1E0(byte*);
extern "C" void Spawn_140E39180(byte*);
extern "C" void WeaponTouch_140FFC660(byte*, byte*);
extern "C" void ChangeModel_140B61AB0(byte*, const char*);
extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);
extern "C" void RotateBounds_14042F4C0(const Matrix*, const Vector*, const Vector*, Vector*, Vector*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetBounds_140B73330(byte*, const Vector*, const Vector*);

static FORCEINLINE void SetInt(byte* self, size_t offset, int value)
{
    if (Field<int>(self, offset) != value)
    {
        Changed(self);
        Field<int>(self, offset) = value;
    }
}

// @decomp va=0x140feaff0 symbol=CreateWeapon_140FEAFF0 status=cleaned name=CreateWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* CreateWeapon_140FEAFF0(const char* name, int index,
    const Vector* origin, const Vector* angles, byte* owner, bool first, bool second)
{
    using GetWeapon = byte*(*)(byte*);
    byte* entity = Create_140CF9780("weaponx", origin, angles, owner);
    byte* weapon = entity ? Field<GetWeapon*>(entity, 0)[0x250 / 8](entity) : nullptr;
    if (!weapon)
    {
        if (entity)
            Remove_140E37010(entity + 0x40);
        return nullptr;
    }
    InitWeapon_140FFB010(weapon, name);
    SetInt(weapon, 0x1578, index);
    SetInt(weapon, 0x157c, index);
    UpdateWeapon_14101E1E0(weapon);
    if (first)
        SetInt(weapon, 0x5b4, Field<int>(weapon, 0x5b4) | 1);
    if (second)
        SetInt(weapon, 0x5b4, Field<int>(weapon, 0x5b4) | 4);
    Spawn_140E39180(weapon);
    if (!owner)
    {
        Field<void(*)(byte*, byte*)>(weapon, 0x490) = WeaponTouch_140FFC660;
        byte* data = Field<byte*>(weapon, 0x15a8);
        u16 offset = Field<u16>(data, 0x56);
        const char* model = reinterpret_cast<char*>(data + 0x6f8) + (offset ? offset : Field<u16>(weapon, 0x2776));
        ChangeModel_140B61AB0(weapon, model);
        Vector mins = Field<Vector>(weapon, 0x338);
        Vector maxs = Field<Vector>(weapon, 0x344);
        Matrix rotation;
        AngleMatrix_14042CFC0(angles, &rotation);
        RotateBounds_14042F4C0(&rotation, &mins, &maxs, &mins, &maxs);
        SetSolid_140B72690(weapon + 0x328, 2);
        SetBounds_140B73330(weapon + 0x328, &mins, &maxs);
    }
    return weapon;
}
