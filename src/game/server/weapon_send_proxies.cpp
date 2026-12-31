#include "tier0/pointer_bits.h"
#include "game/server/entity_slot_handle.h"

namespace
{
struct Entity
{
    void** vtbl;
    u8 pad08[0x50];
    s16 entIndex;
    u8 pad5a[0x11f0 - 0x5a];
    ServerHandles::SlotHandle owner;
    byte pad11f4[0x144];
    bool enabled;

    bool IsPlayer()
    {
        return reinterpret_cast<bool (*)(Entity*)>(vtbl[0x2e8 / 8])(this);
    }
};

struct ConVarInt
{
    byte pad[0x6c];
    int value;
};

extern "C" bool g_SkipCheck_14D4EBF4D;
extern "C" ConVarInt* cvar_142345CA8;
extern "C" ConVarInt* cvar_1427D4798;
}

// @decomp va=0x140fed5a0 symbol=Proxy_140FED5A0 status=cleaned name=SendProxy_SmartAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Proxy_140FED5A0(void*, Entity* wep, void* out, s32* pOutIdx)
{
    if (g_SkipCheck_14D4EBF4D)
        return out;
    if (cvar_142345CA8->value >= 2 && cvar_1427D4798->value)
    {
        Entity* owner = reinterpret_cast<Entity*>(wep->owner.Resolve<false>());
        if (owner && wep->enabled)
        {
            if (owner->IsPlayer())
            {
                *pOutIdx = owner->entIndex;
                return out;
            }
        }
        goto invalidOwner;
    }
    if (wep->enabled)
        return out;
invalidOwner:
    return nullptr;
}

// @decomp va=0x140fed710 symbol=Proxy_140FED710 status=cleaned name=SendProxy_LocalWeaponData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entity* Proxy_140FED710(void*, void*, Entity* weapon, s32* outIndex)
{
    if (!weapon)
        goto invalidOwner;
    if (!g_SkipCheck_14D4EBF4D)
    {
        weapon = PointerOps::ThroughCarry(weapon);
        Entity* owner = reinterpret_cast<Entity*>(weapon->owner.Resolve<false>());
        if (!owner || !owner->IsPlayer())
            goto invalidOwner;
        *outIndex = owner->entIndex;
    }
    return weapon;
invalidOwner:
    return nullptr;
}
