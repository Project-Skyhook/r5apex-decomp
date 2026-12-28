// Wave 8 entity/particle MarkDirty setters and helpers (batch B).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

extern "C" void SetColorDWB(void* pEnt, s32 r, s32 g, s32 b);
extern "C" s32 Q_stricmpDWB(const char* a, const char* b);
extern "C" void SetEntPosDWB(void* pEnt, const f32* pPos);
extern "C" void SetEntAngDWB(void* pEnt, const f32* pAng);
extern "C" void ErrorDWB(const char* fmt, ...);
extern "C" void SendEvtDWB(const char* pszName, const void* pEvt);
extern "C" void FreeSizedDWB(void* pMem, size_t nBytes);
extern "C" void MemSetDWB(void* dst, s32 val, size_t n);
extern "C" void SprintfDWB(char* dst, const char* fmt, ...);
extern "C" void AddSub1DWB(void* pEnt, const char* pszName, s32 nFlag);
extern "C" void AddSub2DWB(void* pEnt, void* pData, s32 nFlag);

struct GlobalsDWB
{
    u8 _pad00[0x78];
    u8* m_pSlots;           // +0x78
};

struct EntInfoDWB
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

struct EntDWB
{
    struct {
        u8 _pad00[0xf8];
        void (*SetOwner)(void* pSelf, void* pOwner, s32 nArg);
    }* vftable;             // +0x00
    u8 _pad08[0x50];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0x1e];
    const char* m_pszClass; // +0x78
    u8 _pad80[0x60];
    u8 m_r;                 // +0xe0
    u8 m_g;                 // +0xe1
    u8 m_b;                 // +0xe2
    u8 _padE3[0xa7d];
    f32 m_vVecB60[12];      // +0xb60
    u8 _padB90[0x04];
    f32 m_flB94;            // +0xb94
    s32 m_nB98[5];          // +0xb98
    s32 m_nBAC[5];          // +0xbac
    u8 _padBC0[0x03];
    u8 m_bBC3[5];           // +0xbc3
    u8 _padBC8[0x04];
    s32 m_nBCC;             // +0xbcc
    u8 _padBD0[0x59e0];
    f32 m_fl65B0;           // +0x65b0
};

struct LightEntDWB
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0xb2a];
    f32 m_flB84;            // +0xb84
    f32 m_flB88;            // +0xb88
    u8 _padB8C[0x08];
    f32 m_flB94;            // +0xb94
};

struct VariantDWB
{
    u8 _pad00[0x10];
    f32 m_flVal;            // +0x10
    u8 _pad14[0x10];
    s32 m_nType;            // +0x24
};

extern GlobalsDWB* g_pGlobalsDWB;
extern EntInfoDWB g_EntListDWB[];
extern const char g_szEmptyDWB[];
extern const char g_szTargetClassDWB[];
extern f32 g_vZeroPosDWB[3];
extern f32 g_vZeroAngDWB[3];
extern f32 g_flMaxLightDWB;
extern f32 g_flMaxByteDWB;

__forceinline void MarkDirtyDWB(void* pEnt)
{
    s16 nIdx = *(s16*)((u8*)pEnt + 0x58);
    if (nIdx != -1)
    {
        _InterlockedOr16((volatile s16*)(g_pGlobalsDWB->m_pSlots + 0x40) + nIdx, 0x200);
    }
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b6f7f0 (177B) / 0x140b6f8b0 (61B) / 0x140b6f8f0 (61B) / 0x140b6f930 (61B) / 0x140b6f970 (82B)
// ---------------------------------------------------------------------------

__forceinline s32 ClampColorDWB(const VariantDWB* pVar)
{
    f32 v = (pVar->m_nType == 1) ? pVar->m_flVal : 0.0f;
    if (v < 0.0f)
        return 0;
    f32 mx = g_flMaxByteDWB;
    return (s32)fminf(mx, v);
}




// @decomp va=0x140b6f970 symbol=LightEnt_SetB94DWB status=cleaned name=LightEnt_SetB94DWB subsys=particles
void LightEnt_SetB94DWB(LightEntDWB* pEnt, const VariantDWB* pVar)
{
    f32 v = (pVar->m_nType == 1) ? pVar->m_flVal : 0.0f;
    if (pEnt->m_flB94 != v)
    {
        MarkDirtyDWB(pEnt);
        pEnt->m_flB94 = v;
    }
}

// ---------------------------------------------------------------------------
// 0x140b82bf0 (469B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b6c780 (482B) CBaseViewModel::vfunc_302
// ---------------------------------------------------------------------------
struct ViewModelDWB
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0xfa6];
    void* m_pSub1000[8];    // +0x1000
    s32 m_nCount1040;       // +0x1040
    u8 _pad1044[0x04];
    void* m_pFree1048[16];  // +0x1048
    s32 m_nFreeCount10C8;   // +0x10c8
    u8 _pad10CC[0x04];
    u8* m_pSub10D0[8];      // +0x10d0
    s32 m_nCount1110;       // +0x1110
    u8 _pad1114[0x04];
    void* m_pFree1118[16];  // +0x1118
    s32 m_nFreeCount1198;   // +0x1198
    u8 _pad119C[0x419];
    u8 m_bDirty15B5;        // +0x15b5
};

// @decomp va=0x140b6c780 symbol=ViewModel_ResetSubDWB status=cleaned name=ViewModel_ResetSubDWB subsys=particles
void ViewModel_ResetSubDWB(ViewModelDWB* pVM, bool bClearFirst)
{
    if (bClearFirst)
    {
        for (s32 i = pVM->m_nFreeCount1198 - 1; i >= 0; --i)
        {
            FreeSizedDWB(pVM->m_pFree1118[i], 0x31c);
            pVM->m_pFree1118[i] = pVM->m_pFree1118[--pVM->m_nFreeCount1198];
            pVM->m_pFree1118[pVM->m_nFreeCount1198] = nullptr;
        }
    }
    for (s32 i = 0; i < pVM->m_nCount1110; ++i)
    {
        u8* pItem = pVM->m_pSub10D0[i];
        char szBuf[0x100];
        MemSetDWB(szBuf, 0, sizeof(szBuf));
        SprintfDWB(szBuf, "%s %s %s", pItem + 0x140, pItem, pItem + 0x40);
        AddSub1DWB(pVM, szBuf, 0);
    }
    for (s32 i = pVM->m_nFreeCount10C8 - 1; i >= 0; --i)
    {
        FreeSizedDWB(pVM->m_pFree1048[i], 0x31c);
        pVM->m_pFree1048[i] = pVM->m_pFree1048[--pVM->m_nFreeCount10C8];
        pVM->m_pFree1048[pVM->m_nFreeCount10C8] = nullptr;
    }
    for (s32 i = 0; i < pVM->m_nCount1040; ++i)
    {
        AddSub2DWB(pVM, pVM->m_pSub1000[i], 0);
    }
    MarkDirtyDWB(pVM);
    pVM->m_bDirty15B5 = 0;
}

} // extern "C"
