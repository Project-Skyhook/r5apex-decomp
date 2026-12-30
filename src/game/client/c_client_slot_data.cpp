#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SlotOwner
{
    struct Methods
    {
        void* reserved[0x520 / 8];
        bool (*IsValid)(SlotOwner*);
    }* methods;
    byte reserved[0xa08 - 8];
    u32 low[13];
    u32 high[13];
    u32 second[13];
    u32 third[13];
    u32 fourth[13];
};
}

// @decomp va=0x14087a1b0 symbol=PackSlotData_14087A1B0 status=cleaned name=PackSlotData subsys=client_entities
extern "C" DECOMP_NOINLINE u32 PackSlotData_14087A1B0(SlotOwner* owner, int slot)
{
    if (!owner->methods->IsValid(owner) || static_cast<u32>(slot) > 12)
        return 0;
    const u32 second = static_cast<u8>(owner->second[slot]);
    u32 fourth;
    _addcarry_u32(0, owner->fourth[slot], 0, &fourth);
    const u32 third = static_cast<u8>(owner->third[slot]);
    u32 packed = (fourth << 8) | third;
    packed = (packed << 8) | second;
    packed = (packed << 4) | (owner->high[slot] & 15);
    return (packed << 4) | (owner->low[slot] & 15);
}
