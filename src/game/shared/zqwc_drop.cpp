// Server weapons: initializes a dropped weapon entity with fallback model and solid state.
// @decomp-flags /fp:precise /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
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

extern "C" byte g_UseFallback_14D4EBF4D;
extern "C" const char g_FallbackModel_141324120[];
extern "C" void ChangeModel_140B61AB0(byte*, const char*);
extern "C" void DestroyPhysics_140B5D750(byte*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetSolidFlags_140B72A90(byte*, int);
extern "C" void* GetAngles_140B38640(byte*);
extern "C" void* GetPosition_140B38600(byte*);
extern "C" byte* CreatePhysics_140BD60B0(byte*, int, void*, void*, void*);
extern "C" void AttachPhysics_140B5D5E0(byte*, byte*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);
extern "C" void FallThink_140FFE0F0(byte*);
extern "C" void SetThinkTime_140B5CEC0(byte*, float, void*);

static FORCEINLINE bool InitPhysics(byte* self)
{
    DestroyPhysics_140B5D750(self);
    int flags = Field<int>(self, 0x350);
    if (Field<short>(self, 0x58) == -1 || (self[0x230] & 1))
        return false;
    using Method = void(*)(byte*);
    Field<Method*>(self, 0)[0x570 / 8](self);
    int previous = self[0x354];
    int oldFlags = Field<int>(self, 0x350);
    SetSolid_140B72690(self + 0x328, 3);
    SetSolidFlags_140B72A90(self + 0x328, flags | 8);
    int model = Field<short>(self, 0xde);
    void* angles = GetAngles_140B38640(self);
    byte* physics = CreatePhysics_140BD60B0(self, model, GetPosition_140B38600(self), angles, nullptr);
    if (physics)
    {
        AttachPhysics_140B5D5E0(self, physics);
        SetMoveType_140CFA4A0(self, 7, 0);
        Field<Method*>(physics, 0)[0xb8 / 8](physics);
        return true;
    }
    SetSolid_140B72690(self + 0x328, previous);
    SetSolidFlags_140B72A90(self + 0x328, oldFlags);
    return false;
}

// @decomp va=0x140ffdef0 symbol=InitDroppedWeapon_140FFDEF0 status=cleaned name=InitDroppedWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitDroppedWeapon_140FFDEF0(byte* self, bool simulate)
{
    const char* model = g_FallbackModel_141324120;
    if (!g_UseFallback_14D4EBF4D)
    {
        byte* data = Field<byte*>(self, 0x15a8);
        u16 index = Field<u16>(data, 0x56);
        model = index ? reinterpret_cast<char*>(data + 0x6f8) + index :
                        reinterpret_cast<char*>(data + 0x6f8) + Field<u16>(self, 0x2776);
    }
    int saved = Field<int>(self, 0xb34);
    ChangeModel_140B61AB0(self, model);
    if (Field<int>(self, 0xb34) != saved)
    {
        Changed(self);
        Field<int>(self, 0xb34) = saved;
    }
    DestroyPhysics_140B5D750(self);
    if (!simulate || !InitPhysics(self))
    {
        SetMoveType_140CFA4A0(self, 0, 0);
        SetSolid_140B72690(self + 0x328, 2);
        SetSolidFlags_140B72A90(self + 0x328, Field<int>(self, 0x350) | 8);
    }
    Field<void(*)(byte*)>(self, 0x38) = FallThink_140FFE0F0;
    SetThinkTime_140B5CEC0(self, Field<float>(g_WeaponGlobals_14D4EC368, 0x28) + .1f, nullptr);
}
