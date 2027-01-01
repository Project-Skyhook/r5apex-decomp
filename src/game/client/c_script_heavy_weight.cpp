#include "tier0/index_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "game/client/entity_handle_lookup.h"
namespace
{
struct ScriptEntity
{
    byte pad[0x90];
    bool heavyWeight;
};

struct ScriptEntitySlot
{
    ScriptEntity* entity;
    u32 serial;
    byte reserved[20];
};

extern "C" ScriptEntitySlot g_Entities_141F33F58[];

FORCEINLINE ScriptEntity* ResolveEncodedHandle(u32 encoded)
{
    if (encoded == 0xffffff)
        return nullptr;
    const u32 raw = (encoded & 0x3fff) | ((encoded * 4) & 0xffff0000u);
    u32 handle = _mm_cvtsi128_si32(_mm_cvtsi32_si128(raw));
    auto& slot = PointerOps::ThroughCarry(g_Entities_141F33F58)[u16(IndexOps::ThroughSimd(handle))];
    return slot.serial == IndexOps::ThroughSimd(handle) >> 16 ? slot.entity : nullptr;
}
}

// @decomp va=0x1408b29f0 symbol=ScriptGetHeavyWeightEntityFromEncodedEHandle status=cleaned name=ScriptGetHeavyWeightEntityFromEncodedEHandle subsys=client_entities
extern "C" ScriptEntity* ScriptGetHeavyWeightEntityFromEncodedEHandle(u32 encoded)
{
    ScriptEntity* entity = ResolveEncodedHandle(encoded);
    if (!entity || !entity->heavyWeight) return nullptr;
    return entity;
}

// @decomp va=0x1408b2a40 symbol=ScriptIsHeavyWeightEntity status=cleaned name=ScriptIsHeavyWeightEntity subsys=client_entities
extern "C" bool ScriptIsHeavyWeightEntity(u32 encoded)
{
    ScriptEntity* entity = ResolveEncodedHandle(encoded);
    if (!entity) return false;
    return entity->heavyWeight;
}
