// Server script mover: sets 3D and 2D physics movement parameters.
#include "tier0/platform.h"

namespace ScriptMoverState
{
struct Mover
{
    byte pad[0x13c0];
    int mode;
    byte gap[0x14];
    unsigned value[3];
    byte tail[0x15cc - 0x13e4];
    bool physicsMovement;
};
extern "C" void ScriptError_1408DDB70(const char*, ...);

template<int mode>
static FORCEINLINE void SetMovement(Mover* self, const unsigned* value)
{
    if (!self->physicsMovement)
    {
        ScriptError_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->mode = mode;
    self->value[0] = value[0];
    self->value[1] = value[1];
    self->value[2] = mode == 3 ? 0 : value[2];
}
}
using namespace ScriptMoverState;

// @decomp va=0x140c1f9e0 symbol=SetMovement3D_140C1F9E0 status=cleaned name=SetMovement3D subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMovement3D_140C1F9E0(Mover* self, const unsigned* value)
{
    SetMovement<2>(self, value);
}

// @decomp va=0x140c1fa60 symbol=SetMovement2D_140C1FA60 status=cleaned name=SetMovement2D subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMovement2D_140C1FA60(Mover* self, const unsigned* value)
{
    SetMovement<3>(self, value);
}
