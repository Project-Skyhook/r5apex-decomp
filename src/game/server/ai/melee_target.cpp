// @decomp-flags /fp:precise /d2SSAOptimizer-
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct CAI_MeleeSelf
{
    void** vtable;     // +0x00
    u8 pad08[0x5a2c];
    u32 flags5a34;     // +0x5a34
    u32 flags5a38;     // +0x5a38
};

extern "C" const Vector* __fastcall Ent_GetAbsOrigin_140B38600(void* ent);
extern "C" f32 __fastcall CAI_GetTargetAngle_140CB5EA0(CAI_MeleeSelf* self);

}

// @decomp va=0x140ea3c50 symbol=CAI_CanMeleeTarget status=cleaned name=CAI_CanMeleeTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_CanMeleeTarget(CAI_MeleeSelf* self)
{
    typedef void* (__fastcall* GetEnemyFn)(CAI_MeleeSelf*);
    void* enemy = reinterpret_cast<GetEnemyFn>(self->vtable[0x3f8 / 8])(self);
    if (!enemy)
        goto endTest;

    if (!(self->flags5a38 & 1) || !(static_cast<u8>(self->flags5a34 >> 13) & 1))
        goto endTest;

    {
        Vector displacement;
        {
            const Vector* a = Ent_GetAbsOrigin_140B38600(self);
            const Vector* b = Ent_GetAbsOrigin_140B38600(enemy);
            const float x = a->x;
            const float y = a->y;
            const float z = a->z;
            displacement.x = x - b->x;
            displacement.y = y - b->y;
            displacement.z = z - b->z;
        }
        const float dx = displacement.x;
        const float dy = displacement.y;
        const float dz = displacement.z;
        if (dx * dx + dy * dy + dz * dz < 4000000.0f && CAI_GetTargetAngle_140CB5EA0(self) < 300.0f)
        {
            _ReadBarrier();
            return true;
        }
    }
endTest:
    return false;
}
