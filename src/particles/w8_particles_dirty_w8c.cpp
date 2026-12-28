// Wave 8 entity/particle MarkDirty setters and helpers (batch C).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void LockCritDWC(void* pCrit);
extern "C" __declspec(dllimport) void UnlockCritDWC(void* pCrit);
extern "C" void CopyStrNDWC(char* dst, const char* src, size_t n);
extern "C" void* GetFactoryDWC();
extern "C" void RegisterEntDWC(void* pEnt, void* pEnt2);
extern "C" void InitPropDWC(void* pArg1, void* pDst, void* pArg2, const char* pszDef, s32 a, s32 b);
extern "C" void PostPropInitDWC(void* pArg, void* pEnt);
extern "C" void* GetStudioPtrDWC(void* pEnt);
extern "C" s32 LookupSeqDWC(void* pEnt, const char* pszSeq);
extern "C" void SetSeqDWC(void* pEnt, s32 nSeq, f32 flUnused, bool bReset);
extern "C" void NotifyPropStateDWC(void* pEnt, s32 nFlag, s32 nVal);
extern "C" void ErrorDWC(const char* fmt, ...);
extern "C" void ClearSubDWC(void* pSub);
extern "C" void SetSeq0DWC(void* pEnt, s32 nSeq);
extern "C" void ClearSlotIdxDWC(void* pObj, s32 nIdx);
extern "C" void ReleaseHandleDWC(void* pMgr, void* pHandle);
extern "C" void NotifyDirtyDWC(void* pEnt, s32 nFlags);

struct GlobalsDWC
{
    u8 _pad00[0x34];
    s32 maxClients;         // +0x34
    u8 _pad38[0x34];
    s32 m_bFlag6c;          // +0x6c
    u8 _pad70[0x08];
    u8* m_pSlots;           // +0x78
};

struct PrecacheVtblDWC
{
    u8 _pad00[0x40];
    s32 (*Precache)(void* pSelf, bool bFlag, const char* pszName, s32 nArg, void* pNull);
};

struct SlotObjVtblDWC
{
    u8 _pad00[0x188];
    s32* (*GetEntry)(void* pSelf);
};

struct SlotObjDWC
{
    SlotObjVtblDWC* vftable;
};

struct IMemAllocDWC
{
    void* (*Realloc)(void* pSelf, size_t nBytes);
    void (*Free)(void* pSelf, void* pMem);
};

struct UtlVecIntDWC
{
    s32* m_pMemory;         // +0x00
    s32 m_nAllocationCount; // +0x04
    s32 m_nGrowSize;        // +0x08
    s32 m_Size;             // +0x0c
    IMemAllocDWC* m_pAlloc; // +0x10
};

struct EntDWC
{
    struct {
        u8 _pad00[0x48];
        void (*V48)(void* pSelf);
        u8 _pad50[0x68];
        void (*PostSpawn)(void* pSelf);
        u8 _padC0[0xd8];
        void* (*GetSub198)(void* pSelf);
        u8 _pad1A0[0x3c8];
        void (*V568)(void* pSelf, bool bFlag);
        void (*V570)(void* pSelf);
        u8 _pad578[0x3d0];
        void (*V948)(void* pSelf);
    }* vftable;             // +0x00
    u8 _pad08[0x50];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0x0e];
    const char* m_pszName;  // +0x68
    u8 _pad70[0x1d0];
    s32 m_n240;             // +0x240
    u8 _pad244[0x04];
    char m_szStr248[0x40];  // +0x248
    u8 _pad288[0x130];
    void* m_p3B8;           // +0x3b8
    u8 _pad3C0[0x1fc];
    f32 m_fl5BC;            // +0x5bc
    u8 _pad5C0[0x04];
    f32 m_fl5C4;            // +0x5c4
    u8 _pad5C8[0x598];
    u8 m_SubB60[0x24c];     // +0xb60
    s32 m_nDAC;             // +0xdac
    void* m_pDB0;           // +0xdb0
    u8 _padDB8[0x04];
    u32 m_fFlagsDBC;        // +0xdbc
    u8 _padDC0[0x16c];
    s32 m_nF2C;             // +0xf2c
    s32 m_nF30;             // +0xf30
    s32 m_nF34;             // +0xf34
    u8 _padF38[0xa8];
    s32 m_nSequence;        // +0xfe0
    u8 _padFE4[0x20c];
    s32 m_n11F0;            // +0x11f0
    u32 m_f11F4;            // +0x11f4
};

struct StudioHdrDWC
{
    u8 _pad00[0x0c];
    s32 m_nNameOfs;         // +0x0c
    u8 _pad10[0xb0];
    s32 m_nSeqCount;        // +0xc0
    u8 _padC4[0xa8];
    f32 m_fl16C;            // +0x16c
};

struct DynSeqDWC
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

struct StudioPtrDWC
{
    u8 _pad00[0x08];
    StudioHdrDWC* m_pHdr;   // +0x08
    DynSeqDWC* m_pDyn;      // +0x10
};

extern GlobalsDWC* g_pGlobalsDWC;
extern GlobalsDWC* g_pServerDWC;
extern GlobalsDWC* g_pModeDWC;
extern PrecacheVtblDWC** g_ppPrecacheDWC;
extern u8 g_CritDWC;
extern u8 g_bSkipListDWC;
extern EntDWC* g_pEntListDWC[];
extern s64 g_nEntListCountDWC;
extern UtlVecIntDWC g_VecDWC;
extern u8 g_MgrADWC[0x100];
extern u8 g_MgrBDWC[0x100];
extern const char g_szPropClassDWC[];
extern const char g_szEmptyDefDWC[];

__forceinline void MarkDirtyDWC(EntDWC* pEnt)
{
    if (pEnt->m_nEdictIdx != -1)
    {
        _InterlockedOr16((volatile s16*)(g_pGlobalsDWC->m_pSlots + 0x40) + pEnt->m_nEdictIdx, 0x200);
    }
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b61030 (420B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bd6950 (451B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b4efa0 (453B)
// ---------------------------------------------------------------------------
__forceinline bool IsValidSeqDWC(StudioPtrDWC* pStudio, s32 nSeq)
{
    if (!pStudio || nSeq < 0)
        return false;
    if (!pStudio->m_pDyn)
        return nSeq < pStudio->m_pHdr->m_nSeqCount;
    if (nSeq >= pStudio->m_pDyn->m_nCount)
        return false;
    return pStudio->m_pDyn->m_pEntries[nSeq].pSeq != nullptr;
}

// @decomp va=0x140b4efa0 symbol=Ent_OnModelChangedDWC status=cleaned name=Ent_OnModelChangedDWC subsys=particles
void Ent_OnModelChangedDWC(void* /*pUnused*/, EntDWC* pEnt)
{
    if (pEnt->m_p3B8)
    {
        pEnt->vftable->V570(pEnt);
        pEnt->vftable->V568(pEnt, true);
    }
    s32 nSeq = pEnt->m_nSequence;
    StudioPtrDWC* pStudio = (StudioPtrDWC*)GetStudioPtrDWC(pEnt);
    if (!IsValidSeqDWC(pStudio, nSeq))
        SetSeq0DWC(pEnt, 0);

    ClearSubDWC(pEnt->m_SubB60);
    void* pSub = pEnt->vftable->GetSub198(pEnt);
    if (pSub)
    {
        for (s32 i = 0; i < 4; ++i)
            ClearSlotIdxDWC(pSub, i);
    }

    void* pHandle = pEnt->m_pDB0;
    pEnt->m_nF2C = -1;
    pEnt->m_nF30 = -1;
    pEnt->m_nF34 = -1;
    u8* pMgr = g_pModeDWC->m_bFlag6c ? g_MgrADWC : g_MgrBDWC;
    LockCritDWC(pMgr + 0x80);
    ReleaseHandleDWC(pMgr, pHandle);
    UnlockCritDWC(pMgr + 0x80);
    pEnt->m_pDB0 = nullptr;

    pEnt->vftable->V948(pEnt);
    if (pEnt->m_fl5BC <= 0.0f)
    {
        StudioPtrDWC* pS = (StudioPtrDWC*)GetStudioPtrDWC(pEnt);
        f32 flNew = pS->m_pHdr->m_fl16C;
        if (pEnt->m_fl5C4 != flNew)
        {
            MarkDirtyDWC(pEnt);
            pEnt->m_fl5C4 = flNew;
        }
    }
    pEnt->vftable->V48(pEnt);
    NotifyDirtyDWC(pEnt, 0x38);
}

// ---------------------------------------------------------------------------
// 0x140b46ae0 (451B)
// ---------------------------------------------------------------------------

} // extern "C"
