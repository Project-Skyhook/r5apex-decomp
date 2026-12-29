// CTraceFilterEntity::ShouldHitEntity: skips ignored entities, game-rules exclusions, and filtered owner-class matches.
#include "tier0/platform.h"

namespace TraceFilterEntity
{
struct EntityData
{
    byte pad00[0x08];
    struct BaseEntity* m_pOwner;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x70];
    void* m_pClass78;     // +0x78
    byte pad80[0xa98];
    void* m_pFilterB18;   // +0xb18
    u8 m_bInvertB20;      // +0xb20
    byte padB21[0x511f];
    EntityData* m_pData;  // +0x5c40
};

struct GameRules
{
    void** vtbl;
};

struct Filter
{
    byte pad00[0xd0];
    void* m_pPassEntity;  // +0xd0
    BaseEntity* m_pOwner; // +0xd8
    u8 m_bUseGameRules;   // +0xe0
};

extern "C" GameRules* g_pGameRules_14D4EA6B0;
extern "C" void* g_pTargetClass_165D2D240;
extern "C" bool ShouldIgnore_140C416B0(void* pass, BaseEntity* ent);
extern "C" bool BaseShouldHit_140C41580(Filter* self, BaseEntity* ent, u32 contentsMask);

using ShouldCollideFn = bool (*)(GameRules*, BaseEntity*, BaseEntity*);
using IsPlayerFn = bool (*)(BaseEntity*);
} // namespace TraceFilterEntity

// @decomp va=0x140c41890 symbol=CTraceFilterEntity_ShouldHit_140C41890 status=cleaned name=CTraceFilterEntity::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterEntity_ShouldHit_140C41890(TraceFilterEntity::Filter* self, TraceFilterEntity::BaseEntity* ent, u32 contentsMask)
{
    using namespace TraceFilterEntity;
    if (!ent)
        return false;

    if (ShouldIgnore_140C416B0(self->m_pPassEntity, ent))
        return false;

    if (self->m_bUseGameRules && reinterpret_cast<ShouldCollideFn>(g_pGameRules_14D4EA6B0->vtbl[0x18 / 8])(g_pGameRules_14D4EA6B0, self->m_pOwner, ent))
        return false;

    if (reinterpret_cast<IsPlayerFn>(self->m_pOwner->vtbl[0x230 / 8])(self->m_pOwner))
    {
        BaseEntity* owner = self->m_pOwner;
        if (reinterpret_cast<IsPlayerFn>(owner->vtbl[0x230 / 8])(owner) && ent->m_pClass78 == g_pTargetClass_165D2D240)
        {
            void* filterKey = ent->m_pFilterB18;
            if (filterKey)
            {
                void* ownerKey = owner->m_pData->m_pOwner->m_pClass78;
                bool match = ent->m_bInvertB20 ? (filterKey != ownerKey) : (filterKey == ownerKey);
                if (match)
                    return false;
            }
        }
    }

    return BaseShouldHit_140C41580(self, ent, contentsMask);
}
