#include "tier0/pointer_bits.h"

#include "game/client/entity_root_parent.h"
#include "game/shared/entity_handle.h"

#include <string.h>

struct LocalPlayerHandle { u16 index, serial; };
static_assert(sizeof(LocalPlayerHandle) == sizeof(u32), "Packed entity handle");
extern "C" LocalPlayerHandle g_LocalHandle_14172E9CC;
extern "C" int ObserverMode_14066D190(u8*);
extern "C" u8* ObserverTarget_14066CF20(u8*);

namespace
{
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (!EntityHandles::IsAssigned(handle))
        return nullptr;
    u32 index = handle == ~0u ? 65535u : (handle & 65535u);
    const EntSlot& entry = g_entList_141f33f58[index];
    if (entry.serial == (handle >> 16))
        return entry.ent;
    return nullptr;
}
}

// @decomp va=0x140a3b240 size=230 symbol=Weapon_IsObserverTargetOwner_140A3B240 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsObserverTargetOwner_140A3B240(u8* weapon)
{
    u32 h;
    memcpy(&h, &g_LocalHandle_14172E9CC, sizeof(h));

    {
        if (h == ~0u)
            goto reject;
        if (g_entList_141f33f58[u16(h)].serial != static_cast<volatile LocalPlayerHandle&>(g_LocalHandle_14172E9CC).serial)
            goto reject;
        u8* local = PointerOps::ThroughSimd(g_entList_141f33f58[u16(h)].ent);
        if (!local || !ObserverMode_14066D190(local))
            goto reject;

        const u32& handle = *reinterpret_cast<u32*>(weapon + 0x1300);
        if (handle == ~0u)
            goto reject;
        if (g_entList_141f33f58[u16(handle)].serial != (handle >> 16))
            goto reject;
        if (!g_entList_141f33f58[u16(handle)].ent)
            goto reject;
        if (ObserverMode_14066D190(local) != 5)
            goto reject;

        u8* owner = ResolveOwner(handle);
        if (ObserverTarget_14066CF20(local) == owner)
            return true;
    }
reject:
    return false;
}
