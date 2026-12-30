// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

extern "C" u8 g_AttachTable_1427C2898[];
extern "C" void EntCalcAbsOrigin_140D00790(u8*);
extern "C" s32 UpdateAttach_140EF95C0(s32, s32, Vector*, Vector*);

// @decomp va=0x140cde7f0 size=265 symbol=Ent_UpdateAttachPos_140CDE7F0 status=cleaned name=sub_140cde7f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Ent_UpdateAttachPos_140CDE7F0(u8* self, s32 attachIdx)
{
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        EntCalcAbsOrigin_140D00790(self);
    s64 slotIdx = *reinterpret_cast<s32*>(g_AttachTable_1427C2898 + (static_cast<s64>(attachIdx) << 6));
    Vector* cached = reinterpret_cast<Vector*>(self + 0x17c0 + slotIdx * 12);
    Vector* absPos = reinterpret_cast<Vector*>(self + 0x450);
    float dx = cached->x - absPos->x;
    float dy = cached->y - absPos->y;
    float dz = cached->z - absPos->z;
    if (static_cast<double>(dx * dx + dy * dy + dz * dz) > 0.001)
    {
        Vector a, b;
        (*reinterpret_cast<void (**)(u8*, Vector*)>(*reinterpret_cast<u8**>(self) + 0x550))(self, &a);
        s32 res = UpdateAttach_140EF95C0(attachIdx, *reinterpret_cast<s32*>(self + 0x17ac + slotIdx * 4), &a, &b);
        *reinterpret_cast<s32*>(self + 0x17ac + slotIdx * 4) = res;
        cached->x = absPos->x;
        cached->y = absPos->y;
        cached->z = absPos->z;
    }
    return *reinterpret_cast<s32*>(self + 0x17ac + slotIdx * 4);
}
