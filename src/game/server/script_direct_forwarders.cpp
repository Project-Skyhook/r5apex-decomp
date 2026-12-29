// Server script entity mover physics forwarding thunk.
#include "tier0/platform.h"

extern "C" void SQ_FieldError_8DDB70(const char* format, ...); // 0x1408ddb70
extern "C" void Sub_140DC7F40(void* self, u8 a, u8 b, u8 c); // 0x140dc7f40

// @decomp va=0x140bf4750 symbol=Method_Forward_140BF4750 status=cleaned name=sub_140bf4750 subsys=particles
extern "C" DECOMP_NOINLINE void Method_Forward_140BF4750(void* self, u8 a, u8 b, u8 c)
{
    Sub_140DC7F40(self, a, b, c);
}

// @decomp va=0x140c1fb10 symbol=Method_SetMoverPhysics_140C1FB10 status=cleaned name=Method_SetMoverPhysics subsys=server_and_world
extern "C" DECOMP_NOINLINE void Method_SetMoverPhysics_140C1FB10(byte* self, float value)
{
    if (!self[0x15cc])
    {
        SQ_FieldError_8DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    reinterpret_cast<volatile byte*>(self)[0x13f8] = 1;
    *reinterpret_cast<volatile float*>(self + 0x13f0) = value;
}
