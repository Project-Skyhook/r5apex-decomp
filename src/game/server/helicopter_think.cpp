#include "tier0/platform.h"

namespace
{
struct Helicopter
{
    void** methods;
    byte pad[0xa8 - 8];
    struct Controller
    {
        void** methods;
    }* controller;
};
}

// @decomp va=0x140d2aba0 size=22 symbol=Helicopter_CheckController_140D2ABA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Helicopter_CheckController_140D2ABA0(Helicopter* self)
{
    if (self->controller)
    {
        using Check = bool (*)(Helicopter::Controller*);
        return reinterpret_cast<Check>(self->controller->methods[0x30 / 8])(self->controller);
    }
    return false;
}

// @decomp va=0x140d2abc0 size=10 symbol=Helicopter_CallDyingThink_140D2ABC0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Helicopter_CallDyingThink_140D2ABC0(Helicopter* self)
{
    using Think = void (*)(Helicopter*);
    reinterpret_cast<Think>(self->methods[0xf48 / 8])(self);
}
