#include "mathlib/vector.h"
extern "C" Vector g_VecZero_167215060;
extern "C" void DevWarning_8ddb70(const char*, ...);

// @decomp va=0x1409dfb40 size=162 status=cleaned symbol=C_Missile_SetTargetPos_1409DFB40
extern "C" DECOMP_NOINLINE void C_Missile_SetTargetPos_1409DFB40(u8* self, u8* target, const Vector* pos) {
    if (!(*reinterpret_cast<bool (__fastcall**)(void*)>(*reinterpret_cast<u8**>(self) + 0x3c0))(self)) {
        DevWarning_8ddb70("Attempted to set target for client-side networked missile");
    } else {
        *reinterpret_cast<u32*>(self + 0x2864) = target ? *reinterpret_cast<u32*>(target + 0x08) : 0xffffffffu;
        reinterpret_cast<Vector*>(self + 0x2868)->x = g_VecZero_167215060.x;
        reinterpret_cast<Vector*>(self + 0x2868)->y = g_VecZero_167215060.y;
        reinterpret_cast<Vector*>(self + 0x2868)->z = g_VecZero_167215060.z;
    }
    reinterpret_cast<Vector*>(self + 0x2868)->x = pos->x;
    reinterpret_cast<Vector*>(self + 0x2868)->y = pos->y;
    reinterpret_cast<Vector*>(self + 0x2868)->z = pos->z;
}
