// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

extern "C" void DevWarning_8ddb70(const char*, ...);

// @decomp va=0x140b658a0 symbol=GetDamageAmount_140B658A0 status=cleaned name=GetDamageAmount subsys=animation
extern "C" DECOMP_NOINLINE float GetDamageAmount_140B658A0(u8* self, int armorType)
{
    if (armorType >= 2)
    {
        DevWarning_8ddb70("GetDamageAmount: Invalid ArmorType %d\n", armorType);
        return 0.0f;
    }
    if (!*reinterpret_cast<void**>(self + 0x1228) || !self[0x2388])
        return *reinterpret_cast<float*>(self + 0x2548);

    u8* owner = ResolveOwner(*reinterpret_cast<u32*>(self + 0x3a0));
    using Check = bool (*)(u8*);
    float damage = -1.0f;
    if (owner && (*reinterpret_cast<Check**>(owner))[0x230 / 8](owner))
    {
        int amount = !armorType ? *reinterpret_cast<int*>(self + 0x15f8) : *reinterpret_cast<int*>(self + 0x15fc);
        damage = float(amount);
    }
    if (damage < 0.0f)
        damage = !armorType ? float(*reinterpret_cast<int*>(self + 0x15f0)) : float(*reinterpret_cast<int*>(self + 0x15f4));
    return damage;
}
