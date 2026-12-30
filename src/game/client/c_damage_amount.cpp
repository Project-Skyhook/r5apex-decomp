// @decomp-flags /fp:precise
#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x1407df610 symbol=GetDamageAmount_1407DF610 status=cleaned name=GetDamageAmount subsys=animation
extern "C" DECOMP_NOINLINE float GetDamageAmount_1407DF610(u8* self, int armorType)
{
    if (armorType >= 2)
    {
        Warning_1408DDB70("GetDamageAmount: Invalid ArmorType %d\n", armorType);
        return 0.0f;
    }
    if (!*reinterpret_cast<void**>(self + 0x1330) || !self[0x2490])
        return *reinterpret_cast<float*>(self + 0x28a8);

    u8* owner = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x43c));
    using Check = bool (*)(u8*);
    float damage = -1.0f;
    if (owner && (*reinterpret_cast<Check**>(owner))[0x598 / 8](owner))
    {
        int amount = !armorType ? *reinterpret_cast<int*>(self + 0x1700) : *reinterpret_cast<int*>(self + 0x1704);
        damage = float(amount);
    }
    if (damage < 0.0f)
        damage = !armorType ? float(*reinterpret_cast<int*>(self + 0x16f8)) : float(*reinterpret_cast<int*>(self + 0x16fc));
    return damage;
}
