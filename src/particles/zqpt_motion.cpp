// Particles: updates motion controller state.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct Motion
{
    u8 pad[0x124];
    Vector origin;
    Vector velocity;
};
struct Controller
{
    struct Methods
    {
        void* reserved[16];
        void (*Update)(Controller*, Vector&, Vector&, float, void*);
    }* methods;
    void* reserved;
    Motion* motion;
};
struct Globals
{
    u8 pad[0x30];
    float interval;
};
extern "C" Globals* g_Globals_14D4EC368;

FORCEINLINE void CopyVector(Vector& dest, const Vector& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}
}

// @decomp va=0x140ba3a90 symbol=UpdateMotion_140BA3A90 status=cleaned name=UpdateMotion subsys=particles
extern "C" DECOMP_NOINLINE void UpdateMotion_140BA3A90(Controller* self, void* context)
{
    Vector origin = self->motion->origin;
    Vector velocity = self->motion->velocity;
    self->methods->Update(self, origin, velocity, g_Globals_14D4EC368->interval, context);
    CopyVector(self->motion->origin, origin);
    CopyVector(self->motion->velocity, velocity);
}

