// @decomp-flags /d2SSAOptimizerCFG-
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

struct EntHandleEntry_a1 { void* ent; u32 serial; u8 pad0c[0x14]; };
extern "C" EntHandleEntry_a1 g_entList_141F33F58[];

struct CBaseHandle_a1
{
    u32 m_Index;
};

struct TraceEnt_7c5050
{
    struct Vtbl
    {
        void* pad0[6];
        TraceEnt_7c5050* (*GetBase)(TraceEnt_7c5050*);
        void* pad1[144];
        bool (*IsNPC)(TraceEnt_7c5050*);
        void* pad2[27];
        bool (*IsPlayer)(TraceEnt_7c5050*);
    }* vtbl;
    u8 pad08[0x110];
    CBaseHandle_a1 hParent;
};
struct TraceFilter_7c5050 { void* vtbl; void* pad08; void* pIgnore; void* pExtra; s32 collisionGrp; };
extern "C" bool TraceFilter_Standard_1408ADFF0(TraceEnt_7c5050* ent, void* ignore, void* extra, s32 mask, s32 grp);

// @decomp va=0x1407c5050 symbol=C_TraceFilterSkipNPCsAndPlayers_vfunc_1 status=cleaned name=C_TraceFilterSkipNPCsAndPlayers::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE bool C_TraceFilterSkipNPCsAndPlayers_vfunc_1(TraceFilter_7c5050* self, TraceEnt_7c5050* ent, s32 contentsMask)
{
    if (TraceFilter_Standard_1408ADFF0(ent, self->pIgnore, self->pExtra, contentsMask, self->collisionGrp))
    {
        TraceEnt_7c5050* cur = ent->vtbl->GetBase(ent);
        if (!cur) return true;
        while (cur)
        {
            if (cur->vtbl->IsPlayer(cur) || cur->vtbl->IsNPC(cur))
                return false;
            const u32 parent = cur->hParent.m_Index;
            if (parent == ~0u)
                return true;
            const auto& slot = g_entList_141F33F58[u16(parent)];
            cur = slot.serial == (parent >> 16) ? static_cast<TraceEnt_7c5050*>(slot.ent) : nullptr;
            _ReadWriteBarrier();
        }
        return true;
    }
    return false;
}
