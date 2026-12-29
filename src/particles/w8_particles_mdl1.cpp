// Wave 8 studio-model / CBaseAnimating helper functions (batch 1).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

extern "C" void ErrorM1(const char* fmt, ...);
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
        ErrorM1("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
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
        ErrorM1("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
        return;
    }
    StudioHdrM1* pHdr = pStudio->m_pHdr;
    s32 nVal = FindBodygroupValueM1(pStudio, nGroup, pszName);
    if (nVal < 0)
    {
        GroupDescM1* pGrp = (GroupDescM1*)((u8*)pHdr + pHdr->m_nGroupOfs) + nGroup;
        const char* pGrpName = (const char*)pGrp + pGrp->m_nNameOfs;
        ErrorM1("Body part \"%s\" does not exist in bodygroup %i (\"%s\")", pszName, nGroup, pGrpName);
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
        ErrorM1("Tried to play an animation '%s' on an entity with no model(%s)\n", pszSeq, pEnt->m_pszName);
        return;
    }
    s32 nSeq = LookupSeqByNameM1(pEnt, pszSeq);
    if (nSeq == -1)
    {
        StudioHdrM1* pHdr = pStudio->m_pHdr;
        const char* pName = pHdr->m_nNameOfs ? ((const char*)pHdr + pHdr->m_nNameOfs) : nullptr;
        ErrorM1("Anim Sequence '%s' not found for model '%s'", pszSeq, pName);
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
        ErrorM1("Tried to play an animation '%s' on an entity with no model(%s)\n", pszSeq, pEnt->m_pszName);
        return;
    }
    s32 nSeq = LookupSeqByNameM1(pEnt, pszSeq);
    if (nSeq == -1)
    {
        StudioHdrM1* pHdr = pStudio->m_pHdr;
        const char* pName = pHdr->m_nNameOfs ? ((const char*)pHdr + pHdr->m_nNameOfs) : nullptr;
        ErrorM1("Anim Sequence '%s' not found for model '%s'", pszSeq, pName);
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
