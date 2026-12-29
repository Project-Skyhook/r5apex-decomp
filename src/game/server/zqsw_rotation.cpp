// Server script mover rotation.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void UpdateMovement_140C217E0(Mover*, bool);

struct Vector { float x, y, z; };
extern "C" bool ValidTime_14088FDD0(float, float, float);
extern "C" void CalcAbsPosition_140D00790(Mover*);
static FORCEINLINE bool Finite(float f)
{
    return (*reinterpret_cast<u32*>(&f) & 0x7f800000) != 0x7f800000;
}
struct Mover
{
    struct Methods
    {
        void* slots[0x9c0/8];
        void (*Start)(Mover*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x230 - 0x5a];
    u32 flags;
    byte pad3[0x45c - 0x234];
    Vector absolute;
    byte pad4[0x560 - 0x468];
    Vector local;
    byte pad5[0x158c - 0x56c];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    Vector end;
    float startTime;
    float endTime, accel, decel;
    byte pad9[0x15cc - 0x15bc];
    bool physics;

    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void Set(Vector& dest, const Vector& source)
    {
        if (source.x != dest.x || source.y != dest.y || source.z != dest.z)
        {
            Changed();
            dest.x = source.x;
            _WriteBarrier();
            dest.y = source.y;
            dest.z = source.z;
        }
    }
};
}

// @decomp va=0x140c23810 symbol=RotateTo_140C23810 status=cleaned name=CScriptMover::RotateTo subsys=server_and_world
extern "C" DECOMP_NOINLINE void RotateTo_140C23810(Mover* __restrict self, const Vector& dest, float duration, float accel, float decel)
{
    if (self->physics)
        return Error_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    if (!ValidTime_14088FDD0(duration, accel, decel))
        return;
    for (int i = 0; i < 3; ++i)
    {
        float angle = (&dest.x)[i];
        if (angle < -360.f || angle > 360.f)
            return Error_1408DDB70("Angle values must be between -360.0 and 360.0. (%s is %f)\n",
                i == 0 ? "pitch" : i == 1 ? "yaw" : "roll", angle);
    }
    Vector angles = {dest.x, dest.y, dest.z};
    if (!Finite(angles.x) || !Finite(angles.y) || !Finite(angles.z))
        return Error_1408DDB70("Invalid QAngle created from input! QAngle: < %f, %f, %f >. Input: < %f, %f, %f >\n",
            angles.x, angles.y, angles.z, dest.x, dest.y, dest.z);
    UpdateMovement_140C217E0(self, true);
    if (self->moveMode != 1)
    {
        self->Changed();
        self->moveMode = 1;
    }
    if (self->useLocal)
        self->Set(self->start, self->local);
    else
    {
        if (u8(self->flags >> 11) & 1)
            CalcAbsPosition_140D00790(self);
        self->Set(self->start, self->absolute);
    }
    self->Set(self->end, angles);
    const float& time = g_globals_14D4EC368->time;
    if (self->startTime != time)
    {
        self->Changed();
        self->startTime = time;
    }
    float endTime = g_globals_14D4EC368->time + duration;
    if (self->endTime != endTime)
    {
        self->Changed();
        self->endTime = endTime;
    }
    if (self->accel != accel)
    {
        self->Changed();
        self->accel = accel;
    }
    if (self->decel != decel)
    {
        self->Changed();
        self->decel = decel;
    }
    self->methods->Start(self);
}
