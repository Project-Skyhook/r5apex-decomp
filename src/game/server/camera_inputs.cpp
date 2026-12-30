#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Camera
{
    void** methods;
    byte pad[0x38 - 8];
    void (*think)(Camera*);
    byte gap[0xb10 - 0x40];
    u32 m_hPlayer;
    byte gap2[0xb60 - 0xb14];
    float trackSpeed;
};

struct Input
{
    struct Activator
    {
        void* methods;
        u32 handle;
    }* activator;
    void* caller;
    float speed;
    byte pad[0x10];
    int type;
};

struct Globals
{
    byte pad[0x10];
    float curtime;
};

extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" void ReturnToEyes_140E2D260(Camera*);
extern "C" void SetNextThink_140B5CEC0(Camera*, float, int);
}

// @decomp va=0x140e2bdf0 size=48 symbol=Camera_InputEnable_140E2BDF0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Camera_InputEnable_140E2BDF0(Camera* self, const Input& input)
{
    self->m_hPlayer = input.activator ? input.activator->handle : ~0u;
    _ReadWriteBarrier();
    using Enable = void (*)(Camera*);
    reinterpret_cast<Enable>(self->methods[0x898 / 8])(self);
}

// @decomp va=0x140e2be20 size=10 symbol=Camera_InputDisable_140E2BE20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Camera_InputDisable_140E2BE20(Camera* self)
{
    using Disable = void (*)(Camera*);
    reinterpret_cast<Disable>(self->methods[0x8a0 / 8])(self);
}

// @decomp va=0x140e2be30 size=31 symbol=Camera_InputReturnToEyes_140E2BE30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Camera_InputReturnToEyes_140E2BE30(Camera* self)
{
    self->think = ReturnToEyes_140E2D260;
    SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime, 0);
}

// @decomp va=0x140e2be50 size=32 symbol=Camera_InputSetTrackSpeed_140E2BE50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Camera_InputSetTrackSpeed_140E2BE50(Camera* self, const Input& input)
{
    self->trackSpeed = input.type == 1 ? input.speed : 0.0f;
}
