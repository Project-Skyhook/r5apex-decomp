#pragma float_control(precise, on, push)
#include "game/server/weapon_clip_network.h"

namespace
{
extern "C" void Ent_OnHighlightChanged_140b5dfd0(u8* owner, s32 flags);
struct EntSlot
{
    u8 prefix[8];
    s32 subIndex;
    u8 reserved[0x1c];
    u8* owner;
};
static_assert(sizeof(EntSlot) == 0x30, "EntSlot size");
}

// @decomp va=0x140b43ce0 symbol=Ent_SetSlotFloat14E0_140B43CE0 status=cleaned name=Ent_SetSlotFloat subsys=particles
extern "C" DECOMP_NOINLINE void Ent_SetSlotFloat14E0_140B43CE0(u8* self, s32 idx, float value)
{
    s32 slotIndex = idx;
    if (slotIndex == -1)
        slotIndex = 0;
    auto* slot = reinterpret_cast<EntSlot*>(self + 0x11f8) + static_cast<s64>(slotIndex);
    s64 sub = slot->subIndex;
    u8* owner = static_cast<const volatile EntSlot*>(slot)->owner;
    if (*reinterpret_cast<float*>(owner + sub * 4 + 0x14e0) == value)
        return;
    NetworkScript::MarkNetworkChange(self + 0x58);
    sub = slot->subIndex;
    owner = static_cast<const volatile EntSlot*>(slot)->owner;
    if (*reinterpret_cast<float*>(owner + sub * 4 + 0x14e0) == value)
        return;
    NetworkScript::MarkNetworkChange(owner + 0x58);
    *reinterpret_cast<float*>(owner + sub * 4 + 0x14e0) = value;
    owner = static_cast<const volatile EntSlot*>(slot)->owner;
    const u8 flag = owner[0xcfd];
    _ReadWriteBarrier();
    if (!flag)
        Ent_OnHighlightChanged_140b5dfd0(owner, 8);
}

#pragma float_control(pop)
