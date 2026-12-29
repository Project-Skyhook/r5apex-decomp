// Server move to.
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
extern "C" bool IsFinite_1401F9060(const Vector*);
extern "C" const Vector& GetAbsolute_140B38600(Mover*);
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
    byte pad3[0x450 - 0x234];
    Vector absolute;
    byte pad4[0x554 - 0x45c];
    Vector local;
    byte pad5[0x14dc - 0x560];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    Vector end;
    float startTime;
    float endTime, accel, decel;
    Vector first, second;
    byte pad9[0x15cc - 0x1524];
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

// @decomp va=0x140c22d50 symbol=MoveTo_140C22D50 status=cleaned name=MoveTo subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveTo_140C22D50(Mover* __restrict self, const Vector& dest, float duration, float accel, float decel)
{
    if (self->physics)
        return Error_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    if (!ValidTime_14088FDD0(duration, accel, decel))
        return;
    if (!IsFinite_1401F9060(&dest))
        return Error_1408DDB70("Destination isn't finite (%g, %g, %g)\n", dest.x, dest.y, dest.z);
    const float limit = 131072.0f;
    if (!(dest.x >= -limit && dest.x <= limit && dest.y >= -limit &&
          dest.y <= limit && dest.z >= -limit && dest.z <= limit))
        return Error_1408DDB70("Destination is outside max range of %g (%g, %g, %g)\n", 65536.0, dest.x, dest.y, dest.z);
    UpdateMovement_140C217E0(self, true);
    if (self->moveMode != 1)
    {
        self->Changed();
        self->moveMode = 1;
    }
    if (self->useLocal)
        self->Set(self->start, self->local);
    else
        self->Set(self->start, GetAbsolute_140B38600(self));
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
    self->Set(self->end, dest);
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
