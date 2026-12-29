// Server start vector move.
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
extern "C" void CalcAbsolutePosition_140D00790(Mover*);

struct Vector { float x, y, z; };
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
    byte pad7[12];
    float startTime;
    byte pad8[12];
    Vector first, second;
    byte pad9[0x15cc - 0x1524];
    bool physics;

    bool Dirty() const { return (flags >> 11) & 1; }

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
            dest.y = source.y;
            dest.z = source.z;
        }
    }
};
}

// @decomp va=0x140c23530 symbol=StartVectorMove_140C23530 status=cleaned name=StartVectorMove subsys=server_and_world
extern "C" DECOMP_NOINLINE void StartVectorMove_140C23530(Mover* self, const Vector& first, const Vector& second)
{
    if (self->physics)
        return Error_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    UpdateMovement_140C217E0(self, true);
    if (self->moveMode != 3)
    {
        self->Changed();
        self->moveMode = 3;
    }
    if (self->useLocal)
        self->Set(self->start, self->local);
    else
    {
        if (self->Dirty())
            CalcAbsolutePosition_140D00790(self);
        self->Set(self->start, self->absolute);
    }
    self->Set(self->first, first);
    self->Set(self->second, second);
    const float& time = g_globals_14D4EC368->time;
    if (self->startTime != time)
    {
        self->Changed();
        self->startTime = time;
    }
    self->methods->Start(self);
}
