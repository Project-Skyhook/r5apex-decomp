// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

using Think = void (*)(byte*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

#include <float.h>
struct Vector { float x, y, z; };

extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" __declspec(noalias) void AngleVectors_14042C150(const Vector*, Vector*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" void MissileFlightThink_140FC9BE0(byte*);
extern "C" int LookupMissileEffect_14101B260(const char*, const char*);

static FORCEINLINE void Launch(byte* self, float speed)
{
    Field<float>(self, 0x2470) = speed;
    Vector forward;
    AngleVectors_14042C150(&Field<Vector>(self, 0x560), &forward);
    Vector velocity = { forward.x * speed, forward.y * speed, forward.z * speed };
    SetVelocity_140D01D90(self, velocity);
}

static FORCEINLINE void SetMissileEffect(byte* self, const char* effect)
{
    int index = LookupMissileEffect_14101B260("CMissile::IgniteThink", effect);
    if (Field<int>(self, 0x1218) != index)
    {
        MarkChanged(self);
        Field<int>(self, 0x1218) = index;
    }
}

// @decomp va=0x140fc9010 symbol=MissileIgnite_140FC9010 status=cleaned name=MissileIgnite subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileIgnite_140FC9010(byte* self)
{
    SetMoveType_140CFA4A0(self, 4, Field<int>(self, 0x1f04) ? 3 : 0);
    byte* collision = self + 0x328;
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) & ~4);
    bool staged = Field<bool>(self, 0x2388);
    GlobalState* globals = g_ThinkGlobals_14D4EC368;
    Field<float>(self, 0x2550) = globals->time;
    float speed = Field<float>(self, 0x2150);
    speed = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(speed), _mm_set_ss(FLT_MIN)));
    if (staged)
    {
        float end = Field<float>(self, 0x214c) / speed + Field<float>(self, 0x1220);
        if (end > globals->time)
        {
            Launch(self, speed);
            globals = g_ThinkGlobals_14D4EC368;
            float remaining = end - static_cast<volatile float&>(globals->time);
            Field<Think>(self, 0x38) = MissileIgnite_140FC9010;
            SetNextThink_140B5CEC0(self, remaining + globals->time, nullptr);
            const char* effect = Field<const char*>(self, 0x21f0);
            if (*effect)
                SetMissileEffect(self, effect);
            return;
        }
    }

    Launch(self, Field<float>(self, 0x24e8));
    Field<Think>(self, 0x38) = MissileFlightThink_140FC9BE0;
    SetNextThink_140B5CEC0(self, g_ThinkGlobals_14D4EC368->time, nullptr);
    self[0x2400] = 1;
    if (self[0x2388] && *Field<const char*>(self, 0x21f0))
        SetMissileEffect(self, Field<const char*>(self, 0x21d8));
}
