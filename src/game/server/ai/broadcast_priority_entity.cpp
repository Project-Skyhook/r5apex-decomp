// @decomp-flags /d2SSAOptimizer- /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/pointer_bits.h"

namespace
{
struct CEntBase
{
    struct Methods
    {
        void* reserved[0x1e8 / 8];
        s32 (*GetLifeState)(CEntBase*);
    }* methods;
    byte padding[0x58c];
    s32 team;
};

extern "C" CEntBase** g_pEntList_1657894A8;
extern "C" s32 g_nEntListCount_1657894C0;
extern "C" CEntBase* ValidateAI_140CB2310(CEntBase*);
extern "C" bool TeamsAreFriendly_140BB6920(s32 teamA, s32 teamB);
extern "C" void NotifyAllHandles_140CB59A0(CEntBase* self, CEntBase* target);
}

// @decomp va=0x140cb5a50 symbol=BroadcastPriorityEntity_140CB5A50 status=cleaned name=BroadcastPriorityEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void BroadcastPriorityEntity_140CB5A50(CEntBase* target)
{
    CEntBase* priority = ValidateAI_140CB2310(target);
    if (!priority)
        return;

    s32 count = g_nEntListCount_1657894C0;
    for (s32 i = 0; i < count; i++)
    {
        CEntBase** list = count > 0 ? g_pEntList_1657894A8 : nullptr;
        CEntBase* entity = PointerOps::ThroughCarry(list)[i];
        if (priority != entity && entity != nullptr)
        {
            if (entity->methods->GetLifeState(entity) != 3 &&
                entity->team >= 2 && !TeamsAreFriendly_140BB6920(priority->team, entity->team))
            {
                NotifyAllHandles_140CB59A0(entity, priority);
            }
            count = g_nEntListCount_1657894C0;
        }
    }
}
