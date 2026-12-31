// @decomp-flags /d2SSAOptimizerCFG-
// @decomp-ltcg
#include "tier0/pointer_bits.h"
#include "game/client/entity_handle_lookup.h"
#include <cstring>

namespace ClientParticleBatch
{
struct Definition { byte data[0x3d8]; u8 flags; };
struct Effect
{
    byte data[0x48];
    u32 flags;
    byte pad[0x98-0x4c];
    Definition* definition;
    byte reserved[12];
    bool active;
    byte gap[0x7a0-0xad];
    u8 state;
    byte pad2[15];
    u32 owner;
};
struct Entity { byte data[0x820]; byte effects[1]; };
struct Batch { Effect* effects[8192]; volatile long count; };

extern "C" void Detach_140904C60(void*, Effect*);
extern "C" void Reset_140B19080(Effect*, bool);
extern "C" void Queue_140730010(Effect**, u32, bool, int);
extern "C" Batch g_Main_14D423B30;
extern "C" Batch* g_Secondary_1417205A0;
extern "C" int g_MainGroup_14D475218, g_SecondaryGroup_14D423B28;
extern "C" bool g_MainFlag_14D47521C, g_SecondaryFlag_14D415270;

static FORCEINLINE Entity* Owner(u32 handle)
{
    unsigned copiedHandle = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    return slot.serial == copiedHandle >> 16 ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

// @decomp va=0x1407b3670 symbol=ProcessEffects_1407B3670 status=cleaned name=ProcessEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void ProcessEffects_1407B3670(Effect** effects, u64 start, u64 count)
{
    for (u32 base = 0; base < count; base += 128)
    {
        Effect* main[128];
        Effect* secondary[128];
        u32 nMain = 0, nSecondary = 0;
        u32 remaining = u32(count) - base;
        u32 batch = remaining < 128 ? remaining : 128;
        for (u32 i = 0; i < batch; ++i)
        {
            Effect* effect = effects[start + base + i];
            Effect* volatile current = effect;
            Entity* owner = Owner(effect->owner);
            if (owner)
                Detach_140904C60(owner->effects, effect);
            if (effect->active)
            {
                effect->active = false;
                Reset_140B19080(effect, false);
            }
            effect->state &= ~0x40;
            if (!(effect->flags & 0xfffff7a5) && !(effect->definition->flags & 8))
                secondary[nSecondary++] = effect;
            else
                main[nMain++] = effect;
        }
        if (nMain)
        {
            u32 offset = _InterlockedExchangeAdd(&g_Main_14D423B30.count, nMain);
            Effect** dest = g_Main_14D423B30.effects + offset;
            std::memcpy(dest, main, sizeof(Effect*) * nMain);
            Queue_140730010(dest, nMain, g_MainFlag_14D47521C, g_MainGroup_14D475218);
        }
        if (nSecondary)
        {
            u32 offset = _InterlockedExchangeAdd(&g_Secondary_1417205A0->count, nSecondary);
            Effect** dest = g_Secondary_1417205A0->effects + offset;
            std::memcpy(PointerOps::ThroughSimd(dest), secondary, sizeof(Effect*) * nSecondary);
            Queue_140730010(dest, nSecondary, g_SecondaryFlag_14D415270, g_SecondaryGroup_14D423B28);
        }
    }
}
}
