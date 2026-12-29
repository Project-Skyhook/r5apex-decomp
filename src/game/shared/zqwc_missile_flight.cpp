// Weapons and combat: updates missile flight state and flags during think.
#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

struct Vector { float x, y, z; };
extern "C" float* g_Globals_14D4EC368;
extern "C" Vector g_Zero_167215060;
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" __declspec(noalias) void GetVelocity_140FC9270(byte*, Vector*, float);
extern "C" __declspec(noalias) void VectorAngles_14042C5D0(const Vector&, Vector&);
extern "C" __declspec(noalias) void SetAngles_140D018F0(byte*, const Vector*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" void Update_140D00F10(byte*);
extern "C" bool ShouldFinish_140BCCFC0(byte*);
extern "C" void Finish_140FC8890(byte*, void*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x140fc9be0 symbol=MissileFlightThink_140FC9BE0 status=cleaned name=MissileFlightThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileFlightThink_140FC9BE0(byte* self)
{
    float& expire = Field<float>(self, 0x24ec);
    const float deadline = expire;
    float& last = Field<float>(self, 0x2550);
    float delta = g_Globals_14D4EC368[4] - last;
    last = g_Globals_14D4EC368[4];
    if (deadline != 0.f && g_Globals_14D4EC368[4] > deadline)
    {
        byte* collision = self + 0x328;
        SetFlags_140B72A90(collision, Field<int>(collision, 0x28) & ~4);
        expire = 0.f;
    }
    Vector velocity, angles;
    GetVelocity_140FC9270(self, &velocity, delta);
    VectorAngles_14042C5D0(velocity, angles);
    SetAngles_140D018F0((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), &angles);
    SetVelocity_140D01D90(self, velocity);
    if (byte(Field<u32>(self, 0x230) >> 12) & 1)
        Update_140D00F10(self);

    const Vector& current = Field<Vector>(self, 0x3dc);
    if ((g_Zero_167215060.x == current.x && g_Zero_167215060.y == current.y &&
         g_Zero_167215060.z == current.z && !Field<void*>(self, 0x23b8) &&
         (!self[0x24f0] || Field<float>(self, 0x2510) > 0.f)) || ShouldFinish_140BCCFC0(self))
        return Finish_140FC8890(self, nullptr);
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368[4], nullptr);
}


