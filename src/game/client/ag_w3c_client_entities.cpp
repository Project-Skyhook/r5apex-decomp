// Client entity property unlinking and matching-entity query helpers.
#include "tier0/platform.h"

namespace AgW3cEntities
{
struct Node722
{
    Node722* m_pNext;
    u8 m_pad08[0x02];
    u16 m_wIdx;
    u16 m_wRow;
    u16 m_wKey;
};

struct Sub722A
{
    u16 m_wBase;
    u8 m_pad02[8];
    u16 m_wStride;
    u8 m_pad0C[6];
};
static_assert(sizeof(Sub722A) == 0x12, "Sub722A");

struct Sub722B
{
    u16 m_pad00;
    u16 m_wOff;
    u32 m_pad04;
};

struct Meta722
{
    u8 m_pad00[0x30];
    Sub722A* m_pEntriesA;
    Sub722B* m_pEntriesB;
};

struct Target722
{
    Meta722* m_pMeta;
};

struct Desc722
{
    Target722* m_pTarget;
    u32 m_nOffset;
    u16 m_wIdx;
    u16 m_wRow;
};

struct ListHead722
{
    u8 m_pad00[0x10];
    Node722* m_pHead;
};

struct GlobalVars
{
    u8 m_pad00[0x34];
    s32 m_nMaxClients;
};

struct EntObjVtbl
{
    u8 m_pad00[0x30];
    void* (*GetEnt)(void* self);
};
struct EntObj { EntObjVtbl* vtbl; };

struct TargetEnt
{
    u8 m_pad00[0x58];
    u8 m_nFlags58;
    u8 m_pad59[0x9E8 - 0x59];
    u64 m_uMask9E8;
};

struct EntBaseVtbl
{
    u8 m_pad00[0x550];
    TargetEnt* (*GetTarget)(void* self);
};
struct EntBase { EntBaseVtbl* vtbl; };

struct FilterVtbl
{
    bool (*Accept)(void* self, TargetEnt* ent);
};
struct Filter { FilterVtbl* vtbl; };
} // namespace AgW3cEntities

using namespace AgW3cEntities;

extern "C"
{
extern void* g_14171c180;
extern void (*g_14171c188)(void* pool, void* node);

extern GlobalVars* g_pGlobals_14171F448;
extern EntObj* g_EntListPos_141F33F78[];
extern EntObj* g_EntListNeg_141FB3EF8[];
}

// @decomp va=0x1407221c0 symbol=PropDesc_SetFloatAndUnlink_1407221C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void PropDesc_SetFloatAndUnlink_1407221C0(void* a, ListHead722* list, Desc722* desc, u32 key, float val)
{
    (void)a;
    Target722* tgt = desc->m_pTarget;
    Meta722* meta = tgt->m_pMeta;
    u16 idx = desc->m_wIdx;
    u16 row = desc->m_wRow;
    u32 off = meta->m_pEntriesB[meta->m_pEntriesA[idx].m_wBase + key].m_wOff;
    s32 strideOff = meta->m_pEntriesA[idx].m_wStride * row;
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(tgt) + strideOff + off + desc->m_nOffset + 0x60) = val;

    Node722** prev = &list->m_pHead;
    for (Node722* cur = list->m_pHead; cur; cur = cur->m_pNext)
    {
        if (key == cur->m_wKey && cur->m_wIdx == desc->m_wIdx && cur->m_wRow == desc->m_wRow)
        {
            Node722* del = *prev;
            *prev = del->m_pNext;
            g_14171c188(&g_14171c180, del);
            break;
        }
        prev = &cur->m_pNext;
    }
}

// @decomp va=0x1408af6a0 symbol=CollectMatchingEntities_1408AF6A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CollectMatchingEntities_1408AF6A0(
    TargetEnt** __restrict ppOut, s32* __restrict pOutCount, s32 maxCount, Filter* filter, u64 mask)
{
    for (s32 i = 1; i <= g_pGlobals_14171F448->m_nMaxClients; ++i)
    {
        if (i < 1 || i > g_pGlobals_14171F448->m_nMaxClients)
            continue;
        EntObj* slot;
        if (i <= -2)
            slot = *reinterpret_cast<EntObj**>(reinterpret_cast<u8*>(g_EntListNeg_141FB3EF8) - (static_cast<s64>(i) - 1) * 0x20);
        else if (i >= 0)
            slot = *reinterpret_cast<EntObj**>(reinterpret_cast<u8*>(g_EntListPos_141F33F78) + (static_cast<s64>(i) - 1) * 0x20);
        else
            continue;
        if (!slot)
            continue;
        EntBase* ent = static_cast<EntBase*>(slot->vtbl->GetEnt(slot));
        if (!ent)
            continue;
        TargetEnt* target = ent->vtbl->GetTarget(ent);
        if (!target || (target->m_nFlags58 & 1) || !(target->m_uMask9E8 & mask))
            continue;
        if (filter && !filter->vtbl->Accept(filter, target))
            continue;
        s32 idx = *pOutCount;
        if (idx >= maxCount)
            break;
        ppOut[idx] = target;
        *pOutCount = idx + 1;
    }
}
