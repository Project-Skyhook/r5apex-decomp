// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" void BreakableBaseVfunc180_140D4BE50(u8* self, s32 a2, u8* a3);
extern "C" void EnableBoxMotion(u8*);

// @decomp va=0x140d8bd10 size=167 symbol=CPhysBox_VPhysicsCollision_140D8BD10 status=cleaned name=CPhysBox::vfunc_180 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysBox_VPhysicsCollision_140D8BD10(u8* self, s32 index, u8* pEvent)
{
    BreakableBaseVfunc180_140D4BE50(self, index, pEvent);
    u8* pObj = *reinterpret_cast<u8**>(pEvent + (index == 0 ? 8 : 0));
    if (*reinterpret_cast<float*>(self + 0xc24) == 0.0f)
        return;
    u8* ent = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(pObj) + 0x70))(pObj);
    if (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent) &&
        (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x5b4) >> 23) & 1))
        return;
    u8* pObj2 = *reinterpret_cast<u8**>(pEvent + (index == 0 ? 8 : 0));
    float mass = (*reinterpret_cast<float (**)(u8*)>(*reinterpret_cast<u8**>(pObj2) + 0xd0))(pObj2);
    if (mass * *reinterpret_cast<float*>(pEvent + 0x20) >= *reinterpret_cast<float*>(self + 0xc24))
        EnableBoxMotion(self);
}
