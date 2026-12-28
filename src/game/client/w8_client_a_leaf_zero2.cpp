#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client flag translation, pool purge, and panel helpers
// ---------------------------------------------------------------------------

struct PoolNode6B3_LZ2
{
    u8  pad_00[0x18];
    u16 m_nPrev; // +0x18
    u16 m_nNext; // +0x1a
    u8  pad_1c[0x04];
};

struct Pool6B3_LZ2
{
    PoolNode6B3_LZ2* m_pNodes; // +0x00
    u8               pad_08[0x10];
    u16              m_nHead;  // +0x18
    u16              m_nTail;  // +0x1a
    u16              m_nFree;  // +0x1c
    u16              m_nCount; // +0x1e
    u16              pad_20;
    u16              m_nMax;   // +0x22
};

struct Ent61C_LZ2;
struct Ent61CVtbl_LZ2
{
    u8   pad_00[0x688];
    bool (*IsActive)(Ent61C_LZ2* pThis); // +0x688
};
struct Ent61C_LZ2
{
    Ent61CVtbl_LZ2* vtbl;
    u8              pad_08[0x8d0];
    u16             m_hSlot; // +0x8d8
};

struct SlotPool61C_LZ2
{
    volatile s32 m_nCount;     // +0x00
    volatile s32 m_nGen;       // +0x04
    void*        m_pEnts[512]; // +0x08
};

struct BmpOld_LZ2;
struct BmpOldVtbl_LZ2
{
    u8   pad_00[0x30];
    void (*Destroy)(BmpOld_LZ2* pThis, s32 flags); // +0x30
};
struct BmpOld_LZ2
{
    BmpOldVtbl_LZ2* vtbl;
    u8              pad_08[0x1c];
    u8              m_r; // +0x24
    u8              m_g; // +0x25
    u8              m_b; // +0x26
    u8              m_a; // +0x27
};

struct BmpPanel_LZ2
{
    u8          pad_00[0x278];
    BmpOld_LZ2* m_pBmp;   // +0x278
    s32         m_r;      // +0x280
    s32         m_g;      // +0x284
    s32         m_b;      // +0x288
    s32         m_a;      // +0x28c
    u8          m_bOwned; // +0x290
};

struct Team6CE_LZ2;
struct Team6CEVtbl_LZ2
{
    u8   pad_00[0x720];
    bool (*MatchId)(Team6CE_LZ2* pThis, s32 id); // +0x720
};
struct Team6CE_LZ2
{
    Team6CEVtbl_LZ2* vtbl;
};

struct TeamVec_LZ2
{
    Team6CE_LZ2** m_pMemory; // +0x00
    s64           m_nAlloc;  // +0x08
    s64           m_nGrow;   // +0x10
    s32           m_Size;    // +0x18
};

struct Item729_LZ2
{
    u8           pad_00[0x18];
    void*        m_pObj;  // +0x18
    u8           pad_20[0x08];
    s32          m_nVal;  // +0x28
    u8           pad_2c[0x0c];
    Item729_LZ2* m_pNext; // +0x38
};

struct IObjMgr729_LZ2;
struct IObjMgr729Vtbl_LZ2
{
    u8   pad_00[0xa8];
    bool (*FnA8)(IObjMgr729_LZ2* pThis, void* pObj);  // +0xa8
    u8   pad_b0[0x78];
    bool (*Fn128)(IObjMgr729_LZ2* pThis, void* pObj); // +0x128
};
struct IObjMgr729_LZ2
{
    IObjMgr729Vtbl_LZ2* vtbl;
};

struct SSEffect_LZ2;
struct SSEffectVtbl_LZ2
{
    void (*Render)(SSEffect_LZ2* pThis);        // +0x00
    u8   pad_08[0x18];
    void (*SetEnabled)(SSEffect_LZ2* pThis, bool b); // +0x20
    bool (*IsEnabled)(SSEffect_LZ2* pThis);     // +0x28
};
struct SSEffect_LZ2
{
    SSEffectVtbl_LZ2* vtbl;
};

struct SSNode_LZ2
{
    u8            pad_00[0x08];
    SSEffect_LZ2* m_pEffect; // +0x08
    SSNode_LZ2*   m_pNext;   // +0x10
};

struct SSMgr_LZ2;
struct SSMgrVtbl_LZ2
{
    u8            pad_00[0x10];
    SSEffect_LZ2* (*FindEffect)(SSMgr_LZ2* pThis, const char* pszName); // +0x10
};
struct SSMgr_LZ2
{
    SSMgrVtbl_LZ2* vtbl;
};

struct ConVar744_LZ2;
struct ConVar744Vtbl_LZ2
{
    u8  pad_00[0x58];
    s32 (*GetInt)(ConVar744_LZ2* pThis); // +0x58
    u8  pad_60[0x20];
    void (*SetInt)(ConVar744_LZ2* pThis, s32 v); // +0x80
};
struct ConVar744_LZ2
{
    ConVar744Vtbl_LZ2* vtbl;
    u8                 pad_08[0x64];
    s32                m_nVal; // +0x6c
};

struct Vec3_LZ2
{
    float x, y, z;
};

struct Ent5EE_LZ2;
struct Ent5EEVtbl_LZ2
{
    u8   pad_00[0x800];
    bool (*IsReady)(Ent5EE_LZ2* pThis); // +0x800
};
struct Ent5EE_LZ2
{
    Ent5EEVtbl_LZ2* vtbl;
    u8              pad_08[0x1090];
    u8*             m_pArr;   // +0x1098
    u8              pad_10a0[0x10];
    s32             m_nCount; // +0x10b0
};

struct Ent622_LZ2;
struct Ent622Vtbl_LZ2
{
    u8   pad_00[0x328];
    void (*Refresh)(Ent622_LZ2* pThis); // +0x328
};
struct Ent622_LZ2
{
    Ent622Vtbl_LZ2* vtbl;
    u8              pad_08[0x73c];
    s32             m_n744; // +0x744
};

struct Node622_LZ2
{
    Ent622_LZ2* m_pEnt;  // +0x00
    u16         m_nPrev; // +0x08
    u16         m_nNext; // +0x0a
    u32         pad_0c;
};

struct List622_LZ2
{
    Node622_LZ2* m_pNodes; // +0x00
    u8           pad_08[0x10];
    u16          m_nHead;  // +0x18
};

extern "C"
{
    extern Pool6B3_LZ2      g_Pool_6B3;
    extern SlotPool61C_LZ2  g_SlotPool_61C;
    extern TeamVec_LZ2      g_Teams_6CE;
    extern IObjMgr729_LZ2*  g_pObjMgr_729;
    extern u8               g_bFlag_744;
    extern ConVar744_LZ2    g_ConVar_744;
    extern const char       g_szEffect_744[];
    extern SSNode_LZ2*      g_pSSHead_744;
    extern ConVar744_LZ2*   g_pToggle_622;
    extern List622_LZ2      g_List_622;
}

extern "C" {

// @decomp va=0x1406b3270 symbol=PurgePool_6B3270 status=cleaned name=sub_1406b3270 subsys=client_entities
void PurgePool_6B3270()
{
    if (g_Pool_6B3.m_nMax == 0xffff)
        return;
    u16 cur = g_Pool_6B3.m_nHead;
    while (cur != 0xffff)
    {
        PoolNode6B3_LZ2* pN = &g_Pool_6B3.m_pNodes[cur];
        u16 nxt = pN->m_nNext;
        pN->m_nPrev = cur;
        pN->m_nNext = (nxt == 0xffff) ? g_Pool_6B3.m_nFree : nxt;
        cur = nxt;
    }
    if (g_Pool_6B3.m_nHead != 0xffff)
        g_Pool_6B3.m_nFree = g_Pool_6B3.m_nHead;
    g_Pool_6B3.m_nHead = 0xffff;
    g_Pool_6B3.m_nTail = 0xffff;
    g_Pool_6B3.m_nCount = 0;
}

// @decomp va=0x140748ba0 symbol=CBitmapPanel_vfunc239_W8 status=cleaned name=CBitmapPanel::vfunc_239 subsys=client_entities
void CBitmapPanel_vfunc239_W8(BmpPanel_LZ2* pThis, BmpOld_LZ2* pBmp)
{
    if (pThis->m_pBmp && pThis->m_bOwned)
        pThis->m_pBmp->vtbl->Destroy(pThis->m_pBmp, 1);
    pThis->m_pBmp = pBmp;
    pThis->m_bOwned = (pBmp == nullptr) ? 1 : 0;
    if (pBmp)
    {
        pThis->m_r = pBmp->m_r;
        pThis->m_g = pBmp->m_g;
        pThis->m_b = pBmp->m_b;
        pThis->m_a = pBmp->m_a;
    }
}

// @decomp va=0x1406ce2f0 symbol=FindTeamById_6CE2F0 status=cleaned name=sub_1406ce2f0 subsys=client_entities
Team6CE_LZ2* FindTeamById_6CE2F0(s32 id)
{
    for (s32 i = 0; i < g_Teams_6CE.m_Size; ++i)
    {
        if (g_Teams_6CE.m_pMemory[i]->vtbl->MatchId(g_Teams_6CE.m_pMemory[i], id))
            return g_Teams_6CE.m_pMemory[i];
    }
    return nullptr;
}

} // extern "C"
