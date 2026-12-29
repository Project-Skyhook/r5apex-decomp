// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Weapon
{
    byte pad[0x220c];
    bool persistent;
    byte pad2[0x2217 - 0x220d];
    bool sweep, sweepAlternate;
    byte pad3[0x22d0 - 0x2219];
    float nearScale, farScale;
    float nearAngle, farAngle;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Inventory
{
    byte pad[0x44];
    unsigned activeWeapon;
};
struct Enemy
{
    struct Methods
    {
        void* slots[142];
        int (*GetTargetType)(Enemy*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* pad[331];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x5d50 - 8];
    float lateral, vertical, sweep;
    byte pad2[4];
    bool reset;
    byte pad3[0x5e10 - 0x5d61];
    float burstScale;
};
struct Offset { float x, y; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" float GetBurstScale_140EA2AC0(NPC*, Enemy*);
extern "C" void ShotOffset_140CB6720(Offset*, float);

__forceinline float BurstScale(NPC* npc, Enemy* enemy)
{
    float t = GetBurstScale_140EA2AC0(npc, enemy) + npc->burstScale;
    t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(0.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
}
}

// @decomp va=0x140e995d0 symbol=UpdateShotOffset_140E995D0 status=cleaned name=UpdateShotOffset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateShotOffset_140E995D0(NPC* npc, Enemy* enemy)
{
    Inventory* inventory = npc->methods->GetInventory(npc);
    unsigned handle;
    _addcarry_u32(0, inventory->activeWeapon, 0, &handle);
    if (handle == ~0u)
        return;
    int index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(handle)));
    unsigned serial = handle >> 16;
    if (reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_Entities_14241F1A8))))[index].serial != serial)
        return;
    Weapon* weapon = *reinterpret_cast<Weapon**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_Entities_14241F1A8))))[index].entity))));
    if (!weapon)
        return;

    Offset offset;
    float angle = BurstScale(npc, enemy);
    ShotOffset_140CB6720(&offset, weapon->nearAngle + (weapon->farAngle - weapon->nearAngle) * angle);
    float t = BurstScale(npc, enemy);
    float scale = weapon->nearScale + (weapon->farScale - weapon->nearScale) * t;
    float x = offset.x * scale;
    scale *= offset.y;

    if (enemy && (enemy->methods->GetTargetType(enemy) == 1 ? weapon->sweepAlternate : weapon->sweep))
        npc->sweep = static_cast<float>(fabs(static_cast<double>(scale + scale)));
    else
    {
        if (scale > 0.0f)
            scale *= 0.5f;
        else if (scale < 0.0f)
        {
            scale = 0.0f;
            npc->sweep = 0.0f;
        }
        npc->vertical = scale;
    }
    npc->lateral = x;
    if (!weapon->persistent)
        npc->reset = true;
}
