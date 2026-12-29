// Server start angular move.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <cmath>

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
static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
extern "C" const Vector& GetAbsAngles_140B38640(Mover*);
extern "C" Vector g_zero_167215070;
extern "C" void SetAngularVelocity_140D026B0(Mover*, const Vector&);
struct Mover
{
    struct Methods
    {
        void* slots[0x9c0/8];
        void (*Start)(Mover*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x560 - 0x5a];
    Vector local;
    byte pad5[0x158c - 0x56c];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    byte pad7[12];
    float startTime;
    byte pad8[12];
    Vector first;
    float speed;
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

// @decomp va=0x140c23ca0 symbol=StartAngularMove_140C23CA0 status=cleaned name=StartAngularMove subsys=server_and_world
extern "C" DECOMP_NOINLINE void StartAngularMove_140C23CA0(Mover* __restrict self, const Vector& first, float speed)
{
    if (self->physics)
        return Error_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    float x = float(std::fabs(double(first.x)));
    float y = float(std::fabs(double(first.y)));
    float z = float(std::fabs(double(first.z)));
    if (Max(Max(x, y), z) <= 0.01f || speed == 0)
    {
        if (self->moveMode != 0)
        {
            self->Changed();
            self->moveMode = 0;
        }
        SetAngularVelocity_140D026B0(self, g_zero_167215070);
    }
    else
    {
        UpdateMovement_140C217E0(self, true);
        if (self->moveMode != 2)
        {
            self->Changed();
            self->moveMode = 2;
        }
        if (self->useLocal)
            self->Set(self->start, self->local);
        else
            self->Set(self->start, GetAbsAngles_140B38640(self));
        const float& time = g_globals_14D4EC368->time;
        if (self->startTime != time)
        {
            self->Changed();
            self->startTime = time;
        }
        self->Set(self->first, first);
        if (self->speed != speed)
        {
            self->Changed();
            self->speed = speed;
        }
    }
    self->methods->Start(self);
}
