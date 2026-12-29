// @decomp-flags /fp:precise
// Server world entity, edict, filter, save-ops, ring buffer, and chain navigation helpers.

#include "tier0/platform.h"

namespace AgW2BWorldHelpers
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CBaseEntity;

struct EdictTable
{
    u8 pad00[0x3c040];
    void* m_ents[1];        // +0x3c040
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    EdictTable* m_pEdicts;  // +0x78
};

struct DropshipEnt
{
    u8 pad00[0x6a80];
    u32 m_nState;           // +0x6a80
};

struct TraceFilterList
{
    u8 pad00[0x10];
    void** m_pItems;        // +0x10
    u8 pad18[0x10];
    s32 m_nCount;           // +0x28
};

struct VariantEntry
{
    u8 pad00[0x14];
    s32 m_nVal;             // +0x14
};
static_assert(sizeof(VariantEntry) == 0x18, "VariantEntry stride");

struct VariantDesc
{
    u8 pad00[0x14];
    u16 m_nCount;           // +0x14
};

struct VariantSaveInfo
{
    VariantEntry* m_pData;  // +0x00
    u64 m_pad08;            // +0x08
    VariantDesc* m_pDesc;   // +0x10
};

struct RingBuf
{
    u8 pad00[0xc8];
    s32 m_entries[32];      // +0xc8
    s64 m_head;             // +0x148
};

struct RefList
{
    u8 pad00[0x1068];
    s32 m_nCount;           // +0x1068
    u32 pad106c;
    void** m_pItems;        // +0x1070
};

struct SavedItem
{
    CBaseEntity* m_pEnt;    // +0x00
    Vector m_pos;           // +0x08
    u8 pad14[0x19c];
};
static_assert(sizeof(SavedItem) == 0x1b0, "SavedItem stride");

struct CleanupObj
{
    u8 pad00[0x5970];
    s32 m_nVal;             // +0x5970
};

struct CleanupVec
{
    CleanupObj** m_pMemory; // +0x00
    u8 pad08[0x10];
    s32 m_Size;             // +0x18
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity; // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct SavedPosEnt
{
    u8 pad00[0x6650];
    Vector m_pos;           // +0x6650
    u8 pad665c[0x0c];
    u32 m_hEnt;             // +0x6668
    u8 pad666c[0x3f];
    u8 m_bPending;          // +0x66ab
};

struct ChainNode
{
    u8 pad00[0x5b4];
    u32 m_flags;            // +0x5b4
    u8 pad5b8[0x558];
    ChainNode* m_pPrev;     // +0xb10
    ChainNode* m_pNext;     // +0xb18
    ChainNode* m_pSpecial;  // +0xb20
};

struct ChainHolder
{
    u8 pad00[0x66d0];
    u8 m_bReverse;          // +0x66d0
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern u8 g_bSkipRing_14D4EBF1A;
    extern RingBuf g_Ring_1427BCB20;
    extern u8 g_DefaultRef_1427C0300[];
    extern SavedItem* g_pSavedItems_1423CADE8;
    extern s32 g_nSavedCount_1423CAE00;
    extern CleanupVec g_CleanupVec_1657894A8;
    extern CEntInfo48 g_EntList_14241F1A8[];

    void DropshipAction_140D2E0F0(DropshipEnt* self);
    void SetAbsOrigin_140D01340(CBaseEntity* self, const Vector* pos);
    void ClearItem_14045BF20(s32 val, s32 a2, s64 a3);
    Vector* GetEntVec_140B38600(CBaseEntity* ent);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140d70250 symbol=CNPC_Dropship_vfunc_492_140D70250 status=cleaned name=CNPC_Dropship::vfunc_492 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Dropship_vfunc_492_140D70250(DropshipEnt* self)
{
    u32 s = self->m_nState;
    if (s == 0 || s == 1 || s == 2 || s == 6 || s == 7 || s == 9 || s == 10)
        DropshipAction_140D2E0F0(self);
}

// @decomp va=0x140d5ae10 symbol=CServerGameEnts_vfunc_6_140D5AE10 status=cleaned name=CServerGameEnts::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerGameEnts_vfunc_6_140D5AE10(void* self, s16 edictIdx)
{
    return (edictIdx == -1) ? nullptr : gpGlobals_14D4EC368->m_pEdicts->m_ents[edictIdx];
}

// @decomp va=0x140d7f170 symbol=CTraceFilterAgainstEntityList_vfunc_1_140D7F170 status=cleaned name=CTraceFilterAgainstEntityList::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterAgainstEntityList_vfunc_1_140D7F170(TraceFilterList* self, void* ent)
{
    for (s32 i = self->m_nCount - 1; i >= 0; --i)
    {
        if (self->m_pItems[i] == ent)
            return true;
    }
    return false;
}

// @decomp va=0x140d0fd20 symbol=CVariantSaveDataOps_vfunc_2_140D0FD20 status=cleaned name=CVariantSaveDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CVariantSaveDataOps_vfunc_2_140D0FD20(void* self, const VariantSaveInfo* info)
{
    VariantEntry* data = info->m_pData;
    s32 count = info->m_pDesc->m_nCount;
    s32 i = 0;
    while (i < count)
    {
        if (data->m_nVal != 0)
            return false;
        ++i;
        ++data;
    }
    return true;
}

// @decomp va=0x140d58ea0 symbol=CServerGameDLL_vfunc_53_140D58EA0 status=cleaned name=CServerGameDLL::vfunc_53 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_vfunc_53_140D58EA0(void* self, s32 val)
{
    if (g_bSkipRing_14D4EBF1A)
        return;
    s32 prev = (static_cast<s32>(g_Ring_1427BCB20.m_head) - 1) & 31;
    if (g_Ring_1427BCB20.m_entries[prev] != val)
    {
        g_Ring_1427BCB20.m_entries[g_Ring_1427BCB20.m_head & 31] = val;
        ++(*reinterpret_cast<s32*>(&g_Ring_1427BCB20.m_head));
    }
}

// @decomp va=0x140c965f0 symbol=RefListGetOrDefault_140C965F0 status=cleaned name=sub_140c965f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* RefListGetOrDefault_140C965F0(RefList* self, s32 idx, bool fallback)
{
    if (idx >= 0 && idx < self->m_nCount)
        return self->m_pItems[idx];
    if (fallback)
    {
        if (self->m_nCount == 0)
            return g_DefaultRef_1427C0300;
        return self->m_pItems[0];
    }
    return nullptr;
}

// @decomp va=0x140d7f100 symbol=RestoreSavedOrigins_140D7F100 status=cleaned name=sub_140d7f100 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreSavedOrigins_140D7F100()
{
    for (s32 i = g_nSavedCount_1423CAE00 - 1; i >= 0; --i)
    {
        SetAbsOrigin_140D01340(g_pSavedItems_1423CADE8[i].m_pEnt, &g_pSavedItems_1423CADE8[i].m_pos);
    }
}

static __forceinline ChainNode* CheckChainNode(ChainNode* node)
{
    if (!node)
        return nullptr;
    return (node->m_flags & 1) ? nullptr : node;
}

// @decomp va=0x140cadcc0 symbol=StepChainA_140CADCC0 status=cleaned name=sub_140cadcc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE ChainNode* StepChainA_140CADCC0(ChainHolder* self, ChainNode* node)
{
    if (!node || (node->m_flags & 1))
        return nullptr;
    ChainNode* next;
    if (self->m_bReverse)
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8000) ? node->m_pSpecial : node->m_pPrev;
    else
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8004) ? node->m_pSpecial : node->m_pNext;
    return CheckChainNode(next);
}

// @decomp va=0x140cadd40 symbol=StepChainB_140CADD40 status=cleaned name=sub_140cadd40 subsys=server_and_world
extern "C" DECOMP_NOINLINE ChainNode* StepChainB_140CADD40(ChainHolder* self, ChainNode* node)
{
    if (!node || (node->m_flags & 1))
        return nullptr;
    ChainNode* next;
    if (self->m_bReverse)
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8004) ? node->m_pSpecial : node->m_pNext;
    else
        next = (node->m_pSpecial && (node->m_flags & 0x8004) == 0x8000) ? node->m_pSpecial : node->m_pPrev;
    return CheckChainNode(next);
}

// @decomp va=0x140cb22a0 symbol=ClearAllCleanupObjs_140CB22A0 status=cleaned name=sub_140cb22a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearAllCleanupObjs_140CB22A0()
{
    s32 count = g_CleanupVec_1657894A8.m_Size;
    CleanupObj** mem = (count > 0) ? g_CleanupVec_1657894A8.m_pMemory : nullptr;
    for (s32 i = 0; i < count; ++i)
    {
        CleanupObj* obj = mem[i];
        if (obj->m_nVal != 0)
        {
            ClearItem_14045BF20(obj->m_nVal, 0, -1);
            mem[i]->m_nVal = 0;
        }
    }
}

// @decomp va=0x140cb0510 symbol=UpdatePendingSavedPos_140CB0510 status=cleaned name=sub_140cb0510 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePendingSavedPos_140CB0510(SavedPosEnt* self)
{
    bool pending = self->m_bPending != 0;
    self->m_bPending = 0;
    if (!pending)
        return;
    u32 h = self->m_hEnt;
    if (ResolveHandle(h))
    {
        Vector* v = GetEntVec_140B38600(ResolveHandle(h));
        self->m_pos.x = v->x;
        self->m_pos.y = v->y;
        self->m_pos.z = v->z;
    }
}

} // namespace AgW2BWorldHelpers
