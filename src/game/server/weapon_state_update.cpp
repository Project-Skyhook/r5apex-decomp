// @decomp-flags /favor:AMD64
#include "tier0/pointer_bits.h"
#include "game/server/entity_slot_handle.h"

extern "C" u8* g_Global_14D4EC368;
extern "C" u32 FindWeaponSlot_140B545F0(u8* pInv, u8* self);
extern "C" void Update_140B69A90(u8* pVM, u8* self, u8* pSettings, u8* pOut);

static FORCEINLINE u8* ResolveViewModel(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u16 idx = static_cast<u16>(h);
    const u32 serial = h >> 16;
    auto* slot = ServerHandles::g_EntInfoList_14241F1A8 + idx;
    return slot->serial == serial ? slot->entity : nullptr;
}

static FORCEINLINE void SetNetDirty(u8* pEnt)
{
    s16 entIdx = *(s16*)(pEnt + 0x58);
    if (entIdx != -1)
    {
        short* pFlags = (short*)(*(u8**)(g_Global_14D4EC368 + 0x78) + (s64)entIdx * 2 + 0x40);
        _InterlockedOr16(pFlags, 0x200);
    }
}

// Updates a server weapon's state and synchronizes its active state network flag.
// @decomp va=0x141007750 size=349 symbol=SetWeaponState_141007750 status=cleaned name=CWeaponX_SetWeaponState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponState_141007750(u8* self, u32 newState)
{
    self = PointerOps::ThroughSimd(self);

    u32 curState = *(u32*)(self + 0x1234);
    _ReadBarrier();
    if (curState == newState)
        return;

    if (curState == 21 && (s8)self[((self[0x12AB] - 1u) & 7u) + 0x12A3] < 0)
    {
        u8* pOwner = reinterpret_cast<ServerHandles::SlotHandle*>(self + 0x11F0)->Resolve<false>();
        u32 vmIdx = FindWeaponSlot_140B545F0(pOwner + 0x1688, self);
        u8* pVM = nullptr;
        if (vmIdx < 3)
            pVM = ResolveViewModel(*(u32*)(pOwner + (s64)(s32)vmIdx * 4 + 0x6390));
        Update_140B69A90(pVM, self, *(u8**)(self + 0x15A8), self + 0x17E0);
    }

    if (*(u32*)(self + 0x1234) != newState)
    {
        SetNetDirty(self);
        *(u32*)(self + 0x1234) = newState;
    }

    u8 isActive = (*(u32*)(self + 0x1234) == 10);
    if (self[0x123A] != isActive)
    {
        SetNetDirty(self);
        self[0x123A] = isActive;
    }
}
