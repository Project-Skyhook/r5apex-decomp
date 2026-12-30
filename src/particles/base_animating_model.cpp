// Studio model and CBaseAnimating bodygroup/sequence helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include <intrin.h>

// --- particles_mdl1 ---
namespace detail_particles_mdl1
{
// Studio-model / CBaseAnimating helper functions.


extern "C" void LockStudioM1(void* pEnt);
extern "C" u8 IsValidBodygroupM1(void* pStudio, s32 nGroup, s32 nVal);
extern "C" void SetBodygroupM1(void* pEnt, s32 nGroup, s32 nVal);
extern "C" s32 GetNextSeqEventM1(void* pStudio, s32 nSeq, void* pEvent, f32 flStart, f32 flEnd, s32 nIdx);
extern "C" void* GetActivityMapM1(void* pStudio);
extern "C" u32 LookupActivityHashM1(void* pMap, const void* pKey);
extern "C" s32 FindBodygroupValueM1(void* pStudio, s32 nGroup, const char* pszName);
extern "C" f32 GetSeqRateM1(void* pEnt, s32 nSeq);
extern "C" u32 GetSeqFlagsM1(void* pStudio, s32 nSeq);
extern "C" s32 LookupSeqByNameM1(void* pEnt, const char* pszName);
extern "C" void SetSeqM1(void* pEnt, s32 nSeq, f32 flUnused, bool bReset);
extern "C" s32 Q_strnicmpM1(const char* a, const char* b, size_t n);
extern "C" s32 SelectWeightedSeqM1(void* pStudio, s32 nAct, s32* pModifiers, s32 nModCount);
extern "C" void ResetSeqM1(void* pEnt, s32 nSeq);
extern "C" void StopAllGesturesM1(void* pSub);
extern "C" void UpdateGestureM1(void* pSub, f32 flTime, u32 nSeed);
extern "C" void SetSequenceM1(void* pEnt, s32 nSeq);
extern "C" void NotifyCycleResetM1(void* pEnt, s32 nFlag);
extern "C" void OnAnimChangeM1(void* pEnt);
extern "C" void UpdateAnimStateM1(void* pEnt);
extern "C" f32 GetSeqDurationM1(void* pEnt, void* pStudio, s32 nSeq);
extern "C" void ResetOverlayM1(void* pEnt);
extern "C" void SetSeqInternalM1(void* pEnt, s32 nSeq, f32 flUnused);
extern "C" void UpdateOverlayM1(void* pEnt);

struct MdlCacheVtblM1
{
    u8 _pad00[0x08];
    void* (*GetModel)(void* pSelf, s32 nIdx);
};

struct GlobalVarsM1
{
    u8 _pad00[0x10];
    f32 curtime;            // +0x10
    u8 _pad14[0x20];
    s32 maxClients;         // +0x34
    u8 _pad38[0x40];
    u8* m_pSlots;           // +0x78
};

extern MdlCacheVtblM1** g_ppMdlCacheM1;
extern GlobalVarsM1* g_pGlobalsM1;
extern GlobalVarsM1* g_pServerM1;
extern const char g_EmptyStrM1[];

struct StudioHdrM1
{
    u8 _pad00[0x0c];
    s32 m_nNameOfs;         // +0x0c
    u8 _pad10[0xb0];
    s32 m_nSeqCount;        // +0xc0
    u8 _padC4[0x1c];
    s32 m_nStrTblSize;      // +0xe0
    s32 m_nStrTblCount;     // +0xe4
    s32 m_nStrTblOfs;       // +0xe8
    s32 m_nGroupCount;      // +0xec
    s32 m_nGroupOfs;        // +0xf0
};

struct ActMapBucketM1
{
    void* pElems;           // +0x00
    u8 _pad08[0x10];
    s32 m_nCount;           // +0x18
    u8 _pad1c[0x04];
}; // 0x20

struct ActMapTableM1
{
    ActMapBucketM1* m_pBuckets; // +0x00
    u8 _pad08[0x10];
    s32 m_nBucketCount;         // +0x18
};

struct ActMapM1
{
    void* m_pData;          // +0x00
    u8 _pad08[0x08];
    ActMapTableM1 m_Table;  // +0x10
};

struct DynSeqM1
{
    u8 _pad00[0x08];
    struct {
        u8 _pad00[0x08];
        void* pSeq;
        u8 _pad10[0x08];
    }* m_pEntries;          // +0x08
    u8 _pad10[0x10];
    s32 m_nCount;           // +0x20
};

struct StudioPtrM1
{
    u8 _pad00[0x08];
    StudioHdrM1* m_pHdr;    // +0x08
    DynSeqM1* m_pDyn;       // +0x10
    u8 _pad18[0x840];
    ActMapM1* m_pActMap;    // +0x858
};

struct AnimEntM1
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0x0e];
    const char* m_pszName;  // +0x68
    u8 _pad70[0x6e];
    s16 m_nModelIdx;        // +0xde
    u8 _padE0[0xa80];
    u8 m_SubB60[0x244];     // +0xb60
    s32 m_nSeed;            // +0xda4
    u8 _padDA8[0x14];
    u32 m_fAnimFlags;       // +0xdbc
    u8 _padDC0[0x218];
    StudioPtrM1* m_pStudio; // +0xfd8
    s32 m_nSequence;        // +0xfe0
    f32 m_flCycle;          // +0xfe4
    u8 _padFE8[0x04];
    f32 m_flAnimTime;       // +0xfec
    f32 m_flPrevCycle;      // +0xff0
    f32 m_flPlaybackRate;   // +0xff4
    u8 _padFF8[0x218];
    s32 m_nMode;            // +0x1210
    u8 _pad1214[0x3c];
    f32 m_flEndTime;        // +0x1250
    u8 _pad1254[0x44];
    s32 m_Modifiers[20];    // +0x1298
    s32 m_nModCount;        // +0x12e8
};

__forceinline StudioPtrM1* GetModelPtrM1(AnimEntM1* pEnt)
{
    if (!pEnt->m_pStudio)
    {
        s32 nIdx = pEnt->m_nModelIdx;
        if ((*g_ppMdlCacheM1)->GetModel(g_ppMdlCacheM1, nIdx))
            LockStudioM1(pEnt);
    }
    if (pEnt->m_pStudio && pEnt->m_pStudio->m_pHdr)
        return pEnt->m_pStudio;
    return nullptr;
}

__forceinline s32& EntSeqM1(AnimEntM1* pEnt) { return pEnt->m_nSequence; }
__forceinline f32& EntCycleM1(AnimEntM1* pEnt) { return pEnt->m_flCycle; }
__forceinline f32& EntAnimTimeM1(AnimEntM1* pEnt) { return pEnt->m_flAnimTime; }
__forceinline f32& EntPrevCycleM1(AnimEntM1* pEnt) { return pEnt->m_flPrevCycle; }
__forceinline f32& EntRateM1(AnimEntM1* pEnt) { return pEnt->m_flPlaybackRate; }

__forceinline void MarkDirtyM1(AnimEntM1* pEnt)
{
    if (pEnt->m_nEdictIdx != -1)
    {
        _InterlockedOr16((volatile s16*)(g_pGlobalsM1->m_pSlots + 0x40) + pEnt->m_nEdictIdx, 0x200);
    }
}

struct GroupDescM1
{
    s32 m_nNameOfs;
    s32 m_nCount;
    s32 m_nDiv;
    s32 m_nEntryOfs;
}; // 0x10

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b4f600 (183B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4f600 symbol=AnimEnt_SetBodygroupCheckedM1 status=cleaned name=AnimEnt_SetBodygroupCheckedM1 subsys=particles
void AnimEnt_SetBodygroupCheckedM1(AnimEntM1* pEnt, s32 nGroup, s32 nVal)
{
    StudioPtrM1* pStudio = GetModelPtrM1(pEnt);
    if (nGroup < 0 || nGroup >= pStudio->m_pHdr->m_nGroupCount)
    {
        DevWarning_8ddb70("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
        return;
    }
    if (IsValidBodygroupM1(pStudio, nGroup, nVal))
        SetBodygroupM1(pEnt, nGroup, nVal);
}

// ---------------------------------------------------------------------------
// 0x140b4c790 (204B)
// ---------------------------------------------------------------------------
struct SeqEventM1
{
    s32 m_nEvent;           // +0x00
    u8 _pad04[0x14];
    u32 m_fFlags;           // +0x18
    u8 _pad1c[0x14];
}; // 0x30


// ---------------------------------------------------------------------------
// 0x140b487d0 (221B)
// ---------------------------------------------------------------------------
struct ActKeyM1
{
    s32 m_nAct;
    s32 m_n1;
    s32 m_n2;
    s32 m_n3;
};

__forceinline s32 GetActCountM1(StudioPtrM1* pStudio, s32 nAct)
{
    ActMapM1* pMap = pStudio->m_pActMap;
    if (!pMap)
    {
        pMap = (ActMapM1*)GetActivityMapM1(pStudio);
        pStudio->m_pActMap = pMap;
    }
    if (pMap->m_pData)
    {
        ActKeyM1 key = { nAct, 0, 0, 0 };
        ActMapTableM1* pTbl = &pMap->m_Table;
        u32 h = LookupActivityHashM1(pTbl, &key);
        s32 hi = (s32)(h >> 16);
        if (hi < pTbl->m_nBucketCount)
        {
            ActMapBucketM1* pBucket = &pTbl->m_pBuckets[hi];
            u32 lo = h & 0xffffu;
            if ((s32)lo < pBucket->m_nCount)
            {
                return *(s32*)((u8*)pBucket->pElems + lo * 16 + 8);
            }
        }
    }
    return 0;
}


// ---------------------------------------------------------------------------
// 0x140b51b70 (225B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b4f6c0 (230B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4f6c0 symbol=AnimEnt_SetBodygroupByNameM1 status=cleaned name=AnimEnt_SetBodygroupByNameM1 subsys=particles
void AnimEnt_SetBodygroupByNameM1(AnimEntM1* pEnt, s32 nGroup, const char* pszName)
{
    StudioPtrM1* pStudio = GetModelPtrM1(pEnt);
    if (nGroup < 0 || nGroup >= pStudio->m_pHdr->m_nGroupCount)
    {
        DevWarning_8ddb70("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
        return;
    }
    StudioHdrM1* pHdr = pStudio->m_pHdr;
    s32 nVal = FindBodygroupValueM1(pStudio, nGroup, pszName);
    if (nVal < 0)
    {
        GroupDescM1* pGrp = (GroupDescM1*)((u8*)pHdr + pHdr->m_nGroupOfs) + nGroup;
        const char* pGrpName = (const char*)pGrp + pGrp->m_nNameOfs;
        DevWarning_8ddb70("Body part \"%s\" does not exist in bodygroup %i (\"%s\")", pszName, nGroup, pGrpName);
        return;
    }
    SetBodygroupM1(pEnt, nGroup, nVal);
}

// ---------------------------------------------------------------------------
// 0x140b4fa10 (230B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b47640 (234B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b46d60 (407B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b46d60 symbol=AnimEnt_ResetSeqByNameM1 status=cleaned name=AnimEnt_ResetSeqByNameM1 subsys=particles
void AnimEnt_ResetSeqByNameM1(AnimEntM1* pEnt, const char* pszSeq)
{
    StudioPtrM1* pStudio = GetModelPtrM1(pEnt);
    if (g_pServerM1->maxClients > 0 && !pStudio)
    {
        DevWarning_8ddb70("Tried to play an animation '%s' on an entity with no model(%s)\n", pszSeq, pEnt->m_pszName);
        return;
    }
    s32 nSeq = LookupSeqByNameM1(pEnt, pszSeq);
    if (nSeq == -1)
    {
        StudioHdrM1* pHdr = pStudio->m_pHdr;
        const char* pName = pHdr->m_nNameOfs ? ((const char*)pHdr + pHdr->m_nNameOfs) : nullptr;
        DevWarning_8ddb70("Anim Sequence '%s' not found for model '%s'", pszSeq, pName);
        return;
    }
    SetSeqM1(pEnt, nSeq, 0.0f, true);
    if (Q_strnicmpM1(pszSeq, "ACT_", 4) == 0)
    {
        StudioPtrM1* pS = GetModelPtrM1(pEnt);
        if (GetSeqFlagsM1(pS, nSeq) & 1u)
        {
            u32 nNew = pEnt->m_fAnimFlags | (1u << 14);
            if (pEnt->m_fAnimFlags != nNew)
            {
                MarkDirtyM1(pEnt);
                pEnt->m_fAnimFlags = nNew;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// 0x140b46f00 (420B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b46f00 symbol=AnimEnt_ResetSeqByName2M1 status=cleaned name=AnimEnt_ResetSeqByName2M1 subsys=particles
void AnimEnt_ResetSeqByName2M1(AnimEntM1* pEnt, const char* pszSeq)
{
    StudioPtrM1* pStudio = GetModelPtrM1(pEnt);
    if (g_pServerM1->maxClients > 0 && !pStudio)
    {
        DevWarning_8ddb70("Tried to play an animation '%s' on an entity with no model(%s)\n", pszSeq, pEnt->m_pszName);
        return;
    }
    s32 nSeq = LookupSeqByNameM1(pEnt, pszSeq);
    if (nSeq == -1)
    {
        StudioHdrM1* pHdr = pStudio->m_pHdr;
        const char* pName = pHdr->m_nNameOfs ? ((const char*)pHdr + pHdr->m_nNameOfs) : nullptr;
        DevWarning_8ddb70("Anim Sequence '%s' not found for model '%s'", pszSeq, pName);
        return;
    }
    ResetOverlayM1(pEnt);
    SetSeqInternalM1(pEnt, nSeq, 0.0f);
    UpdateOverlayM1(pEnt);
    if (Q_strnicmpM1(pszSeq, "ACT_", 4) == 0)
    {
        StudioPtrM1* pS = GetModelPtrM1(pEnt);
        if (GetSeqFlagsM1(pS, nSeq) & 1u)
        {
            u32 nNew = pEnt->m_fAnimFlags | (1u << 14);
            if (pEnt->m_fAnimFlags != nNew)
            {
                MarkDirtyM1(pEnt);
                pEnt->m_fAnimFlags = nNew;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// 0x140bdd020 (412B)
// ---------------------------------------------------------------------------
__forceinline bool IsValidSeqM1(StudioPtrM1* pStudio, s32 nSeq)
{
    if (!pStudio || nSeq < 0)
        return false;
    if (!pStudio->m_pDyn)
        return nSeq < pStudio->m_pHdr->m_nSeqCount;
    if (nSeq >= pStudio->m_pDyn->m_nCount)
        return false;
    return pStudio->m_pDyn->m_pEntries[nSeq].pSeq != nullptr;
}

// @decomp va=0x140bdd020 symbol=AnimEnt_SetActivityM1 status=cleaned name=AnimEnt_SetActivityM1 subsys=particles
void AnimEnt_SetActivityM1(AnimEntM1* pEnt, s32 nAct)
{
    s32 nSeq = SelectWeightedSeqM1(pEnt, nAct, pEnt->m_Modifiers, pEnt->m_nModCount);
    StudioPtrM1* pStudio = GetModelPtrM1(pEnt);
    if (!IsValidSeqM1(pStudio, nSeq))
        return;

    if (pEnt->m_nMode == 0)
    {
        ResetSeqM1(pEnt, nSeq);
        StopAllGesturesM1(pEnt->m_SubB60);
        UpdateGestureM1(pEnt->m_SubB60, g_pGlobalsM1->curtime, pEnt->m_nSeed);
    }
    else
    {
        SetSequenceM1(pEnt, nSeq);
    }

    if (EntCycleM1(pEnt) != 0.0f)
    {
        EntCycleM1(pEnt) = 0.0f;
        NotifyCycleResetM1(pEnt, 8);
        OnAnimChangeM1(pEnt);
    }
    UpdateAnimStateM1(pEnt);

    StudioPtrM1* pS = GetModelPtrM1(pEnt);
    pEnt->m_flEndTime = GetSeqDurationM1(pEnt, pS, nSeq) + g_pGlobalsM1->curtime;
}

} // extern "C"
} // namespace detail_particles_mdl1

// --- particles_noxmm2 ---
namespace detail_particles_noxmm2
{
// Clean pure-integer functions: studio model, sparse graph, quadtree, scripted vars.


extern "C" void LockStudioNX2(void* pEnt);
extern "C" s32 FindSeqNX2(void* pHdr, s32 nAct, void* pArg);
extern "C" s32 FindByName1NX2(void* pEnt, const char* pszName);
extern "C" s32 FindByName2NX2(void* pHdr, const char* pszName);
extern "C" s32 LookupVarIdxNX2(void* pEnt, const char* pszName);
extern "C" s32 LookupVarIdxPairNX2(const char* pszName, u8* pIsGlobal);
extern "C" void UnlinkQNodeNX2(void* pNode);
extern "C" bool CheckTeamRelNX2(s32 a, s32 b);
extern "C" void DetachParentNX2(void* pParent, void* pChild);
extern "C" void Dtor12F8NX2(void* pSub);
extern "C" void BaseDtorNX2(void* pThis);

struct EntInfoNX2
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

extern EntInfoNX2 g_EntListNX2[];

__forceinline void* ResolveHandleNX2(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = h & 0xFFFFu;
    EntInfoNX2* pInfo = &g_EntListNX2[idx];
    if (pInfo->m_nSerial == (h >> 16))
        return pInfo->m_pEntity;
    return nullptr;
}

struct MdlCacheVtblNX2
{
    u8 _pad00[0x08];
    void* (*GetModel)(void* pSelf, s32 nIdx);
};

extern MdlCacheVtblNX2** g_ppMdlCacheNX2;

struct StudioHdrNX2
{
    u8 _pad00[0xe0];
    s32 m_nStrTblSize;      // +0xe0
    s32 m_nStrTblCount;     // +0xe4
    s32 m_nStrTblOfs;       // +0xe8
    s32 m_nGroupCount;      // +0xec
    s32 m_nGroupOfs;        // +0xf0
};

struct StudioPtrNX2
{
    u8 _pad00[0x08];
    StudioHdrNX2* m_pHdr;   // +0x08
};

struct AnimEntNX2
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
    u8 _padE0[0xa54];
    s32 m_nSeed;            // +0xb34
    u8 _padB38[0x4a0];
    StudioPtrNX2* m_pStudio;// +0xfd8
};

__forceinline StudioPtrNX2* GetModelPtrNX2(AnimEntNX2* pEnt)
{
    if (!pEnt->m_pStudio)
    {
        s32 nIdx = pEnt->m_nModelIdx;
        if ((*g_ppMdlCacheNX2)->GetModel(g_ppMdlCacheNX2, nIdx))
            LockStudioNX2(pEnt);
    }
    if (pEnt->m_pStudio && pEnt->m_pStudio->m_pHdr)
        return pEnt->m_pStudio;
    return nullptr;
}

struct GroupDescNX2
{
    s32 m_n00;
    s32 m_nCount;           // +0x04
    s32 m_nDiv;             // +0x08
    s32 m_nEntryOfs;        // +0x0c
}; // 0x10

extern const char g_EmptyStrNX2[];

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b4f390 (223B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b4f930 (223B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b4f860 (196B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4f860 symbol=AnimEnt_GetSubModelIdxNX2 status=cleaned name=AnimEnt_GetSubModelIdxNX2 subsys=particles
s32 AnimEnt_GetSubModelIdxNX2(AnimEntNX2* pEnt, s32 nGroup)
{
    StudioPtrNX2* pStudio = GetModelPtrNX2(pEnt);
    if (nGroup < 0 || nGroup >= pStudio->m_pHdr->m_nGroupCount)
    {
        DevWarning_8ddb70("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
        return -1;
    }
    GroupDescNX2* pGroup = (GroupDescNX2*)((u8*)pStudio->m_pHdr + pStudio->m_pHdr->m_nGroupOfs) + nGroup;
    s32 nIdx = 0;
    if (pGroup->m_nCount > 1)
        nIdx = (pEnt->m_nSeed / pGroup->m_nDiv) % pGroup->m_nCount;
    return nIdx;
}

// ---------------------------------------------------------------------------
// 0x140b4f7b0 (171B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4f7b0 symbol=AnimEnt_FindSeqInGroupNX2 status=cleaned name=AnimEnt_FindSeqInGroupNX2 subsys=particles
s32 AnimEnt_FindSeqInGroupNX2(AnimEntNX2* pEnt, s32 nGroup, void* pArg)
{
    StudioPtrNX2* pStudio = GetModelPtrNX2(pEnt);
    if (nGroup < 0 || nGroup >= pStudio->m_pHdr->m_nGroupCount)
    {
        DevWarning_8ddb70("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
        return -1;
    }
    return FindSeqNX2(pStudio, nGroup, pArg);
}

// ---------------------------------------------------------------------------
// 0x140b4b800 (119B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4b800 symbol=AnimEnt_HasName1NX2 status=cleaned name=AnimEnt_HasName1NX2 subsys=particles
bool AnimEnt_HasName1NX2(AnimEntNX2* pEnt, const char* pszName)
{
    if (!GetModelPtrNX2(pEnt))
        return false;
    return FindByName1NX2(pEnt, pszName) != -1;
}

// ---------------------------------------------------------------------------
// 0x140b4b880 (116B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4b880 symbol=AnimEnt_HasName2NX2 status=cleaned name=AnimEnt_HasName2NX2 subsys=particles
bool AnimEnt_HasName2NX2(AnimEntNX2* pEnt, const char* pszName)
{
    StudioPtrNX2* pStudio = GetModelPtrNX2(pEnt);
    if (!pStudio)
        return false;
    return FindByName2NX2(pStudio, pszName) != -1;
}

// ---------------------------------------------------------------------------
// 0x140b51c60 (286B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f6c360 (331B), 0x140f6c240 (282B), 0x140f6c130 (264B) — sparse edge graph
// ---------------------------------------------------------------------------
struct EdgeNodeNX2
{
    u16 a;          // +0x00
    u16 b;          // +0x02
    u16 nextA;      // +0x04
    u16 nextB;      // +0x06
}; // 8

struct EdgeGraphNX2
{
    s32 m_nNodeCount;       // +0x00
    EdgeNodeNX2 m_Edges[1]; // +0x04 (offset 0x2584 = 0x04 + 0x2580 -> 0x4b0 edges)
    // m_nFreeHead at +0x2584
    // m_nEdgeCount at +0x2588
    // m_Heads at +0x258c
};

__forceinline EdgeNodeNX2* GraphEdgesNX2(EdgeGraphNX2* g) { return g->m_Edges; }
__forceinline u16& GraphFreeHeadNX2(EdgeGraphNX2* g) { return *(u16*)((u8*)g + 0x2584); }
__forceinline s32& GraphEdgeCountNX2(EdgeGraphNX2* g) { return *(s32*)((u8*)g + 0x2588); }
__forceinline u16* GraphHeadsNX2(EdgeGraphNX2* g) { return (u16*)((u8*)g + 0x258c); }




// ---------------------------------------------------------------------------
// 0x140f6a120 (310B) Quadtree node insert
// ---------------------------------------------------------------------------
struct QTreeNodeNX2
{
    s16 m_nChildren[4];     // +0x00 (m_nChildren[0] == -2 means leaf)
    u32 m_nMinX;            // +0x08
    u32 m_nMinY;            // +0x0c
    u32 m_nMaxX;            // +0x10
    u32 m_nMaxY;            // +0x14
    u32 m_nMidX;            // +0x18
    u32 m_nMidY;            // +0x1c
    struct QItemNX2* m_pHead; // +0x20
}; // 0x28

struct QItemNX2
{
    u32 m_nMinX;            // +0x00
    u8 _pad04[0x04];
    u32 m_nMinY;            // +0x08
    u8 _pad0c[0x44];
    u32 m_nMaxX;            // +0x50
    u8 _pad54[0x04];
    u32 m_nMaxY;            // +0x58
    u8 _pad5c[0x44];
    QItemNX2* m_pNext;      // +0xa0
    QItemNX2* m_pPrev;      // +0xa8
    s16 m_nNode;            // +0xb0
};

struct QTreeNX2
{
    u8 _pad00[0x18];
    QTreeNodeNX2* m_pNodes; // +0x18
    s32 m_nRoot;            // +0x20
};


// ---------------------------------------------------------------------------
// 0x140b62920 (287B), 0x140bfa530 (287B), 0x140b62cb0 (255B), 0x140bfa8e0 (253B)
// ---------------------------------------------------------------------------
struct ScriptVarDescNX2
{
    u8 _pad00[0x08];
    s32 m_nClass;           // +0x08
    s32 m_nType;            // +0x0c
    s32 m_nIndex;           // +0x10
    u8 _pad14[0x0c];
}; // 0x20

struct ScriptVarVtblNX2
{
    u8 _pad00[0x8c8];
    bool (*GetBool)(void* pSelf, s32 nIdx);
    u8 _pad8D0[0x18];
    u32* (*GetHandle)(void* pSelf, u32* pOut, s32 nIdx);
};

struct ScriptEnt49CNX2
{
    u8 _pad00[0x49c];
    u32 m_hTarget;          // +0x49c
};

struct ScriptEnt7A80NX2
{
    u8 _pad00[0x7a80];
    u32 m_hTarget0;         // +0x7a80
    u32 m_hTarget1;         // +0x7a84
};

extern ScriptVarDescNX2 g_VarDescsNX2[];
extern u8 g_VarDefaultsNX2[]; // stride 0x108





// ---------------------------------------------------------------------------
// 0x140bf2190 (331B)
// ---------------------------------------------------------------------------
struct RelTargetNX2
{
    u8 _pad00[0x3a0];
    u32 m_hOwner;           // +0x3a0
    u8 _pad3a4[0x1f0];
    s32 m_nTeam;            // +0x594
    u8 _pad598[0x88];
    u32 m_hSelfRef;         // +0x620
    u32 m_fMask;            // +0x624
};

struct RelSelfNX2
{
    u8 _pad00[0x594];
    s32 m_nTeam;            // +0x594
    u8 _pad598[0x5970];
    u8* m_pState;           // +0x5f08
};

extern u32 g_nFlagOfsNX2;
extern u32 g_nModeOfsNX2;


// ---------------------------------------------------------------------------
// 0x140bb6920 (288B)
// ---------------------------------------------------------------------------
struct TeamTableNX2
{
    u8 _pad00[0x8028];
    u64 m_BitsA[2];         // +0x8028
    u64 m_BitsB[2];         // +0x8038
};

struct TeamGlobalsNX2
{
    u8 _pad00[0x8022];
    u8 m_bFFA;              // +0x8022
};

extern TeamTableNX2 g_TeamTableNX2;
extern TeamGlobalsNX2* g_pTeamGlobalsNX2;


// ---------------------------------------------------------------------------
// 0x140b7a540 (111B) CPropDoor::vfunc_134
// ---------------------------------------------------------------------------
struct PropDoorNX2
{
    u8 _pad00[0x12f8];
    u8 m_Sub12f8[0xdc];     // +0x12f8
    u32 m_hParent;          // +0x13d4
};


} // extern "C"
} // namespace detail_particles_noxmm2

