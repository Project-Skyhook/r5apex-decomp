// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ClientOps
{
struct TraceFilter
{
    const void* methods;
    u8 reserved[0xd0];
    void** cached;
};
extern "C" const u8 TraceFilterMethods_141446210[];
extern "C" void DestroyVectorOwner_140716530(u8*);
extern "C" void OperatorDelete_14117FCF0(void*, size_t);

extern "C" u8 StringPool_1647CCF48[];
extern "C" u16 RBTree_Leftmost(void*);
extern "C" u16 RBTree_Next_1404811D0(void*, u16);

struct ParticleQuery
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
};
extern "C" u8 Query_1417406D0[];

struct EntityNode
{
    EntityNode* m_pNextFree;
    u64 reserved;
    EntityNode* m_pNext;
    EntityNode* m_pPrev;
};
extern "C" s32 IterCount_14D4D96C4;
extern "C" EntityNode* Iterators_1685ADFE0[];
extern "C" s32 ActiveNodes_14D4D96E0;
extern "C" s32 AllocCount_14232857C;
extern "C" EntityNode* FreeList_142328590;
extern "C" void* FindLink_14084CA80(void*, void*, void*);
extern "C" void UpdateLink_14084C5E0(void*, void*);

struct ConVar
{
    u8 reserved[0x6c];
    s32 m_nInt6C;
};
extern "C" ConVar* PropFlag_141F11248;
}

using namespace ClientOps;

// @decomp va=0x1408055a0 symbol=Client_DeleteMovementFilter_1408055A0 status=cleaned name=C_TraceFilterGameMovement::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_DeleteMovementFilter_1408055A0(TraceFilter* pThis, u32 nFlags)
{
    pThis->methods = TraceFilterMethods_141446210;
    if (pThis->cached)
    {
        *pThis->cached = nullptr;
    }
    DestroyVectorOwner_140716530(reinterpret_cast<u8*>(pThis));
    if (nFlags & 1)
    {
        OperatorDelete_14117FCF0(pThis, 0xe0);
    }
    return pThis;
}

// @decomp va=0x140839590 symbol=Client_WalkStringPool_140839590 status=cleaned name=sub_140839590 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_WalkStringPool_140839590()
{
    for (u16 idx = RBTree_Leftmost(StringPool_1647CCF48); idx != 0xFFFFU; idx = RBTree_Next_1404811D0(StringPool_1647CCF48, idx))
    {
    }
}

// @decomp va=0x14083fed0 symbol=Client_ParticleQuery44_14083FED0 status=cleaned name=C_ParticleSystemQuery::vfunc_44 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ParticleQuery44_14083FED0(void* /*self*/)
{
    reinterpret_cast<ParticleQuery*>(Query_1417406D0)->Slot11();
}

// @decomp va=0x14083ff40 symbol=Client_ParticleQuery46_14083FF40 status=cleaned name=C_ParticleSystemQuery::vfunc_46 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ParticleQuery46_14083FF40(void* /*pThis*/)
{
    reinterpret_cast<ParticleQuery*>(Query_1417406D0)->Slot13();
}

// @decomp va=0x14084c570 symbol=Client_RecycleEntityNode_14084C570 status=cleaned name=sub_14084c570 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_RecycleEntityNode_14084C570(EntityNode* pNode)
{
    if (!pNode)
        return;
    for (s32 i = 0; i < IterCount_14D4D96C4; ++i)
    {
        if (pNode == Iterators_1685ADFE0[i])
            Iterators_1685ADFE0[i] = pNode->m_pNext;
    }
    --ActiveNodes_14D4D96E0;
    pNode->m_pNext = nullptr;
    pNode->m_pPrev = nullptr;
    --AllocCount_14232857C;
    pNode->m_pNextFree = FreeList_142328590;
    FreeList_142328590 = pNode;
}

// @decomp va=0x14084cd70 symbol=Client_SyncEntityLinks_14084CD70 status=cleaned name=sub_14084cd70 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SyncEntityLinks_14084CD70(void* pEntA, void* pEntB, void* pCtx)
{
    void* pA = FindLink_14084CA80(pEntA, pEntB, pCtx);
    void* pB = FindLink_14084CA80(pEntB, pEntA, pCtx);
    if ((pA == nullptr) != (pB == nullptr))
    {
        UpdateLink_14084C5E0(pEntB, pEntA);
        UpdateLink_14084C5E0(pEntA, pEntB);
    }
}

// @decomp va=0x140853d90 symbol=Client_IsPropFlagEnabled_140853D90 status=cleaned name=C_PropSurvival::vfunc_42 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_IsPropFlagEnabled_140853D90()
{
    return PropFlag_141F11248->m_nInt6C != 0;
}
