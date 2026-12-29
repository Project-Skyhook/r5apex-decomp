// Physics object virtual method forwarding thunks
#include "tier0/platform.h"

extern "C" void Sub_140A889B0(void* object, const float* position, const float* angles, bool teleport, bool extra); // 0x140a889b0
extern "C" void Sub_140F63450(void* object, float* result); // 0x140f63450

// @decomp va=0x140a6f2c0 symbol=C_PhysicsObject_Forward_140A6F2C0 status=cleaned name=C_PhysicsObject::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_Forward_140A6F2C0(byte* self, const float* position, const float* angles, bool teleport, bool)
{
    Sub_140A889B0(*reinterpret_cast<void**>(self + 8), position, angles, teleport, false);
}

// @decomp va=0x140f519d0 symbol=PhysicsObject_Forward_140F519D0 status=cleaned name=PhysicsObject::vfunc_39 subsys=particles
extern "C" DECOMP_NOINLINE void PhysicsObject_Forward_140F519D0(byte* self, float* result)
{
    Sub_140F63450(*reinterpret_cast<void**>(self + 8), result);
}
