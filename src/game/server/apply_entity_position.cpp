#include "mathlib/vector.h"
#include <intrin.h>

extern "C" void UpdateAbsPosition_140D00790(u8*);
extern "C" Vector* GetAdjustedPosition_140BF15D0(u8*, Vector*);
extern "C" void ApplyPosition_140BEF170(u8*, Vector*);

// @decomp va=0x140bef3e0 symbol=ApplyEntityPosition_140BEF3E0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void ApplyEntityPosition_140BEF3E0(u8* self)
{
    u8 flags = u8(*reinterpret_cast<u32*>(self + 0x230) >> 11);
    if (flags & 1)
        UpdateAbsPosition_140D00790(self);
    Vector position = *reinterpret_cast<Vector*>(self + 0x450);
    if (self[0x308] == 12)
    {
        Vector temp;
        auto p = GetAdjustedPosition_140BF15D0(self, &temp);
        float x = p->x;
        float y = p->y;
        _ReadBarrier();
        position.x = x;
        position.z = p->z;
        position.y = y;
    }
    ApplyPosition_140BEF170(self, &position);
}
