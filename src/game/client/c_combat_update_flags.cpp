#include "tier0/pointer_bits.h"

extern "C" void BaseUpdate_1405F81D0(byte*, int);
extern "C" void ProcessDependents_1407C6660(byte*);
extern "C" void InitModelAttachments_1407BEB30(byte*);

// @decomp va=0x1405dd890 symbol=CombatCharacter_UpdateFlags_1405DD890 status=cleaned name=CombatCharacter_UpdateFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void CombatCharacter_UpdateFlags_1405DD890(byte* self, int type)
{
    BaseUpdate_1405F81D0(self, type);
    const bool primaryFlag = (*reinterpret_cast<const u32*>(self + 0x19f4) >> 3) & 1;
    if (primaryFlag || (_mm_cvtsi128_si32(_mm_cvtsi32_si128(*reinterpret_cast<const u32*>(self + 0x3d4) >> 3)) & 1))
    {
        byte* entity = PointerOps::ThroughCarry(self - 0x18);
        ProcessDependents_1407C6660(entity);
        return InitModelAttachments_1407BEB30(entity);
    }
    return InitModelAttachments_1407BEB30(self - 0x18);
}
