// Client entity leaf accessors, flag mutators, and slot helpers (part A).
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>

struct IMemAlloc;
struct IMemAllocVtbl
{
    void* pad0;
    void* (*Alloc)(IMemAlloc* pThis, size_t sz); // +0x08
    void* pad1[3];
    void  (*Free)(IMemAlloc* pThis, void* pMem); // +0x28
};
struct IMemAlloc { IMemAllocVtbl* vtbl; };
extern "C" IMemAlloc* CreateGlobalMemAlloc();

// ===========================================================================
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
    extern TeamVec_LZ2      g_Teams_6CE_w8_client_a_leaf_zero2;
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
    for (s32 i = 0; i < g_Teams_6CE_w8_client_a_leaf_zero2.m_Size; ++i)
    {
        if (g_Teams_6CE_w8_client_a_leaf_zero2.m_pMemory[i]->vtbl->MatchId(g_Teams_6CE_w8_client_a_leaf_zero2.m_pMemory[i], id))
            return g_Teams_6CE_w8_client_a_leaf_zero2.m_pMemory[i];
    }
    return nullptr;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity, HUD, model render, and panel utility routines
// ---------------------------------------------------------------------------

struct EntHandleEntry_LZ4
{
    void* m_pEnt;
    s32   m_Serial;
    u8    pad[0x14];
};

struct GlobalVars_LZ4
{
    u8  pad_00[0x10];
    s32 m_nTickCount; // +0x10
};

struct MatSys_LZ4;
struct MatSysVtbl_LZ4
{
    u8   pad_00[0x18];
    void (*RemoveLight)(MatSys_LZ4* pThis, s32 key); // +0x18
};
struct MatSys_LZ4
{
    MatSysVtbl_LZ4* vtbl;
};

struct DLight_LZ4
{
    u8  pad_00[0x20];
    s32 m_nKey; // +0x20
};

struct LinkPage_LZ4;
struct LinkPageVtbl_LZ4
{
    u8   pad_00[0x20];
    void (*Fn20)(LinkPage_LZ4* pThis, s32 zero); // +0x20
};
struct LinkPage_LZ4
{
    LinkPageVtbl_LZ4* vtbl;
    u8                pad_08[0x9e0];
    s32               m_nIdx; // +0x9e8
};

struct LinkList_LZ4
{
    u8  pad_00[0xa94];
    s32 m_nSlots[64]; // +0xa94
    s32 m_nCount;     // +0xb94
};

struct Drone_LZ4;
struct DroneVtbl_LZ4
{
    u8   pad_00[0x20];
    void (*Fn20)(Drone_LZ4* pThis, s32 zero); // +0x20
};
struct Drone_LZ4
{
    DroneVtbl_LZ4* vtbl;
    u8             pad_08[0x1a14];
    s32            m_n1A1C; // +0x1a1c
};

struct DroneInfo_LZ4
{
    u8 pad_00[0x144d];
    u8 m_b144D; // +0x144d
    u8 pad_144e[0x67a];
};

struct Sub778_LZ4;
struct Sub778Vtbl_LZ4
{
    u8   pad_00[0x778];
    void (*Fn778)(Sub778_LZ4* pThis, const char* psz); // +0x778
    void (*Fn780)(Sub778_LZ4* pThis, const char* psz); // +0x780
};
struct Sub778_LZ4
{
    Sub778Vtbl_LZ4* vtbl;
};

struct SubOwner_LZ4
{
    u8          pad_00[0x288];
    Sub778_LZ4* m_pSub; // +0x288
};

struct Node6F4_LZ4
{
    u8            pad_00[0x320];
    SubOwner_LZ4* m_pOwner; // +0x320
    Sub778_LZ4*   m_pSub;   // +0x328
    Node6F4_LZ4*  m_pNext;  // +0x330
};

struct Node6F4C_LZ4;
struct Node6F4CVtbl_LZ4
{
    u8   pad_00[0x140];
    bool (*Match)(Node6F4C_LZ4* pThis); // +0x140
};
struct Node6F4C_LZ4
{
    Node6F4CVtbl_LZ4* vtbl;
    u8                pad_08[0x328];
    Node6F4C_LZ4*     m_pNext; // +0x330
};

struct ConVar_LZ4;
struct ConVarVtbl_LZ4
{
    u8   pad_00[0x80];
    void (*SetInt)(ConVar_LZ4* pThis, s32 v); // +0x80
};
struct ConVar_LZ4
{
    ConVarVtbl_LZ4* vtbl;
    u8              pad_08[0x64];
    s32             m_nVal; // +0x6c
};

struct IEng74C_LZ4;
struct IEng74CVtbl_LZ4
{
    u8          pad_00[0x1d8];
    const char* (*GetLevelName)(IEng74C_LZ4* pThis); // +0x1d8
};
struct IEng74C_LZ4
{
    IEng74CVtbl_LZ4* vtbl;
};

struct Ent617_LZ4;
struct Ent617Vtbl_LZ4
{
    u8   pad_00[0x328];
    void (*OnChange)(Ent617_LZ4* pThis); // +0x328
};
struct Ent617_LZ4
{
    Ent617Vtbl_LZ4* vtbl;
    u8              pad_08[0x3e4];
    u32             m_n3EC; // +0x3ec
    u8              pad_3f0[0xe8];
    s32             m_n4D8; // +0x4d8
    u8              pad_4dc[0x2d0];
    s32             m_n7AC; // +0x7ac
};

struct Node617_LZ4
{
    Ent617_LZ4* m_pEnt;  // +0x00
    u16         m_nPrev; // +0x08
    u16         m_nNext; // +0x0a
    u32         pad_0c;
};

struct List617_LZ4
{
    Node617_LZ4* m_pNodes; // +0x00
    u8           pad_08[0x10];
    u16          m_nHead;  // +0x18
};

struct IMaterial_LZ4;
struct IMaterialVtbl_LZ4
{
    u8   pad_00[0x78];
    void (*DecrementRef)(IMaterial_LZ4* pThis, s32 v); // +0x78
    u8   pad_80[0x70];
    void (*Release)(IMaterial_LZ4* pThis);             // +0xf0
};
struct IMaterial_LZ4
{
    IMaterialVtbl_LZ4* vtbl;
};

struct ModelRend_LZ4
{
    u8             pad_00[0x88];
    IMaterial_LZ4* m_pMat; // +0x88
};

struct Obj609_LZ4;
struct Obj609Vtbl_LZ4
{
    u8   pad_00[0x548];
    void (*Fn548)(Obj609_LZ4* pThis); // +0x548
};
struct Obj609_LZ4
{
    Obj609Vtbl_LZ4* vtbl;
};

struct ViewRendSub_LZ4;
struct ViewRendSubVtbl_LZ4
{
    u8   pad_00[0x68];
    void (*Release)(ViewRendSub_LZ4* pThis); // +0x68
};
struct ViewRendSub_LZ4
{
    ViewRendSubVtbl_LZ4* vtbl;
};

struct ViewRend_LZ4
{
    u8               pad_00[0x1a94a0];
    ViewRendSub_LZ4* m_pSub;   // +0x1a94a0
    u8               m_bOwned; // +0x1a94a8
};

struct ISubSys_LZ4;
struct ISubSysVtbl_LZ4
{
    u8   pad_00[0x08];
    void (*Fn08)(ISubSys_LZ4* pThis); // +0x08
    void (*Fn10)(ISubSys_LZ4* pThis); // +0x10
};
struct ISubSys_LZ4
{
    ISubSysVtbl_LZ4* vtbl;
};

struct Ent5FB_LZ4;
struct Ent5FBVtbl_LZ4
{
    u8   pad_00[0x7a8];
    void (*Fn7A8)(Ent5FB_LZ4* pThis); // +0x7a8
};
struct Ent5FB_LZ4
{
    Ent5FBVtbl_LZ4* vtbl;
};

struct Slot5FB_LZ4
{
    Ent5FB_LZ4* m_pEnt;  // +0x00
    u32         m_nFlag; // +0x08
    u32         pad_0c;
};

struct IEngine5FB_LZ4;
struct IEngine5FBVtbl_LZ4
{
    u8   pad_00[0x508];
    bool (*IsActive)(IEngine5FB_LZ4* pThis); // +0x508
};
struct IEngine5FB_LZ4
{
    IEngine5FBVtbl_LZ4* vtbl;
};

struct PanelVis_LZ4;
struct PanelVisVtbl_LZ4
{
    u8   pad_00[0x130];
    void (*SetVisible)(PanelVis_LZ4* pThis, bool b); // +0x130
};
struct PanelVis_LZ4
{
    PanelVisVtbl_LZ4* vtbl;
};

struct GlobalVecPanel_LZ4
{
    PanelVis_LZ4** m_pMemory; // +0x00
    s64            m_nAlloc;  // +0x08
    s64            m_nGrow;   // +0x10
    s32            m_Size;    // +0x18
};

struct TeamEnt_LZ4
{
    u8  pad_00[0xa14];
    s32 m_nTeamNum; // +0xa14
};

struct GlobalVecTeam_LZ4
{
    TeamEnt_LZ4** m_pMemory; // +0x00
    s64           m_nAlloc;  // +0x08
    s64           m_nGrow;   // +0x10
    s32           m_Size;    // +0x18
};

struct Ent693Sub_LZ4;
struct Ent693SubVtbl_LZ4
{
    u8   pad_00[0x128];
    bool (*Fn128)(Ent693Sub_LZ4* pThis); // +0x128
};
struct Ent693Sub_LZ4
{
    Ent693SubVtbl_LZ4* vtbl;
};

struct Ent693Target_LZ4
{
    u8             pad_00[0x10];
    Ent693Sub_LZ4  m_Sub; // +0x10
};

struct Ent693_LZ4
{
    u8  pad_00[0x108];
    u32 m_h108; // +0x108
    u8  pad_10c[0x324];
    u8  m_b430; // +0x430
};

struct IStringTbl_LZ4;
struct IStringTblVtbl_LZ4
{
    u8  pad_00[0x48];
    s32 (*FindString)(IStringTbl_LZ4* pThis, const char* psz); // +0x48
};
struct IStringTbl_LZ4
{
    IStringTblVtbl_LZ4* vtbl;
};

struct Ent5FA_LZ4
{
    u8  pad_00[0xa20];
    s32 m_nIdx; // +0xa20
};

struct Ent648_LZ4
{
    u8  pad_00[0x1380];
    u32 m_h1380; // +0x1380
};

struct Obj63E_LZ4
{
    u8  pad_00[0x38];
    s32 m_n38; // +0x38
};

struct Ent74F_LZ4
{
    u8  pad_00[0x2f8];
    u32 m_h2F8; // +0x2f8
};

struct Owner74F_LZ4
{
    u8 pad_00[0xa34];
    u8 m_bA34; // +0xa34
};

struct Obj609Base_LZ4
{
    u8  pad_00[0x08];
    u32 m_h609; // +0x08
};

struct EntRefEntry_LZ4
{
    u8  pad_00[0x2c];
    s32 m_n2C; // +0x2c
};

extern "C"
{
    extern MatSys_LZ4*        g_pMatSys_630;
    void DLightBaseDtor_6179B0(void* pThis);

    extern LinkList_LZ4*      g_pLinkList_6E6;
    extern DroneInfo_LZ4*     g_pDroneTable_63E;
    void DronePost_5EBA00(void* pEnt);

    extern Node6F4_LZ4*       g_pNodeHead_6F4;
    extern const char         g_szName_6F4[];
    extern Node6F4C_LZ4*      g_pFindHead_6F4;

    extern EntRefEntry_LZ4    g_Default_74C;
    extern IEng74C_LZ4*       g_pEng_74C;
    extern ConVar_LZ4*        g_pCv_74C;

    extern List617_LZ4        g_List_617;
    extern GlobalVars_LZ4*    g_pGlobals_617;
    extern u8                 g_FlagTable_617[];

    extern void*              g_pMatFlag_728;
    extern u32                g_hTarget_609;
    extern EntHandleEntry_LZ4 g_EntList_LZ4[];

    extern ISubSys_LZ4        g_SubA_5D3;
    extern ISubSys_LZ4        g_SubB_5D3;

    extern s32                g_nMax_5FB;
    extern Slot5FB_LZ4*       g_pSlots_5FB;

    extern IEngine5FB_LZ4*    g_pEng_66D_w8_client_a_leaf_zero4;
    extern void*              g_pObj_66D;
    const char* GetStrA_68DB80(void* pObj, s32 id);
    const char* GetStrB_68DC40(void* pObj, s32 id);
    extern const char         g_szEmpty_66D[];

    extern GlobalVecPanel_LZ4 g_Panels_753;
    extern GlobalVecTeam_LZ4  g_Teams_6CE_w8_client_a_leaf_zero4;

    extern IStringTbl_LZ4*    g_pStrTbl_5FA;
    void Cleanup648_7F1400(void* p);

    extern void*              g_Vt_6D9_0[];
    extern void*              g_Vt_6D9_1[];
    extern void*              g_Vt_6D9_2[];
    extern void*              g_Vt_6D9_3[];
    extern void*              g_Vt_6D9_4[];
    struct Sub6D9_LZ4 { void* vtbl; void (*Remove)(void* pSys, void* pH); };
    extern Sub6D9_LZ4         g_Sys_6D9;
    void EntBaseDtor_616890(void* pThis);
}

extern "C" {

// @decomp va=0x1406300d0 symbol=CDynamicLight_vfunc2_W8 status=cleaned name=C_DynamicLight::vfunc_2 subsys=client_entities
void CDynamicLight_vfunc2_W8(DLight_LZ4* pThis)
{
    g_pMatSys_630->vtbl->RemoveLight(g_pMatSys_630, pThis->m_nKey);
    g_pMatSys_630->vtbl->RemoveLight(g_pMatSys_630, pThis->m_nKey + 3000000);
    DLightBaseDtor_6179B0(pThis);
}

// @decomp va=0x1406d9090 symbol=EntDtor_6D9090 status=cleaned name=sub_1406d9090 subsys=client_entities
void EntDtor_6D9090(u8* pThis)
{
    *reinterpret_cast<void**>(pThis + 0x00) = g_Vt_6D9_0;
    *reinterpret_cast<void**>(pThis + 0x10) = g_Vt_6D9_1;
    *reinterpret_cast<void**>(pThis + 0x18) = g_Vt_6D9_2;
    *reinterpret_cast<void**>(pThis + 0x20) = g_Vt_6D9_3;
    *reinterpret_cast<void**>(pThis + 0x28) = g_Vt_6D9_4;
    void* pH = *reinterpret_cast<void**>(pThis + 0xa80);
    if (pH)
        g_Sys_6D9.Remove(&g_Sys_6D9, pH);
    *reinterpret_cast<void**>(pThis + 0xa80) = nullptr;
    EntBaseDtor_616890(pThis);
}

// @decomp va=0x1406f4d50 symbol=NotifyNodes_6F4D50 status=cleaned name=sub_1406f4d50 subsys=client_entities
void NotifyNodes_6F4D50()
{
    for (Node6F4_LZ4* pCur = g_pNodeHead_6F4; pCur; pCur = pCur->m_pNext)
    {
        pCur->m_pSub->vtbl->Fn778(pCur->m_pSub, g_szName_6F4);
        pCur->m_pOwner->m_pSub->vtbl->Fn780(pCur->m_pOwner->m_pSub, g_szName_6F4);
    }
}

// @decomp va=0x140728a00 symbol=CModelRenderSystem_vfunc6_W8 status=cleaned name=CModelRenderSystem::vfunc_6 subsys=client_entities
void CModelRenderSystem_vfunc6_W8(ModelRend_LZ4* pThis)
{
    if (pThis->m_pMat && g_pMatFlag_728)
    {
        pThis->m_pMat->vtbl->DecrementRef(pThis->m_pMat, -1);
        pThis->m_pMat->vtbl->Release(pThis->m_pMat);
        pThis->m_pMat = nullptr;
    }
}

// @decomp va=0x1405d3f50 symbol=CViewRender_vfunc3_W8 status=cleaned name=CViewRender::vfunc_3 subsys=client_entities
void CViewRender_vfunc3_W8(ViewRend_LZ4* pThis)
{
    if (pThis->m_pSub && g_pMatFlag_728)
    {
        if (!pThis->m_bOwned)
            pThis->m_pSub->vtbl->Release(pThis->m_pSub);
        pThis->m_pSub = nullptr;
    }
    g_SubA_5D3.vtbl->Fn08(&g_SubA_5D3);
    g_SubB_5D3.vtbl->Fn10(&g_SubB_5D3);
}

// @decomp va=0x140753d80 symbol=HideAllPanels_753D80 status=cleaned name=sub_140753d80 subsys=client_entities
void HideAllPanels_753D80()
{
    for (s32 i = g_Panels_753.m_Size - 1; i >= 0; --i)
    {
        PanelVis_LZ4* p = g_Panels_753.m_pMemory[i];
        if (p)
            p->vtbl->SetVisible(p, false);
    }
}

// @decomp va=0x140753dd0 symbol=ShowAllPanels_753DD0 status=cleaned name=sub_140753dd0 subsys=client_entities
void ShowAllPanels_753DD0()
{
    for (s32 i = g_Panels_753.m_Size - 1; i >= 0; --i)
    {
        PanelVis_LZ4* p = g_Panels_753.m_pMemory[i];
        if (p)
            p->vtbl->SetVisible(p, true);
    }
}

// @decomp va=0x1406ce2a0 symbol=FindTeamByNum_6CE2A0 status=cleaned name=sub_1406ce2a0 subsys=client_entities
TeamEnt_LZ4* FindTeamByNum_6CE2A0(s32 teamNum)
{
    for (s32 i = 0; i < g_Teams_6CE_w8_client_a_leaf_zero4.m_Size; ++i)
    {
        if (g_Teams_6CE_w8_client_a_leaf_zero4.m_pMemory[i]->m_nTeamNum == teamNum)
            return g_Teams_6CE_w8_client_a_leaf_zero4.m_pMemory[i];
    }
    return nullptr;
}

// @decomp va=0x1406f4ca0 symbol=FindMatchingNode_6F4CA0 status=cleaned name=sub_1406f4ca0 subsys=client_entities
Node6F4C_LZ4* FindMatchingNode_6F4CA0()
{
    for (Node6F4C_LZ4* pCur = g_pFindHead_6F4; pCur; pCur = pCur->m_pNext)
    {
        if (pCur->vtbl->Match(pCur))
            return pCur;
    }
    return nullptr;
}

// @decomp va=0x1405fa180 symbol=LookupStringIdx_5FA180 status=cleaned name=sub_1405fa180 subsys=client_entities
void LookupStringIdx_5FA180(Ent5FA_LZ4* pThis, const char* psz)
{
    pThis->m_nIdx = -1;
    if (psz && psz[0])
    {
        s32 idx = g_pStrTbl_5FA->vtbl->FindString(g_pStrTbl_5FA, psz);
        if (idx != 0xffff)
            pThis->m_nIdx = idx;
    }
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity, HUD, view render, and beam utility methods
// ---------------------------------------------------------------------------

struct EntHandleEntry_LZ5
{
    void* m_pEnt;
    s32   m_Serial;
    u8    pad[0x14];
};

struct ConVar_LZ5
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct IFlag67A_LZ5;
struct IFlag67AVtbl_LZ5
{
    u8   pad_00[0x68];
    bool (*Fn68)(IFlag67A_LZ5* pThis); // +0x68
};
struct IFlag67A_LZ5
{
    IFlag67AVtbl_LZ5* vtbl;
};

struct Player67A_LZ5
{
    u8 pad_00[0x741];
    u8 m_b741; // +0x741
    u8 pad_742[0x02];
    u8 m_b744; // +0x744
};

struct Desc716_LZ5
{
    u8          pad_00[0x1e8];
    const char* m_pszName; // +0x1e8
    u8          pad_1f0[0x10];
    void*       m_pPtr;    // +0x200
};

struct Obj716_LZ5
{
    u8           pad_00[0x98];
    Desc716_LZ5* m_pDesc; // +0x98
};

struct Ent61E_LZ5;
struct Ent61EVtbl_LZ5
{
    u8  pad_00[0x2c0];
    s32 (*GetId)(Ent61E_LZ5* pThis); // +0x2c0
};
struct Ent61E_LZ5
{
    Ent61EVtbl_LZ5* vtbl;
};

struct EffectMgr_LZ5;
struct EffectMgrVtbl_LZ5
{
    u8    pad_00[0x50];
    void* (*Find)(EffectMgr_LZ5* pThis, s32 id); // +0x50
};
struct EffectMgr_LZ5
{
    EffectMgrVtbl_LZ5* vtbl;
};

struct TEObj_LZ5
{
    u8  pad_00[0x18];
    u8  m_Data[0xa0]; // +0x18
    s32 m_nId;        // +0xb8
};

struct IEng5CD_LZ5;
struct IEng5CDVtbl_LZ5
{
    u8   pad_00[0x2d8];
    bool (*Fn2D8)(IEng5CD_LZ5* pThis); // +0x2d8
    u8   pad_2e0[0x738];
    void (*FnA18)(IEng5CD_LZ5* pThis, void* pA, s32 b); // +0xa18
};
struct IEng5CD_LZ5
{
    IEng5CDVtbl_LZ5* vtbl;
};

struct ClientMode5CD_LZ5;
struct ClientMode5CDVtbl_LZ5
{
    u8   pad_00[0x30];
    void (*Fn30)(ClientMode5CD_LZ5* pThis, void* p); // +0x30
    u8   pad_38[0x110];
    void (*Fn148)(ClientMode5CD_LZ5* pThis, void* p); // +0x148
};
struct ClientMode5CD_LZ5
{
    ClientMode5CDVtbl_LZ5* vtbl;
    u8                     pad_08[0x24];
    u8                     m_b2C; // +0x2c
};

struct Mod61A_LZ5;
struct Mod61AVtbl_LZ5
{
    u8    pad_00[0x58];
    void* (*GetModel)(Mod61A_LZ5* pThis); // +0x58
};
struct Mod61A_LZ5
{
    Mod61AVtbl_LZ5* vtbl;
};

struct IModelCheck_LZ5;
struct IModelCheckVtbl_LZ5
{
    u8   pad_00[0x80];
    bool (*IsSpecial)(IModelCheck_LZ5* pThis, void* pModel); // +0x80
    u8   pad_88[0x48];
    bool (*FnD0)(IModelCheck_LZ5* pThis, void* pModel);      // +0xd0
};
struct IModelCheck_LZ5
{
    IModelCheckVtbl_LZ5* vtbl;
};

struct Ent61A3_LZ5
{
    u8    pad_00[0x48];
    void* m_pModel; // +0x48
    u8    pad_50[0x401];
    u8    m_b451;   // +0x451
};

struct Obj73A_LZ5;
struct Obj73AVtbl_LZ5
{
    u8          pad_00[0x08];
    Obj73A_LZ5* (*GetInner)(Obj73A_LZ5* pThis); // +0x08
    u8          pad_10[0x20];
    void*       (*Fn30)(Obj73A_LZ5* pThis);     // +0x30
};
struct Obj73A_LZ5
{
    Obj73AVtbl_LZ5* vtbl;
};

struct Target73A_LZ5;
struct Target73AVtbl_LZ5
{
    u8   pad_00[0x30];
    void (*Apply)(Target73A_LZ5* pThis, void* pArg); // +0x30
};
struct Target73A_LZ5
{
    Target73AVtbl_LZ5* vtbl;
};

struct SSEMgr_LZ5;
struct SSEMgrVtbl_LZ5
{
    u8    pad_00[0x10];
    void* (*Find)(SSEMgr_LZ5* pThis, const char* psz); // +0x10
    void  (*Fn18)(SSEMgr_LZ5* pThis, void* pFx, void* pArg); // +0x18
    u8    pad_20[0x08];
    void  (*Fn28)(SSEMgr_LZ5* pThis, void* pFx); // +0x28
    u8    pad_30[0x08];
    void  (*Fn38)(SSEMgr_LZ5* pThis, void* pFx); // +0x38
};
struct SSEMgr_LZ5
{
    SSEMgrVtbl_LZ5* vtbl;
};

struct Ent71B_LZ5;
struct Ent71BVtbl_LZ5
{
    u8   pad_00[0x550];
    u8*  (*GetSub)(Ent71B_LZ5* pThis); // +0x550
};
struct Ent71B_LZ5
{
    Ent71BVtbl_LZ5* vtbl;
};

struct Prop739_LZ5;
struct Prop739Vtbl_LZ5
{
    u8   pad_00[0x820];
    void (*Break)(Prop739_LZ5* pThis); // +0x820
};
struct Prop739_LZ5
{
    Prop739Vtbl_LZ5* vtbl;
    u8               pad_08[0x3d8];
    s32              m_nHealth;  // +0x3e0
    u8               pad_3e4[0x370];
    u8               m_bCanBrk;  // +0x754
    u8               pad_755[0x03];
    u32              m_nMode;    // +0x758
};

struct Ent622_LZ5
{
    u8  pad_00[0x451];
    u8  m_b451; // +0x451
    u8  pad_452[0x2f0];
    u16 m_w742; // +0x742
};

struct Ent674_LZ5;
struct Ent674Vtbl_LZ5
{
    u8   pad_00[0x4b8];
    bool (*IsAlive)(Ent674_LZ5* pThis); // +0x4b8
};
struct Ent674_LZ5
{
    Ent674Vtbl_LZ5* vtbl;
    u8              pad_08[0x3a8a];
    u8              m_b3A92; // +0x3a92
};

struct Team6CE_LZ5
{
    u8  pad_00[0xa00];
    s32 m_nA00; // +0xa00
    s32 m_nA04; // +0xa04
    u8  pad_a08[0x0c];
    s32 m_nTeam; // +0xa14
    s32* m_pIds; // +0xa18
    u8  pad_a20[0x10];
    s32 m_nCount; // +0xa30
};

struct TeamStat_LZ5
{
    s32 m_nA;
    s32 m_nB;
    u8  pad[0x10];
};

struct Ent624_LZ5
{
    u8  pad_00[0x741];
    u8  m_b741; // +0x741
    u16 m_w742; // +0x742
};

struct EntListEntry_LZ5;
struct EntListEntryVtbl_LZ5
{
    u8   pad_00[0x18];
    void (*Fn18)(EntListEntry_LZ5* pThis); // +0x18
    u8   pad_20[0x08];
    void (*Fn28)(EntListEntry_LZ5* pThis); // +0x28
};
struct EntListEntry_LZ5
{
    EntListEntryVtbl_LZ5* vtbl;
};

struct IEntList_LZ5;
struct IEntListVtbl_LZ5
{
    u8                pad_00[0x18];
    EntListEntry_LZ5* (*Find)(IEntList_LZ5* pThis, const s32* pIdx); // +0x18
};
struct IEntList_LZ5
{
    IEntListVtbl_LZ5* vtbl;
};

struct Ent5DD_LZ5
{
    u8  pad_00[0x1a34];
    s32 m_n1A34; // +0x1a34
};

struct WeaponData5DD_LZ5
{
    u8  pad_00[0xf8c];
    s32 m_nType; // +0xf8c
    u8  pad_f90[0xb38];
};

struct StatObj6E7_LZ5
{
    u8  pad_00[0x58];
    u16 m_w58; // +0x58
};

struct IStatSys6E7_LZ5;
struct IStatSys6E7Vtbl_LZ5
{
    u8               pad_00[0x30];
    StatObj6E7_LZ5*  (*Get)(IStatSys6E7_LZ5* pThis, s32 idx); // +0x30
};
struct IStatSys6E7_LZ5
{
    IStatSys6E7Vtbl_LZ5* vtbl;
};

struct Obj6EE_LZ5
{
    u8    pad_00[0x448];
    void* m_p448; // +0x448
};

struct InitNode716_LZ5
{
    u8              pad_00[0x18];
    InitNode716_LZ5* m_pNext; // +0x18
    u8              pad_20[0x40];
    u8              m_bInit;  // +0x60
    u8              pad_61[0x07];
    void            (*m_pfnInit)(InitNode716_LZ5* pThis); // +0x68
};

struct Obj5C1_LZ5
{
    u8  pad_00[0xa24];
    s32 m_nA24; // +0xa24
    s32 m_nA28; // +0xa28
};

struct Vec3_LZ5
{
    float x, y, z;
};

struct Ent625_LZ5
{
    u8    pad_00[0x41c];
    float m_x; // +0x41c
    float m_y; // +0x420
    float m_z; // +0x424
    u8    pad_428[0x3d4];
    u8    m_b7FC; // +0x7fc
};

struct RopeMgr_LZ5
{
    u8  pad_00[0x08];
    u8* m_pArr; // +0x08
    u8  pad_10[0x10];
    s32 m_nCount; // +0x20
};

struct IPanelOwner_LZ5;
struct IPanelOwnerVtbl_LZ5
{
    void* (*GetPanel)(IPanelOwner_LZ5* pThis); // +0x00
};
struct IPanelOwner_LZ5
{
    IPanelOwnerVtbl_LZ5* vtbl;
};

struct Ent769_LZ5
{
    u8  pad_00[0x08];
    s32 m_nIdx; // +0x08
};

struct Eng682_LZ5;
struct Eng682Vtbl_LZ5
{
    u8   pad_00[0x138];
    void (*Fn138)(Eng682_LZ5* pThis, s32 zero, s32 id); // +0x138
    void (*Fn140)(Eng682_LZ5* pThis, s32 zero, s32 id); // +0x140
};
struct Eng682_LZ5
{
    Eng682Vtbl_LZ5* vtbl;
};

struct Obj682_LZ5
{
    u8  pad_00[0x38];
    s32 m_n38; // +0x38
};

struct Beam19_LZ5
{
    u8      pad_00[0x10];
    Vec3_LZ5 m_mins; // +0x10
    Vec3_LZ5 m_maxs; // +0x1c
};

struct Label749_LZ5;
struct Label749Vtbl_LZ5
{
    u8   pad_00[0x218];
    void (*SetColor)(Label749_LZ5* pThis, u32 rgba); // +0x218
};
struct Label749_LZ5
{
    Label749Vtbl_LZ5* vtbl;
};

struct Slot71C_LZ5
{
    u8* m_pPtr; // +0x00
    u8  pad_08[0x20];
};

extern "C"
{
    extern const char         g_szEmpty_716[];
    extern const char         g_szDefault_716[];
    void Call61E_82D9C0(s32 a, s32 b);
    extern IFlag67A_LZ5*      g_pFlag_67A;
    extern EffectMgr_LZ5*     g_pEffMgr_6D1;
    void HandleTE_6D18B0(void* pEff, void* pData);
    extern ConVar_LZ5*        g_pCv_5CD;
    extern IEng5CD_LZ5*       g_pEng_5CD;
    extern IModelCheck_LZ5*   g_pModChk_61A;
    extern IModelCheck_LZ5*   g_pModChk_61A3;
    extern u32                g_h5C3;
    extern EntHandleEntry_LZ5 g_EntList_LZ5[];
    extern u8                 g_LeafFlags_622[];
    extern u8                 g_TeamHas_6CE[];
    extern TeamStat_LZ5       g_TeamStats_6CE[];
    void ErrorMsg_8DDB70(const char* psz, ...);
    extern const char         g_szErr_624[];
    extern u8                 g_EntFlag_624[];
    s32 GetSubVal_67B870(void* pSub);
    extern WeaponData5DD_LZ5* g_pWeaponTbl_5DD;
    extern IStatSys6E7_LZ5*   g_pStatSys_6E7;
    extern const char         g_szErr6EE_A[];
    extern const char         g_szErr6EE_B[];
    void Handle6EE_6EE190(void* pObj);
    extern Obj5C1_LZ5*        g_pObj_5C1;
    extern IPanelOwner_LZ5*   g_pPanelOwner_5CC;
    void Handle769_432000(void* pDst, void* pA, void* pB);
    extern void*              g_pVpA_5CE;
    extern void*              g_pVpB_5CE;
    extern const char         g_szErr682_A[];
    extern const char         g_szErr682_B[];
    extern Eng682_LZ5*        g_pEng_682;
    extern Slot71C_LZ5        g_Slots_71C[];
    void Handle71C_71C970(void* unused, u32 id);
}

extern "C" {

// @decomp va=0x14061e390 symbol=CombineEntIds_61E390 status=cleaned name=sub_14061e390 subsys=client_entities
void CombineEntIds_61E390(Ent61E_LZ5* pA, Ent61E_LZ5* pB)
{
    s32 idB = pB->vtbl->GetId(pB);
    s32 idA = pA->vtbl->GetId(pA);
    Call61E_82D9C0(idA, idB);
}

// @decomp va=0x1406d1bc0 symbol=CTEEffectDispatch_vfunc9_W8 status=cleaned name=C_TEEffectDispatch::vfunc_9 subsys=client_entities
void CTEEffectDispatch_vfunc9_W8(TEObj_LZ5* pThis)
{
    void* pEff = g_pEffMgr_6D1->vtbl->Find(g_pEffMgr_6D1, pThis->m_nId);
    if (pEff)
        HandleTE_6D18B0(pEff, pThis->m_Data);
}

// @decomp va=0x1405cd670 symbol=ClientModeFullscreen_vfunc33_W8 status=cleaned name=ClientModeFullscreen::vfunc_33 subsys=client_entities
bool ClientModeFullscreen_vfunc33_W8(const ClientMode5CD_LZ5* pThis)
{
    if (pThis->m_b2C)
        return false;
    if (!g_pCv_5CD->m_nVal)
        return false;
    return !g_pEng_5CD->vtbl->Fn2D8(g_pEng_5CD);
}

// @decomp va=0x14073a810 symbol=ApplyInnerObj_73A810 status=cleaned name=shared_vfunc_73a810 subsys=client_entities
void ApplyInnerObj_73A810(Target73A_LZ5* pThis, Obj73A_LZ5* pSrc)
{
    if (!pSrc)
        return;
    Obj73A_LZ5* pInner = pSrc->vtbl->GetInner(pSrc);
    void* pArg = pInner->vtbl->Fn30(pInner);
    if (pArg)
        pThis->vtbl->Apply(pThis, pArg);
}

// @decomp va=0x140744bb0 symbol=CScreenSpaceEffectManager_vfunc4_W8 status=cleaned name=CScreenSpaceEffectManager::vfunc_4 subsys=client_entities
void CScreenSpaceEffectManager_vfunc4_W8(SSEMgr_LZ5* pThis, const char* pszName, void* pArg)
{
    void* pFx = pThis->vtbl->Find(pThis, pszName);
    if (pFx)
        pThis->vtbl->Fn18(pThis, pFx, pArg);
}

// @decomp va=0x14071bcf0 symbol=GetSubArrayVal_71BCF0 status=cleaned name=sub_14071bcf0 subsys=client_entities
s32 GetSubArrayVal_71BCF0(Ent71B_LZ5* pThis, s32 idx)
{
    if (pThis)
    {
        u8* pSub = pThis->vtbl->GetSub(pThis);
        if (pSub && static_cast<u32>(idx) < 8u)
            return reinterpret_cast<s32*>(pSub + 0x1ec8)[idx];
    }
    return 0;
}

// @decomp va=0x140624ce0 symbol=MarkEntDirty_624CE0 status=cleaned name=sub_140624ce0 subsys=client_entities
void MarkEntDirty_624CE0(Ent624_LZ5* pThis)
{
    if (!pThis->m_b741)
    {
        ErrorMsg_8DDB70(g_szErr_624);
        return;
    }
    reinterpret_cast<u32*>(g_EntFlag_624)[static_cast<u64>(pThis->m_w742) * 4] |= 0x8000000u;
}

// @decomp va=0x1406ce270 symbol=CTeam_vfunc228_W8 status=cleaned name=C_Team::vfunc_228 subsys=client_entities
bool CTeam_vfunc228_W8(const Team6CE_LZ5* pThis, s32 id)
{
    for (s32 i = 0; i < pThis->m_nCount; ++i)
    {
        if (pThis->m_pIds[i] == id)
            return true;
    }
    return false;
}

// @decomp va=0x14071bcc0 symbol=GetSubVal_71BCC0 status=cleaned name=sub_14071bcc0 subsys=client_entities
s32 GetSubVal_71BCC0(Ent71B_LZ5* pThis)
{
    if (pThis)
    {
        u8* pSub = pThis->vtbl->GetSub(pThis);
        if (pSub)
            return GetSubVal_67B870(pSub);
    }
    return -1;
}

// @decomp va=0x140772cf0 symbol=GetSubVal_772CF0 status=cleaned name=sub_140772cf0 subsys=client_entities
s32 GetSubVal_772CF0(Ent71B_LZ5* pThis)
{
    if (pThis)
    {
        u8* pSub = pThis->vtbl->GetSub(pThis);
        if (pSub)
            return GetSubVal_67B870(pSub);
    }
    return -1;
}

// @decomp va=0x1405dd860 symbol=CheckWeaponType_5DD860 status=cleaned name=shared_vfunc_5dd860 subsys=client_entities
bool CheckWeaponType_5DD860(const Ent5DD_LZ5* pThis)
{
    return ((1 << g_pWeaponTbl_5DD[pThis->m_n1A34].m_nType) & 0x18001) != 0;
}

// @decomp va=0x1406e7e30 symbol=GetStatWord_6E7E30 status=cleaned name=sub_1406e7e30 subsys=client_entities
u16 GetStatWord_6E7E30(s16 idx)
{
    StatObj6E7_LZ5* pObj = g_pStatSys_6E7->vtbl->Get(g_pStatSys_6E7, idx);
    if (pObj)
        return pObj->m_w58;
    return 0x43;
}

// @decomp va=0x140744c10 symbol=CScreenSpaceEffectManager_vfunc6_W8 status=cleaned name=CScreenSpaceEffectManager::vfunc_6 subsys=client_entities
void CScreenSpaceEffectManager_vfunc6_W8(SSEMgr_LZ5* pThis, const char* pszName)
{
    void* pFx = pThis->vtbl->Find(pThis, pszName);
    if (pFx)
        pThis->vtbl->Fn28(pThis, pFx);
}

// @decomp va=0x140744c60 symbol=CScreenSpaceEffectManager_vfunc8_W8 status=cleaned name=CScreenSpaceEffectManager::vfunc_8 subsys=client_entities
void CScreenSpaceEffectManager_vfunc8_W8(SSEMgr_LZ5* pThis, const char* pszName)
{
    void* pFx = pThis->vtbl->Find(pThis, pszName);
    if (pFx)
        pThis->vtbl->Fn38(pThis, pFx);
}

// @decomp va=0x1406ee520 symbol=CheckAndHandle_6EE520 status=cleaned name=sub_1406ee520 subsys=client_entities
void CheckAndHandle_6EE520(Obj6EE_LZ5* pObj)
{
    if (!pObj)
    {
        ErrorMsg_8DDB70(g_szErr6EE_A);
        return;
    }
    if (!pObj->m_p448)
    {
        ErrorMsg_8DDB70(g_szErr6EE_B);
        return;
    }
    Handle6EE_6EE190(pObj);
}

// @decomp va=0x1405c1f60 symbol=CHLClient_vfunc107_W8 status=cleaned name=CHLClient::vfunc_107 subsys=client_entities
void CHLClient_vfunc107_W8(void* unused, s32* pA, s32* pB)
{
    Obj5C1_LZ5* p = g_pObj_5C1;
    *pA = 0x3f800000;
    *pB = 0x3f800000;
    if (p)
    {
        *pA = p->m_nA24;
        *pB = p->m_nA28;
    }
}

// @decomp va=0x140625ee0 symbol=GetInterpPos_625EE0 status=cleaned name=shared_vfunc_625ee0 subsys=client_entities
void GetInterpPos_625EE0(const Ent625_LZ5* pThis, Vec3_LZ5* pOut)
{
    pOut->x = pThis->m_x;
    pOut->y = pThis->m_y;
    pOut->z = pThis->m_z;
    if (!pThis->m_b7FC)
        pOut->z = 0.0f;
}

// @decomp va=0x1407690c0 symbol=CViewRender_vfunc21_W8 status=cleaned name=CViewRender::vfunc_21 subsys=client_entities
void CViewRender_vfunc21_W8(u8* pThis, Ent769_LZ5* pEnt, void* pA, void* pB)
{
    *reinterpret_cast<s32*>(pThis + 0x1a9300) = pEnt ? pEnt->m_nIdx : -1;
    Handle769_432000(pThis + 0x1a9304, pA, pB);
}

// @decomp va=0x1406825c0 symbol=CallEngA_6825C0 status=cleaned name=sub_1406825c0 subsys=client_entities
void CallEngA_6825C0(void* unused, const Obj682_LZ5* pObj)
{
    if (!pObj)
    {
        ErrorMsg_8DDB70(g_szErr682_A);
        return;
    }
    g_pEng_682->vtbl->Fn138(g_pEng_682, 0, pObj->m_n38);
}

// @decomp va=0x140682600 symbol=CallEngB_682600 status=cleaned name=sub_140682600 subsys=client_entities
void CallEngB_682600(void* unused, const Obj682_LZ5* pObj)
{
    if (!pObj)
    {
        ErrorMsg_8DDB70(g_szErr682_B);
        return;
    }
    g_pEng_682->vtbl->Fn140(g_pEng_682, 0, pObj->m_n38);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity, view render, prediction, and team helpers
// ---------------------------------------------------------------------------

struct EntHandleEntry_LZ6
{
    void* m_pEnt;
    s32   m_Serial;
    u8    pad[0x14];
};

struct ConVar_LZ6
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct Vec3_LZ6
{
    float x, y, z;
};

struct IEng105_LZ6;
struct IEng105Vtbl_LZ6
{
    u8   pad_00[0xd0];
    void (*FnD0)(IEng105_LZ6* pThis, u16 idx); // +0xd0
};
struct IEng105_LZ6
{
    IEng105Vtbl_LZ6* vtbl;
};

struct StrObj645_LZ6
{
    u8          pad_00[0x04];
    s32         m_nLen; // +0x04
    u8          pad_08[0x410];
    const char* m_pStr; // +0x418
};

struct Ent738_LZ6
{
    u8  pad_00[0x718];
    void (*m_pfn)(void* pThis); // +0x718
    s32 m_nOffset; // +0x720
};

struct Ent5DD9_LZ6
{
    u8 pad_00[0x19e9];
    u8 m_b19E9; // +0x19e9
};

struct Ent625F_LZ6
{
    u8  pad_00[0xa20];
    s32 m_nA20; // +0xa20
};

struct Part736_LZ6
{
    u8  pad_00[0xa8];
    u16 m_wA8;  // +0xa8
    u8  pad_aa[0x16];
    u32 m_nC0;  // +0xc0
    u8  pad_c4[0x88];
    u32 m_n14C; // +0x14c
    s32 m_n150; // +0x150
};

struct Ent5F4_LZ6
{
    u8 pad_00[0x452];
    u8 m_b452; // +0x452
    u8 pad_453[0xb9d];
    u8 m_bFF0; // +0xff0
};

struct Team6CE_LZ6
{
    u8   pad_00[0xa18];
    s32* m_pIds; // +0xa18
};

struct EntNode6CE_LZ6;
struct EntNode6CEVtbl_LZ6
{
    u8    pad_00[0x30];
    void* (*GetEnt)(EntNode6CE_LZ6* pThis); // +0x30
};
struct EntNode6CE_LZ6
{
    EntNode6CEVtbl_LZ6* vtbl;
};

struct Ent6CEPtr_LZ6;
struct Ent6CEPtrVtbl_LZ6
{
    u8   pad_00[0x410];
    void (*Fn410)(Ent6CEPtr_LZ6* pThis); // +0x410
};
struct Ent6CEPtr_LZ6
{
    Ent6CEPtrVtbl_LZ6* vtbl;
};

struct Ent61C_LZ6
{
    u8    pad_00[0x48];
    void* m_pModel; // +0x48
};

struct IModelInfo61C_LZ6;
struct IModelInfo61CVtbl_LZ6
{
    u8          pad_00[0x18];
    const char* (*GetName)(IModelInfo61C_LZ6* pThis, void* pModel); // +0x18
    u8          pad_20[0x40];
    s32         (*GetType)(IModelInfo61C_LZ6* pThis, void* pModel); // +0x60
};
struct IModelInfo61C_LZ6
{
    IModelInfo61CVtbl_LZ6* vtbl;
};

struct Ent678_LZ6;
struct Ent678Vtbl_LZ6
{
    u8   pad_00[0x4b8];
    bool (*IsAlive)(Ent678_LZ6* pThis); // +0x4b8
};
struct Ent678_LZ6
{
    Ent678Vtbl_LZ6* vtbl;
    u8              pad_08[0x986];
    u8              m_b98e; // +0x98e
    u8              pad_98f[0x3103];
    u8              m_b3A92; // +0x3a92
};

struct Obj678_LZ6
{
    u8  pad_00[0x20];
    s32 m_n20; // +0x20
};

struct Obj5C3_LZ6
{
    u8  pad_00[0x38];
    s32 m_n38; // +0x38
};

struct Ent66D_LZ6
{
    u8  pad_00[0x38];
    s32 m_n38; // +0x38
    u8  pad_3c[0x2f90];
    s32 m_n2FCC; // +0x2fcc
    u8  pad_2fd0[0xac3];
    u8  m_b3A93; // +0x3a93
};

struct IEng66D_LZ6;
struct IEng66DVtbl_LZ6
{
    u8   pad_00[0x7f8];
    bool (*Fn7F8)(IEng66D_LZ6* pThis); // +0x7f8
};
struct IEng66D_LZ6
{
    IEng66DVtbl_LZ6* vtbl;
};

struct Ent6E0_LZ6
{
    u8  pad_00[0x1304];
    u32 m_h1304; // +0x1304
};

struct Ent71B_LZ6
{
    u8      pad_00[0x2188];
    Vec3_LZ6 m_vec2188; // +0x2188
};

struct Node623_LZ6
{
    u8           pad_00[0x3e0];
    s32          m_n3E0; // +0x3e0
    u8           pad_3e4[0x594];
    Node623_LZ6* m_pPrev; // +0x978
    Node623_LZ6* m_pNext; // +0x980
    s32          m_n988; // +0x988
    u8           pad_98c;
    u8           m_b98d; // +0x98d
};

struct Ent63B_LZ6
{
    u8  pad_00[0x118];
    u32 m_h118; // +0x118
    u8  pad_11c[0x634];
    u8  m_b750; // +0x750
};

struct IEntList5D6_LZ6;
struct IEntList5D6Vtbl_LZ6
{
    u8               pad_00[0x18];
    void*            (*Find)(IEntList5D6_LZ6* pThis, const s32* pIdx); // +0x18
};
struct IEntList5D6_LZ6
{
    IEntList5D6Vtbl_LZ6* vtbl;
};

struct EntWrap5D6_LZ6;
struct EntWrap5D6Vtbl_LZ6
{
    u8   pad_00[0x18];
    u16  (*GetHandle)(EntWrap5D6_LZ6* pThis); // +0x18
    u8   pad_20[0x18];
    EntWrap5D6_LZ6* (*GetSub)(EntWrap5D6_LZ6* pThis); // +0x38
};
struct EntWrap5D6_LZ6
{
    EntWrap5D6Vtbl_LZ6* vtbl;
};

struct EntOwner5FA_LZ6;
struct EntOwner5FAVtbl_LZ6
{
    u8       pad_00[0x4b8];
    bool     (*IsActive)(EntOwner5FA_LZ6* pThis); // +0x4b8
    u8       pad_4c0[0x178];
    Vec3_LZ6* (*GetMins)(EntOwner5FA_LZ6* pThis, Vec3_LZ6* pTmp); // +0x638
    u8       pad_640[0x08];
    Vec3_LZ6* (*GetMaxs)(EntOwner5FA_LZ6* pThis, Vec3_LZ6* pTmp); // +0x648
};
struct EntOwner5FA_LZ6
{
    EntOwner5FAVtbl_LZ6* vtbl;
};

struct Ent5FA_LZ6
{
    u8  pad_00[0x118];
    u32 m_h118; // +0x118
};

struct IStr77F_LZ6;
struct IStr77FVtbl_LZ6
{
    u8   pad_00[0x80];
    u16  (*FindIdx)(IStr77F_LZ6* pThis); // +0x80
    u8   pad_88[0x20];
    void (*SetStr)(IStr77F_LZ6* pThis, s32 idx, const char* psz); // +0xa8
};
struct IStr77F_LZ6
{
    IStr77FVtbl_LZ6* vtbl;
};

struct Player772_LZ6
{
    u8    pad_00[0x2220];
    void* m_p2220; // +0x2220
    u8    pad_2228[0x186b];
    u8    m_b3A93; // +0x3a93
};

struct Ent772_LZ6;
struct Ent772Vtbl_LZ6
{
    u8             pad_00[0x550];
    Player772_LZ6* (*GetPlayer)(Ent772_LZ6* pThis); // +0x550
};
struct Ent772_LZ6
{
    Ent772Vtbl_LZ6* vtbl;
};

struct ISurf772_LZ6;
struct ISurf772Vtbl_LZ6
{
    u8   pad_00[0x338];
    void (*PlaySound)(ISurf772_LZ6* pThis, const char* psz); // +0x338
};
struct ISurf772_LZ6
{
    ISurf772Vtbl_LZ6* vtbl;
};

struct IEng772_LZ6;
struct IEng772Vtbl_LZ6
{
    u8   pad_00[0xc48];
    void (*FnC48)(IEng772_LZ6* pThis, void* pArg); // +0xc48
};
struct IEng772_LZ6
{
    IEng772Vtbl_LZ6* vtbl;
};

struct IShadowSys_LZ6;
struct IShadowSysVtbl_LZ6
{
    u8   pad_00[0x280];
    void (*Fn280)(IShadowSys_LZ6* pThis, void* pCallback); // +0x280
};
struct IShadowSys_LZ6
{
    IShadowSysVtbl_LZ6* vtbl;
};

struct GlobalVecPtr_LZ6
{
    void** m_pMemory; // +0x00
    s64    m_nAlloc;  // +0x08
    s64    m_nGrow;   // +0x10
    s32    m_Size;    // +0x18
};

struct IEntMat_LZ6;
struct IEntMatVtbl_LZ6
{
    u8   pad_00[0x18];
    void (*Fn18)(IEntMat_LZ6* pThis); // +0x18
};
struct IEntMat_LZ6
{
    IEntMatVtbl_LZ6* vtbl;
};

extern "C"
{
    extern u16                g_IdxMap_5C1[];
    extern IEng105_LZ6        g_Eng_5C1;
    extern u8                 g_BaseStr_71C[];
    extern u8                 g_Target_71C[];
    void Handle71C_7A1D70(void* pDst, const char* pSrc);
    extern GlobalVecPtr_LZ6   g_List_5C3;
    extern IShadowSys_LZ6*    g_pShadowSys_5CF;
    void Callback_5CF4F0();
    void Handle645_645470(const char* psz);
    extern const char         g_szEmpty_645[];
    void Handle5DD_602850(void* pThis, s32 a, s32 b, s32 c);
    extern ConVar_LZ6*        g_pCv_625;
    extern EntHandleEntry_LZ6 g_EntList_LZ6[];
    extern IModelInfo61C_LZ6* g_pModInfo_61C;
    void Handle678_66CFF0(void* pEnt);
    extern u32                g_h5C3_LZ6;
    extern EntNode6CE_LZ6*    g_pNode_66D;
    extern IEng66D_LZ6*       g_pEng_66D_w8_client_a_leaf_zero6;
    extern u32                g_hPlayer_6E0;
    extern u32                g_hView_71B;
    extern ConVar_LZ6*        g_pCv_71B;
    extern Node623_LZ6*       g_pHead_623;
    extern u32                g_hArr_674[1];
    extern u32                g_Off_682_1;
    extern u32                g_Off_682_2;
    extern u32                g_Off_682_3;
    extern u32                g_Off_682_4;
    extern IEntList5D6_LZ6    g_EntList_5D6;
    void Handle5D6_5D6B40(void* pThis, u16 h);
    extern ConVar_LZ6*        g_pCv_772;
    extern ISurf772_LZ6*      g_pSurf_772;
    extern IEng772_LZ6*       g_pEng_772;
    extern const char         g_szDeny_772[];
    extern const char         g_szOk_772[];
    void Handle5FA_619ED0(void* pThis, Vec3_LZ6* pMins, Vec3_LZ6* pMaxs);
    extern IStr77F_LZ6*       g_pStr_77F;
    extern const char         g_szErr77F_A[];
    extern const char         g_szErr77F_B[];
    void ErrorMsg_8DDB70(const char* psz, ...);
}

extern "C" {

// @decomp va=0x1405c1f20 symbol=CHLClient_vfunc105_W8 status=cleaned name=CHLClient::vfunc_105 subsys=client_entities
void CHLClient_vfunc105_W8(void* unused, s32 idx)
{
    g_Eng_5C1.vtbl->FnD0(&g_Eng_5C1, g_IdxMap_5C1[idx]);
}

// @decomp va=0x1405d4710 symbol=CViewRender_vfunc14_W8 status=cleaned name=CViewRender::vfunc_14 subsys=client_entities
u8* CViewRender_vfunc14_W8(u8* pThis, s32 idx)
{
    if (idx == -1)
        return pThis + 0x10;
    return pThis + 0x10 + static_cast<s64>(idx) * 0x180;
}

// @decomp va=0x1405cf670 symbol=CClientShadowMgr_vfunc21_W8 status=cleaned name=CClientShadowMgr::vfunc_21 subsys=client_entities
void CClientShadowMgr_vfunc21_W8()
{
    if (g_pShadowSys_5CF)
        g_pShadowSys_5CF->vtbl->Fn280(g_pShadowSys_5CF, reinterpret_cast<void*>(Callback_5CF4F0));
}

// @decomp va=0x140625f10 symbol=CheckMode_625F10 status=cleaned name=shared_vfunc_625f10 subsys=client_entities
bool CheckMode_625F10(const Ent625F_LZ6* pThis)
{
    if (g_pCv_625->m_nVal && pThis->m_nA20 == 1)
        return true;
    return false;
}

// @decomp va=0x1406787a0 symbol=ReadAndNotify_6787A0 status=cleaned name=sub_1406787a0 subsys=client_entities
void ReadAndNotify_6787A0(const Obj678_LZ6* pSrc, Ent678_LZ6* pEnt, s32* pOut)
{
    *pOut = pSrc->m_n20;
    if (pEnt && pEnt->vtbl->IsAlive(pEnt) && pEnt->m_b3A92)
    {
        pEnt->m_b98e = 1;
        Handle678_66CFF0(pEnt);
    }
}

// @decomp va=0x140682f70 symbol=GetFieldByType_682F70 status=cleaned name=sub_140682f70 subsys=client_entities
void* GetFieldByType_682F70(u8* pBase, u8 kind)
{
    switch (kind)
    {
    case 1: return *reinterpret_cast<void**>(pBase + g_Off_682_1);
    case 2: return *reinterpret_cast<void**>(pBase + g_Off_682_2);
    case 3: return *reinterpret_cast<void**>(pBase + g_Off_682_3);
    case 4: return *reinterpret_cast<void**>(pBase + g_Off_682_4);
    default: return const_cast<char*>(g_szEmpty_645);
    }
}

// @decomp va=0x1406e99d0 symbol=GetSubSlot_6E99D0 status=cleaned name=sub_1406e99d0 subsys=client_entities
u8* GetSubSlot_6E99D0(s32 kind, u8* pBase, s32 idx)
{
    switch (kind)
    {
    case 3: return pBase + 0x298;
    case 4: return pBase + 0x350;
    case 5: return pBase + 0x408;
    case 6: return pBase + 0x4c0;
    default: return pBase + 0x128 + static_cast<s64>(idx) * 0xb8;
    }
}

// @decomp va=0x14077fe30 symbol=SetIndexedStr_77FE30 status=cleaned name=sub_14077fe30 subsys=client_entities
void SetIndexedStr_77FE30(u32 idx, const char* psz)
{
    if (idx > 9u)
    {
        ErrorMsg_8DDB70(g_szErr77F_A, idx, 9);
        return;
    }
    if (g_pStr_77F->vtbl->FindIdx(g_pStr_77F) == 0xffff)
    {
        ErrorMsg_8DDB70(g_szErr77F_B, psz);
        return;
    }
    g_pStr_77F->vtbl->SetStr(g_pStr_77F, static_cast<s32>(idx), psz);
}

// @decomp va=0x14071c390 symbol=CopyStr_71C390 status=cleaned name=sub_14071c390 subsys=client_entities
void CopyStr_71C390(const char* const* ppSrc)
{
    const char* pSrc = *ppSrc;
    if (static_cast<u64>(pSrc - reinterpret_cast<const char*>(g_BaseStr_71C)) >= 0x1a)
        Handle71C_7A1D70(g_Target_71C, pSrc);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client HUD panel, entity, and effect dispatch routines
// ---------------------------------------------------------------------------

struct IKeyValues_LZ7;
struct IKeyValuesVtbl_LZ7
{
    u8  pad_00[0x18];
    s32 (*GetInt)(IKeyValues_LZ7* pThis, const char* pszKey, s32 defVal); // +0x18
};
struct IKeyValues_LZ7
{
    IKeyValuesVtbl_LZ7* vtbl;
};

struct IPanelBase_LZ7;
struct IPanelBaseVtbl_LZ7
{
    u8* (*GetVPanel)(IPanelBase_LZ7* pThis); // +0x00
    u8  pad_08[0x208];
    void (*Fn210)(IPanelBase_LZ7* pThis, s32 v); // +0x210
    u8  pad_218[0x580];
    void (*Fn798)(IPanelBase_LZ7* pThis, s32 v); // +0x798
    u8  pad_7a0[0x50];
    void (*Fn7F0)(IPanelBase_LZ7* pThis, s32 v); // +0x7f0
};
struct IPanelBase_LZ7
{
    IPanelBaseVtbl_LZ7* vtbl;
};

struct ISurf_LZ7;
struct ISurfVtbl_LZ7
{
    u8   pad_00[0x1a8];
    void (*GetScreenSize)(ISurf_LZ7* pThis, s32* pW, s32* pH); // +0x1a8
};
struct ISurf_LZ7
{
    ISurfVtbl_LZ7* vtbl;
};

struct ILocalize_LZ7;
struct ILocalizeVtbl_LZ7
{
    u8  pad_00[0x520];
    u16 (*Fn520)(ILocalize_LZ7* pThis); // +0x520
};
struct ILocalize_LZ7
{
    ILocalizeVtbl_LZ7* vtbl;
};

struct IVGuiPanel_LZ7;
struct IVGuiPanelVtbl_LZ7
{
    u8   pad_00[0x10];
    void (*SetPos)(IVGuiPanel_LZ7* pThis, u8* vp, s32 x, s32 y);  // +0x10
    u8   pad_18[0x40];
    void (*SetSize)(IVGuiPanel_LZ7* pThis, u8* vp, s32 w, s32 h); // +0x58
    void (*GetSize)(IVGuiPanel_LZ7* pThis, u8* vp, s32* pW, s32* pH); // +0x60
};
struct IVGuiPanel_LZ7
{
    IVGuiPanelVtbl_LZ7* vtbl;
};

struct IShadowSys_LZ7;
struct IShadowSysVtbl_LZ7
{
    u8   pad_00[0xa0];
    void (*FnA0)(IShadowSys_LZ7* pThis, void* pArg); // +0xa0
};
struct IShadowSys_LZ7
{
    IShadowSysVtbl_LZ7* vtbl;
};

struct HudChatSub_LZ7
{
    u8  pad_00[0x2d8];
    s32 m_n2D8; // +0x2d8
    u8  pad_2dc[0x34];
    s32 m_n310; // +0x310
};

struct HudChat_LZ7 : IPanelBase_LZ7
{
    u8              pad_08[0x3c0];
    HudChatSub_LZ7* m_pSub; // +0x3c8
};

struct HudMenu_LZ7
{
    u8  pad_00[0x2e8];
    s32 m_n2E8; // +0x2e8
    u32 pad_2ec;
    u64 m_q2F0; // +0x2f0
    u8  m_b2F8; // +0x2f8
    u8  pad_2f9[0x03];
    s32 m_n2FC; // +0x2fc
    u32 pad_300;
    s32 m_n304; // +0x304
    u32 pad_308;
    u8  m_b30C; // +0x30c
};

struct HudTrain_LZ7
{
    u8  pad_00[0x2cc];
    s32 m_n2CC; // +0x2cc
};

struct CenterLabel_LZ7 : IPanelBase_LZ7
{
    u8  pad_08[0x314];
    s32 m_n31C; // +0x31c
};

struct DebugOv_LZ7 : IPanelBase_LZ7
{
    u8  pad_08[0x270];
    s32 m_n278; // +0x278
    u16 m_w27C; // +0x27c
};

struct MsgChars_LZ7 : IPanelBase_LZ7
{
    u8  pad_08[0x270];
    s32 m_n278; // +0x278
};

struct Vec3_LZ7
{
    float x, y, z;
};

struct Ent61A_LZ7
{
    u8      pad_00[0x140];
    Vec3_LZ7 m_vec140; // +0x140
};

struct VGuiScr_LZ7
{
    u8  pad_00[0x9f8];
    s32 m_n9F8; // +0x9f8
    u8  pad_9fc[0x1c];
    s32 m_nA18; // +0xa18
    u32 pad_a1c;
    s32 m_nA20; // +0xa20
    s32 m_nA24; // +0xa24
};

struct Ent619_LZ7
{
    u8  pad_00[0x31c];
    u32 m_n31C; // +0x31c
};

struct IClientRet_LZ7;
struct IClientRetVtbl_LZ7
{
    void (*Fn00)(IClientRet_LZ7* pThis, void* pArg); // +0x00
};
struct IClientRet_LZ7
{
    IClientRetVtbl_LZ7* vtbl;
};

struct PlayerSub_LZ7
{
    u8    pad_00[0x2220];
    void* m_p2220; // +0x2220
};

struct Ent624_LZ7
{
    u8  pad_00[0x440];
    u8  m_b440; // +0x440
    u8  pad_441[0x300];
    u8  m_b741; // +0x741
    u16 m_w742; // +0x742
};

struct Ent5DD_LZ7
{
    u8  pad_00[0x8cc];
    u16 m_w8CC; // +0x8cc (adj -0x18 -> +0x8e4)
    u8  pad_8ce[0x406];
    u8  m_b12D4; // +0x12d4
};

struct CMSub_LZ7;
struct CMSubVtbl_LZ7
{
    u8   pad_00[0x170];
    s32  (*Fn170)(CMSub_LZ7* pThis); // +0x170
    u8   pad_178[0x720];
    CMSub_LZ7* (*GetSub)(CMSub_LZ7* pThis); // +0x898
};
struct CMSub_LZ7
{
    CMSubVtbl_LZ7* vtbl;
};

struct CM5CD_LZ7
{
    u8         pad_00[0x10];
    CMSub_LZ7* m_pSub; // +0x10
    s32        m_n18;  // +0x18
};

struct ISch5CD_LZ7;
struct ISch5CDVtbl_LZ7
{
    u8  pad_00[0xd0];
    s32 (*GetInt)(ISch5CD_LZ7* pThis); // +0xd0
};
struct ISch5CD_LZ7
{
    ISch5CDVtbl_LZ7* vtbl;
};

extern "C"
{
    void PanelApply_4C98C0(void* pThis, void* pKv);
    void LabelApply_4ACC20(void* pThis, void* pKv);
    void ChatApply_4DAC80(void* pThis);
    void LabelPost_749080(void* pThis);
    void DrawCorners_74D740(u32 col, s32 w, s32 h);
    extern ISurf_LZ7*       g_pSurf_LZ7;
    extern ILocalize_LZ7*   g_pLoc_LZ7;
    extern IVGuiPanel_LZ7*  g_pVGui_LZ7;
    extern const char       g_szKey_749[];
    extern const char       g_szKey_74E[];
    extern const char       g_szKey_7491[];

    void ComputeBounds_620060(void* pThis);
    void HudReg_8ACA20(void* pThis, const char* pszName, void* pFn);
    extern const char       g_szMenu_724[];
    extern const char       g_szTrain_747[];
    void MenuHandler_724060();
    void TrainHandler_747D90();
    extern u8               g_bMenuFlag_724;

    void Sub69A_1055BF0(void* pA, void* pB, void* pC, s32 d, void* pE, void* pF);
    void Sprintf_47CBE0(char* pBuf, s32 sz, const char* pszFmt, void* pArg);
    extern const char       g_szFmt_66D[];
    extern char             g_Buf_66D[0x20];

    void VGuiBase_61AAE0(void* pThis);
    void ComputeWorldBounds_619ED0(void* pThis, Vec3_LZ7* pMins, Vec3_LZ7* pMaxs);
    void AttachCall_5EEBC0(void* pThis, Vec3_LZ7* pOut, s32 a, void* pB, void* pC);
    bool ReadBool_88B590(void* pA, void* pB, u8* pOut);
    bool ReadInt_88B460(void* pA, void* pB, s32* pOut);
    void EntFnA_89E300(void* pThis, s32 a, s32 b);
    void EntFnB_621D70(void* pThis);
    void EntFnC_618670(void* pThis, bool b);
    IClientRet_LZ7* GetObj_7071C0();
    void EntFnD_61F810(void* pThis);
    void ImpSound_6CAD00(void* pThis);
    void LightBase_6179B0(void* pThis);
    void RopeFnA_61B960(void* pThis);
    void RopeFnB_8865C0(void* pThis);

    extern IShadowSys_LZ7*  g_pShadow_639;
    void BreakSurf_61A800(void* pThis, void* pA, s32 b, void* pC);

    void CMCall_487680(void* pObj, s32 a, const char* psz);
    extern const char       g_szCM_5CD[];
    extern s32              g_nVal_5CD;
    extern ISch5CD_LZ7*     g_pSch_5CD;

    void EntFnE_61E8E0(void* pThis);
    extern volatile s32     g_nIdx_5DD;
    extern void*            g_Pool_5DD[];

    void ErrorMsg_8DDB70(const char* psz, ...);
    extern const char       g_szErr624_A[];
    extern const char       g_szErr624_B[];
    void LeafNotify_5C8440(void* pThis, u16 h, bool b);
    extern u8               g_LeafFlags_624[];
}

extern "C" {

// @decomp va=0x140749180 symbol=CCenterStringLabel_vfunc94_W8 status=cleaned name=CCenterStringLabel::vfunc_94 subsys=client_entities
void CCenterStringLabel_vfunc94_W8(CenterLabel_LZ7* pThis, IKeyValues_LZ7* pKv)
{
    LabelApply_4ACC20(pThis, pKv);
    s32 v = pKv->vtbl->GetInt(pKv, g_szKey_7491, 0);
    pThis->m_n31C = v;
    pThis->vtbl->Fn7F0(pThis, v);
    LabelPost_749080(pThis);
}

// @decomp va=0x1406f29f0 symbol=CHudChatHistory_vfunc94_W8 status=cleaned name=CHudChatHistory::vfunc_94 subsys=client_entities
void CHudChatHistory_vfunc94_W8(HudChat_LZ7* pThis)
{
    ChatApply_4DAC80(pThis);
    pThis->vtbl->Fn798(pThis, pThis->m_pSub->m_n2D8);
    pThis->vtbl->Fn210(pThis, pThis->m_pSub->m_n310);
}

// @decomp va=0x14066d620 symbol=FormatName_66D620 status=cleaned name=sub_14066d620 subsys=client_entities
char* FormatName_66D620(const PlayerSub_LZ7* pSub)
{
    Sprintf_47CBE0(g_Buf_66D, 0x20, g_szFmt_66D, pSub->m_p2220);
    return g_Buf_66D;
}

// @decomp va=0x1406e2bc0 symbol=CVGuiScreen_vfunc8_W8 status=cleaned name=C_VGuiScreen::vfunc_8 subsys=client_entities
void CVGuiScreen_vfunc8_W8(VGuiScr_LZ7* pThis)
{
    VGuiBase_61AAE0(pThis);
    pThis->m_nA20 = pThis->m_n9F8;
    pThis->m_nA24 = pThis->m_nA18;
}

// @decomp va=0x140747fc0 symbol=CHudTrain_vfunc2_W8 status=cleaned name=CHudTrain::vfunc_2 subsys=client_entities
void CHudTrain_vfunc2_W8(HudTrain_LZ7* pThis)
{
    HudReg_8ACA20(pThis, g_szTrain_747, reinterpret_cast<void*>(TrainHandler_747D90));
    pThis->m_n2CC = 0;
}

// @decomp va=0x140619f40 symbol=GetMins_619F40 status=cleaned name=shared_vfunc_619f40 subsys=client_entities
Vec3_LZ7* GetMins_619F40(u8* pThis)
{
    Vec3_LZ7* pMins = reinterpret_cast<Vec3_LZ7*>(pThis + 0x38c);
    Vec3_LZ7* pMaxs = reinterpret_cast<Vec3_LZ7*>(pThis + 0x398);
    ComputeWorldBounds_619ED0(pThis - 0x10, pMins, pMaxs);
    return pMins;
}

// @decomp va=0x140619f70 symbol=GetMaxs_619F70 status=cleaned name=shared_vfunc_619f70 subsys=client_entities
Vec3_LZ7* GetMaxs_619F70(u8* pThis)
{
    Vec3_LZ7* pMaxs = reinterpret_cast<Vec3_LZ7*>(pThis + 0x398);
    Vec3_LZ7* pMins = reinterpret_cast<Vec3_LZ7*>(pThis + 0x38c);
    ComputeWorldBounds_619ED0(pThis - 0x10, pMins, pMaxs);
    return pMaxs;
}

// @decomp va=0x1405eeca0 symbol=AttachFwd_5EECA0 status=cleaned name=shared_vfunc_5eeca0 subsys=client_entities
void AttachFwd_5EECA0(u8* pThis, s32 a, void* pB, void* pC)
{
    AttachCall_5EEBC0(pThis - 0x10, reinterpret_cast<Vec3_LZ7*>(pThis + 0x1088), a, pB, pC);
}

// @decomp va=0x14071be40 symbol=ReadBoolOrZero_71BE40 status=cleaned name=sub_14071be40 subsys=client_entities
u8 ReadBoolOrZero_71BE40(void* pA, void* pB)
{
    u8 val;
    if (ReadBool_88B590(pA, pB, &val))
        return val;
    return 0;
}

// @decomp va=0x140619e30 symbol=SetEntFlag8000_619E30 status=cleaned name=sub_140619e30 subsys=client_entities
void SetEntFlag8000_619E30(Ent619_LZ7* pThis)
{
    EntFnC_618670(pThis, true);
    pThis->m_n31C |= 0x8000u;
}

// @decomp va=0x1405c0ef0 symbol=CHLClient_vfunc79_W8 status=cleaned name=CHLClient::vfunc_79 subsys=client_entities
void CHLClient_vfunc79_W8(void* unused, void* pArg)
{
    IClientRet_LZ7* pObj = GetObj_7071C0();
    pObj->vtbl->Fn00(pObj, pArg);
}

// @decomp va=0x140619fa0 symbol=GetSub870_619FA0 status=cleaned name=shared_vfunc_619fa0 subsys=client_entities
u8* GetSub870_619FA0(u8* pThis)
{
    u8* pBase = pThis - 0x10;
    EntFnD_61F810(pBase);
    return pBase + 0x870;
}

// @decomp va=0x1406caa30 symbol=CImportantOnEntSound_vfunc2_W8 status=cleaned name=C_ImportantOnEntSound::vfunc_2 subsys=client_entities
void CImportantOnEntSound_vfunc2_W8(u8* pThis)
{
    ImpSound_6CAD00(pThis - 0x18);
    LightBase_6179B0(pThis);
}

// @decomp va=0x14071bc40 symbol=ReadIntOrZero_71BC40 status=cleaned name=sub_14071bc40 subsys=client_entities
s32 ReadIntOrZero_71BC40(void* pA, void* pB)
{
    s32 val;
    if (ReadInt_88B460(pA, pB, &val))
        return val;
    return 0;
}

// @decomp va=0x1406c3960 symbol=CRopeKeyframe_vfunc9_W8 status=cleaned name=C_RopeKeyframe::vfunc_9 subsys=client_entities
void CRopeKeyframe_vfunc9_W8(u8* pThis)
{
    RopeFnA_61B960(pThis);
    RopeFnB_8865C0(pThis - 0x18);
}

// @decomp va=0x140639950 symbol=CBreakableSurface_vfunc12_W8 status=cleaned name=C_BreakableSurface::vfunc_12 subsys=client_entities
s32 CBreakableSurface_vfunc12_W8(u8* pThis, void* pA, s32 b, void* pC)
{
    if (pThis[0xa38])
    {
        void* pArg = (pThis - 0x10) ? (pThis + 0x9f0) : nullptr;
        g_pShadow_639->vtbl->FnA0(g_pShadow_639, pArg);
    }
    BreakSurf_61A800(pThis, pA, b, pC);
    g_pShadow_639->vtbl->FnA0(g_pShadow_639, nullptr);
    return 0;
}

// @decomp va=0x140624c50 symbol=MarkLeaf2000000_624C50 status=cleaned name=sub_140624c50 subsys=client_entities
void MarkLeaf2000000_624C50(Ent624_LZ7* pThis)
{
    if (!pThis->m_b741)
    {
        ErrorMsg_8DDB70(g_szErr624_A);
        return;
    }
    pThis->m_b440 = 1;
    LeafNotify_5C8440(pThis, pThis->m_w742, true);
    reinterpret_cast<u32*>(g_LeafFlags_624)[static_cast<u64>(pThis->m_w742) * 4] |= 0x2000000u;
}

// @decomp va=0x140624d40 symbol=MarkLeaf10000000_624D40 status=cleaned name=sub_140624d40 subsys=client_entities
void MarkLeaf10000000_624D40(Ent624_LZ7* pThis)
{
    if (!pThis->m_b741)
    {
        ErrorMsg_8DDB70(g_szErr624_B);
        return;
    }
    pThis->m_b440 = 1;
    LeafNotify_5C8440(pThis, pThis->m_w742, true);
    reinterpret_cast<u32*>(g_LeafFlags_624)[static_cast<u64>(pThis->m_w742) * 4] |= 0x10000000u;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity constructors, vfunc hooks, and helpers
// ---------------------------------------------------------------------------

struct ItemPair_LZ10
{
    void* m_pPtr;
    s32   m_nPad;
    u32   m_nFlags;
};

struct ItemVal_LZ10
{
    union { void* p; u8 b; u32 d; } m_Val;
    s32 m_nPad;
    u32 m_nFlags;
};

struct Vec2_LZ10 { float x, y; };

struct ISys772_LZ10;
struct ISys772Vtbl_LZ10
{
    u8   pad_00[0x258];
    void (*Fn258)(ISys772_LZ10* pThis, const Vec2_LZ10* pVec); // +0x258
};
struct ISys772_LZ10
{
    ISys772Vtbl_LZ10* vtbl;
};

struct Ent61E_LZ10
{
    u8  pad_00[0x08];
    u32 m_n08; // +0x08
};

struct Ent617_LZ10
{
    u8    pad_00[0x742];
    u16   m_w742; // +0x742
    u8    pad_744[0xc0];
    float m_fl804; // +0x804
};

struct ShadowSlot_LZ10
{
    s32 m_nNext;
    u8  pad_04[0x8024];
};

struct ShadowMgr_LZ10
{
    s32             m_nFreeHead;   // +0x00
    s32             m_nCount;      // +0x04
    s32             m_nSlotSize;   // +0x08
    s32             m_nCap;        // +0x0c
    ShadowSlot_LZ10* m_pSlots;     // +0x10
    s32             m_n18;         // +0x18
    u8              pad_1c[0x04];
    ShadowSlot_LZ10 m_Slots[16];   // +0x20
};

struct EntBaseVtbls_LZ10
{
    void* vtbl0; // +0x00
    u8    pad_08[0x08];
    void* vtbl1; // +0x10
    void* vtbl2; // +0x18
    void* vtbl3; // +0x20
    void* vtbl4; // +0x28
};

struct Ent642_LZ10 : EntBaseVtbls_LZ10
{
    u8  pad_30[0x712];
    u16 m_w742;   // +0x742
    u8  pad_744[0x2d2];
    u16 m_wA16;   // +0xa16
    u8  pad_a18[0x40];
    u64 m_qA58;   // +0xa58
    u64 m_qA60;   // +0xa60
    s32 m_nA68;   // +0xa68
    u64 m_qA6C;   // +0xa6c
    u64 m_qA74;   // +0xa74
    s32 m_nA7C;   // +0xa7c
    u64 m_qA80;   // +0xa80
    u64 m_qA88;   // +0xa88
    s32 m_nA90;   // +0xa90
    u8  pad_a94[0x08];
    s32 m_nA9C;   // +0xa9c
    u64 m_qAA0;   // +0xaa0
    u64 m_qAA8;   // +0xaa8
    u64 m_qAB0;   // +0xab0
    u64 m_qAB8;   // +0xab8
};

struct Ent5E1_LZ10 : EntBaseVtbls_LZ10
{
    u8  pad_30[0x712];
    u16 m_w742;   // +0x742
    u8  pad_744[0x2bc];
    s32 m_nA00;   // +0xa00
    u8  m_bA04;   // +0xa04
    u8  pad_a05[0x03];
    u64 m_qA08;   // +0xa08
    u8  pad_a10[0x14];
    u8  m_bA24;   // +0xa24
    u8  pad_a25[0x03];
    s32 m_nA28;   // +0xa28
    u8  pad_a2c[0x04];
    u64 m_qA30;   // +0xa30
    u64 m_qA38;   // +0xa38
    u64 m_qA40;   // +0xa40
    s32 m_nA48;   // +0xa48
    u8  pad_a4c[0x04];
    u64 m_qA50;   // +0xa50
};

struct Ent6C8_LZ10 : EntBaseVtbls_LZ10
{
    u8  pad_30[0x712];
    u16 m_w742;   // +0x742
    u8  pad_744[0x2bc];
    u64 m_qA00;   // +0xa00
    u8  pad_a08[0x90];
    u64 m_qA98;   // +0xa98
    u64 m_qAA0;   // +0xaa0
    u8  pad_aa8[0x24];
    u64 m_qACC;   // +0xacc
    s32 m_nAD4;   // +0xad4
    u64 m_qAD8;   // +0xad8
    u8  pad_ae0[0x80];
    s32 m_nB60;   // +0xb60
    u8  pad_b64[0x04];
    u64 m_qB68;   // +0xb68
    u16 m_wB70;   // +0xb70
    u8  m_bB72;   // +0xb72
};

struct Ent6E6_LZ10 : EntBaseVtbls_LZ10
{
    u8  pad_30[0x9d0];
    s32 m_nA00;          // +0xa00
    u8  pad_a04[0x400];
    u64 m_Slots[16][8];  // +0xe04
};

struct Ent638A_LZ10 : EntBaseVtbls_LZ10
{
    u8    pad_30[0x712];
    u16   m_w742;  // +0x742
    u8    pad_744[0x2bc];
    u8    m_bA00;  // +0xa00
    u8    pad_a01[0x27];
    float m_flA28; // +0xa28
    u8    pad_a2c[0x38];
    s32   m_nA64;  // +0xa64
};

struct Ent638B_LZ10 : EntBaseVtbls_LZ10
{
    u8  pad_30[0x712];
    u16 m_w742; // +0x742
    u8  pad_744[0x2bc];
    u64 m_qA00; // +0xa00
    u64 m_qA08; // +0xa08
    u64 m_qA10; // +0xa10
};

struct ColorObj_LZ10;
struct ColorObjVtbl_LZ10
{
    u8   pad_00[0x28];
    void (*SetColor)(ColorObj_LZ10* pThis, u32 rgba); // +0x28
};
struct ColorObj_LZ10
{
    ColorObjVtbl_LZ10* vtbl;
};

struct BitmapPanel_LZ10;
struct BitmapPanelVtbl_LZ10
{
    void* (*GetTex)(BitmapPanel_LZ10* pThis); // +0x00
};
struct BitmapPanel_LZ10
{
    BitmapPanelVtbl_LZ10* vtbl;
    u8             pad_08[0x270];
    ColorObj_LZ10* m_pImage; // +0x278
    u8             m_r;      // +0x280
    u8             pad_281[3];
    u8             m_g;      // +0x284
    u8             pad_285[3];
    u8             m_b;      // +0x288
    u8             pad_289[3];
    u8             m_a;      // +0x28c
};

struct Mgr5D6_LZ10;
struct Mgr5D6Vtbl_LZ10
{
    u8   pad_00[0x40];
    void (*Fn40)(Mgr5D6_LZ10* pThis, void* pBuf); // +0x40
};
struct Mgr5D6_LZ10
{
    Mgr5D6Vtbl_LZ10* vtbl;
};

struct Node71C_LZ10
{
    u32 m_nId;    // +0x00
    u16 m_wRefs;  // +0x04
    u8  m_bState; // +0x06
};

struct GlobalBits71C_LZ10
{
    u8  pad_00[0x2ec20];
    s64 m_BitsA[4]; // +0x2ec20
    s64 m_BitsB[4]; // +0x2ec40
};

struct Ent715_LZ10
{
    void* vtbl0; // +0x00
    u8    pad_08[0x08];
    void* vtbl1; // +0x10
    u16   m_w18; // +0x18
};

struct Sys749_LZ10;
struct Sys749Vtbl_LZ10
{
    u8   pad_00[0x638];
    bool (*Check)(Sys749_LZ10* pThis); // +0x638
};
struct Sys749_LZ10
{
    Sys749Vtbl_LZ10* vtbl;
};

struct Label749_LZ10;
struct Label749Vtbl_LZ10
{
    u8   pad_00[0x130];
    void (*SetVisible)(Label749_LZ10* pThis, bool bVis); // +0x130
};
struct Label749_LZ10
{
    Label749Vtbl_LZ10* vtbl;
    u8                 pad_08[0x318];
    float              m_fl320; // +0x320
};

struct GlobalVars_LZ10
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct UtlVecPtr_LZ10
{
    void** m_pMemory;          // +0x00
    s64    m_nAllocationCount; // +0x08
    s64    m_nGrowSize;        // +0x10
    s32    m_Size;             // +0x18
};

struct Particle736_LZ10
{
    void* vtbl;   // +0x00
    u8    pad_08[0x144];
    s32   m_n14C; // +0x14c
};

extern "C"
{
    extern void* g_pCtx_709;
    void Dispatch_1055BF0(void* pCtx, void* pA, void* pItems, s32 count, void* pB, void* pC);

    extern u64 g_VecData_6EA;
    extern u32 g_VecZ_6EA;
    void EmitMsg_7F9D20(void* pA, void* pB, s32 n, void* pC, void* pArgs, void* pNull, s32 a, s32 b, u8 c);

    extern ISys772_LZ10 g_Sys_772;
    extern u8 g_Obj_61E[];
    void Call61E_5D6990(void* pObj, s32* pIdx, float flVal);
    extern float g_Arr_617[];

    extern u8 g_bShadowInit_5CF;
    extern ShadowMgr_LZ10 g_ShadowMgr_5CF;

    void EntBaseCtor_6161B0(void* pThis);
    void UnlinkHandle_5C8870(void* pThis, u16 h);
    void ReleaseHandle_5C8910(void* pThis, u16 h);

    #define DECL_VTBLS_LZ10(tag) \
        extern void* g_Vt_##tag##_0[]; \
        extern void* g_Vt_##tag##_1[]; \
        extern void* g_Vt_##tag##_2[]; \
        extern void* g_Vt_##tag##_3[]; \
        extern void* g_Vt_##tag##_4[]

    DECL_VTBLS_LZ10(642);
    DECL_VTBLS_LZ10(5E1);
    DECL_VTBLS_LZ10(6C8);
    DECL_VTBLS_LZ10(6E6);
    DECL_VTBLS_LZ10(638A);
    DECL_VTBLS_LZ10(638B);

    void SetImageTex_748860(void* pImg, void* pTex, float a, float b);

    void Build5D5_5D5DC0(void* pEntry, void* pOut);
    void Fill74D_74D610(s32 idx, void* pA, void* pB, void* pC, void* pD);

    extern const char g_szKey_6D9[];
    extern const char g_szFmt_6D9[];
    s32  Q_stricmp_466D30(const char* a, const char* b);
    void ParseField_47CBE0(void* pBuf, s64 arg, const char* pFmt, void* pOut);
    bool BaseKv_7D65C0(void* pThis, const char* pKey, void* pVal, s32 n);

    extern const char g_szKey_643[];
    extern const char g_szFmt_643[];
    s32  StrCmp_11C3A50(const char* a, const char* b);
    void ScanFmt_1DBD60(void* pBuf, const char* pFmt, void* pOut);
    bool BaseKv_7D59C0(void* pThis, const char* pKey, void* pVal);

    bool ProxyInit_6E7910(void* pThis, void* pMat, void* pKV);
    bool BindFloat_6E74C0(void* pField, void* pMat, void* pKV, const char* pName, bool bReq, float flDef);
    extern const char g_szKey_707[];

    extern GlobalBits71C_LZ10 g_Bits_71C;
    extern u8 g_List_71C[];
    void FreeNode_436450(void* pList, u32 id);

    extern void* g_Vt_715_0[];
    extern void* g_Vt_715_1[];
    extern void* g_Vt_715B_0[];
    extern void* g_Vt_715B_1[];

    extern Sys749_LZ10* g_pSys_749;
    extern GlobalVars_LZ10* g_pGlobals_749;

    void UtlMemPtr_Grow_6B65D0(UtlVecPtr_LZ10* pVec, s64 delta);

    extern void* g_Vt_736_0[];
    extern void* g_Vt_736B_0[];
    void PartSubDtor_72CA20(void* pSub);
    void Free_117FCF0(void* pMem, size_t sz);
}

#define SET_VTBLS_LZ10(p, tag) \
    (p)->vtbl0 = g_Vt_##tag##_0; \
    (p)->vtbl1 = g_Vt_##tag##_1; \
    (p)->vtbl2 = g_Vt_##tag##_2; \
    (p)->vtbl3 = g_Vt_##tag##_3; \
    (p)->vtbl4 = g_Vt_##tag##_4

extern "C" {

// @decomp va=0x14069b050 symbol=Dispatch2_69B050 status=cleaned name=sub_14069b050 subsys=client_entities
void Dispatch2_69B050(void* pA, void* pB, void* unused2, void* unused3, void* pC, void* p1, u32 n2)
{
    ItemVal_LZ10 items[2];
    items[0].m_Val.p = p1;
    items[0].m_nFlags = 0x230000u;
    items[1].m_Val.p = nullptr;
    items[1].m_Val.d = n2;
    items[1].m_nFlags = 0x50000u;
    Dispatch_1055BF0(pA, pB, items, 2, pC, nullptr);
}

// @decomp va=0x1407729f0 symbol=SetVec2_7729F0 status=cleaned name=sub_1407729f0 subsys=client_entities
void SetVec2_7729F0(float x, float y)
{
    Vec2_LZ10 v;
    v.x = x;
    v.y = y;
    g_Sys_772.vtbl->Fn258(&g_Sys_772, &v);
}

// @decomp va=0x14061e4a0 symbol=Call61E_61E4A0 status=cleaned name=shared_vfunc_61e4a0 subsys=client_entities
void Call61E_61E4A0(Ent61E_LZ10* pThis, float flVal)
{
    s32 idx = pThis->m_n08;
    Call61E_5D6990(g_Obj_61E, &idx, flVal);
}

// @decomp va=0x140617ae0 symbol=SetArrVal_617AE0 status=cleaned name=sub_140617ae0 subsys=client_entities
void SetArrVal_617AE0(Ent617_LZ10* pThis, float flVal)
{
    pThis->m_fl804 = flVal;
    g_Arr_617[static_cast<u64>(pThis->m_w742) * 4] = flVal;
}

// @decomp va=0x1405cf500 symbol=CClientShadowMgr_vfunc1_W8 status=cleaned name=CClientShadowMgr::vfunc_1 subsys=client_entities
bool CClientShadowMgr_vfunc1_W8()
{
    if (!g_bShadowInit_5CF)
    {
        memset(&g_ShadowMgr_5CF, 0, 0x802a8);
        g_ShadowMgr_5CF.m_nFreeHead = 0;
        g_ShadowMgr_5CF.m_nCount = 15;
        g_ShadowMgr_5CF.m_pSlots = g_ShadowMgr_5CF.m_Slots;
        g_ShadowMgr_5CF.m_n18 = 0;
        g_ShadowMgr_5CF.m_nSlotSize = 0x8028;
        g_ShadowMgr_5CF.m_nCap = 16;
        for (s32 i = 0; i < 16; ++i)
            g_ShadowMgr_5CF.m_Slots[i].m_nNext = i + 1;
        g_bShadowInit_5CF = 1;
    }
    return true;
}

// @decomp va=0x1406439c0 symbol=CParticleSystem_vfunc29_W8 status=cleaned name=C_ParticleSystem::vfunc_29 subsys=client_entities
bool CParticleSystem_vfunc29_W8(u8* pThis, const char* pKey, void* pVal)
{
    if (StrCmp_11C3A50(pKey, g_szKey_643) == 0)
    {
        *reinterpret_cast<s32*>(pThis + 0xa18) = 0;
        ScanFmt_1DBD60(pVal, g_szFmt_643, pThis + 0xa18);
        return true;
    }
    return BaseKv_7D59C0(pThis, pKey, pVal);
}

// @decomp va=0x140707010 symbol=CProxyIsNPC_vfunc0_W8 status=cleaned name=CProxyIsNPC::vfunc_0 subsys=client_entities
bool CProxyIsNPC_vfunc0_W8(u8* pThis, void* pMat, void* pKV)
{
    if (!ProxyInit_6E7910(pThis, pMat, pKV))
        return false;
    return BindFloat_6E74C0(pThis + 0x20, pMat, pKV, g_szKey_707, true, 1.0f) != false ? true : false;
}

// @decomp va=0x1407493a0 symbol=CCenterStringLabel_vfunc33_W8 status=cleaned name=CCenterStringLabel::vfunc_33 subsys=client_entities
void CCenterStringLabel_vfunc33_W8(Label749_LZ10* pThis)
{
    bool bVis;
    if (g_pSys_749->vtbl->Check(g_pSys_749))
        bVis = false;
    else
        bVis = g_pGlobals_749->curtime < pThis->m_fl320;
    pThis->vtbl->SetVisible(pThis, bVis);
}

// @decomp va=0x1406986f0 symbol=UtlVecPtr_AddToTail_6986F0 status=cleaned name=sub_1406986f0 subsys=client_entities
s32 UtlVecPtr_AddToTail_6986F0(UtlVecPtr_LZ10* pVec, void* const* ppSrc)
{
    s32 elem = pVec->m_Size;
    s64 need = static_cast<s64>(elem + 1) - pVec->m_nAllocationCount;
    if (need > 0)
        UtlMemPtr_Grow_6B65D0(pVec, need);
    pVec->m_Size++;
    pVec->m_pMemory[elem] = *ppSrc;
    return elem;
}

// @decomp va=0x140736a80 symbol=CLegacyParticleEffect_vfunc0_W8 status=cleaned name=CLegacyParticleEffect::vfunc_0 subsys=client_entities
void* CLegacyParticleEffect_vfunc0_W8(Particle736_LZ10* pThis, u32 flags)
{
    pThis->vtbl = g_Vt_736_0;
    pThis->m_n14C = 0;
    PartSubDtor_72CA20(reinterpret_cast<u8*>(pThis) + 0x10);
    pThis->vtbl = g_Vt_736B_0;
    if (flags & 1)
        Free_117FCF0(pThis, 0x158);
    return pThis;
}

} // extern "C"

#undef DECL_VTBLS_LZ10
#undef SET_VTBLS_LZ10

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity, HUD, proxy, and vfunc dispatch routines
// ---------------------------------------------------------------------------

struct SimpleEmitter_LZ11
{
    void* vtbl;
    u8    pad_08[0x144];
    s32   m_n14C; // +0x14c
};

struct IMatSys759_LZ11;
struct IMatSys759Vtbl_LZ11
{
    u8   pad_00[0x58];
    void (*Fn58)(IMatSys759_LZ11* pThis, s32 a, s32 b); // +0x58
};
struct IMatSys759_LZ11
{
    IMatSys759Vtbl_LZ11* vtbl;
};

struct Cmd759_LZ11
{
    u8           pad_00[0x04];
    s32          m_nArgc; // +0x04
    u8           pad_08[0x410];
    const char*  m_pszArg1; // +0x418
};

struct Sys759_LZ11;
struct Sys759Vtbl_LZ11
{
    u8   pad_00[0x98];
    void (*Fn98)(Sys759_LZ11* pThis, float v); // +0x98
    void (*FnA0)(Sys759_LZ11* pThis, float v); // +0xa0
    u8   pad_a8[0x10];
    void (*FnB8)(Sys759_LZ11* pThis, float* pA, float* pB); // +0xb8
};
struct Sys759_LZ11
{
    Sys759Vtbl_LZ11* vtbl;
};

struct VideoPanel_LZ11;
struct VideoPanelVtbl_LZ11
{
    u8   pad_00[0x130];
    void (*SetVisible)(VideoPanel_LZ11* pThis, bool bVis); // +0x130
};
struct VideoPanel_LZ11
{
    VideoPanelVtbl_LZ11* vtbl;
    u8                   pad_08[0x464];
    s32                  m_n46C; // +0x46c
};

struct Eng5D3_LZ11;
struct Eng5D3Vtbl_LZ11
{
    u8    pad_00[0xd0];
    void* (*FnD0)(Eng5D3_LZ11* pThis, const char* pName, s32 flags); // +0xd0
};
struct Eng5D3_LZ11
{
    Eng5D3Vtbl_LZ11* vtbl;
};

struct Sys6E5_LZ11;
struct Sys6E5Vtbl_LZ11
{
    u8   pad_00[0xb8];
    void (*FnB8)(Sys6E5_LZ11* pThis, const char* pName); // +0xb8
};
struct Sys6E5_LZ11
{
    Sys6E5Vtbl_LZ11* vtbl;
};

struct ItemInt_LZ11
{
    u64 m_qVal;
    s32 m_nPad;
    u32 m_nFlags;
};

struct Drone63E_LZ11;
struct Drone63EVtbl_LZ11
{
    u8   pad_00[0x20];
    void (*Fn20)(Drone63E_LZ11* pThis, s32 arg); // +0x20
};
struct Drone63E_LZ11
{
    Drone63EVtbl_LZ11* vtbl;
    u8                 pad_08[0x1a14];
    s32                m_n1A1C; // +0x1a1c
};

struct EntTable63E_LZ11
{
    u8 pad_00[0x144d];
    u8 m_b144D; // +0x144d
    u8 pad_144e[0x67a];
};

struct Dropship625_LZ11;
struct Dropship625Vtbl_LZ11
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(Dropship625_LZ11* pThis, float flTime); // +0x3a0
};
struct Dropship625_LZ11
{
    Dropship625Vtbl_LZ11* vtbl;
    u8                    pad_08[0xa1e];
    u8                    m_bA26; // +0xa26
    u8                    pad_a27[0xfc2];
    u8                    m_b19E9; // +0x19e9
};

struct GlobalVars_LZ11
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ProxyDict_LZ11
{
    void*       vtbl;
    void* (**m_pEntries)(void); // +0x08
};

struct Slot772_LZ11
{
    void* m_pScript;
    u8    pad_08[0x18];
};

struct Sys771_LZ11;
struct Sys771Vtbl_LZ11
{
    u8   pad_00[0x78];
    void (*Fn78)(Sys771_LZ11* pThis, u16 idx); // +0x78
};
struct Sys771_LZ11
{
    Sys771Vtbl_LZ11* vtbl;
};

struct Sys6CA_LZ11;
struct Sys6CAVtbl_LZ11
{
    u8   pad_00[0x7e8];
    bool (*Fn7E8)(Sys6CA_LZ11* pThis); // +0x7e8
};
struct Sys6CA_LZ11
{
    Sys6CAVtbl_LZ11* vtbl;
};

struct Ent63B_LZ11;
struct Ent63BVtbl_LZ11
{
    u8  pad_00[0x110];
    s32 (*Fn110)(Ent63B_LZ11* pThis); // +0x110
};
struct Ent63B_LZ11
{
    Ent63BVtbl_LZ11* vtbl;
};

struct Sys620_LZ11;
struct Sys620Vtbl_LZ11
{
    u8    pad_00[0x9e0];
    float (*GetTime)(Sys620_LZ11* pThis); // +0x9e0
};
struct Sys620_LZ11
{
    Sys620Vtbl_LZ11* vtbl;
};

struct Ent5DD_LZ11;
struct Ent5DDVtbl_LZ11
{
    u8   pad_00[0x4c0];
    bool (*Fn4C0)(Ent5DD_LZ11* pThis); // +0x4c0
};
struct Ent5DD_LZ11
{
    Ent5DDVtbl_LZ11* vtbl;
};

extern "C"
{
    extern void* g_Vt_736S_0[];
    extern void* g_Vt_736SB_0_141426CB8[];
    extern void* g_Vt_736SB_0_141401200[];
    void PartSubDtor_72CA20(void* pSub);
    void Free_117FCF0(void* pMem, size_t sz);

    extern IMatSys759_LZ11 g_MatSys_759;
    extern void* g_Arr_759[18];
    void AddEntry_5BDC20(void* pThis, void* pEntry);

    bool ProxyBaseInit_6E7860(void* pThis, void* pMat, void* pKV, s32 n);
    float KvGetFloat_474A20(void* pKV, const char* pName, float flDef);
    extern const char g_szScale_73A[];

    double strtod_11B2F0C(const char* s);
    extern Sys759_LZ11* g_pSys_759;

    extern void* g_pCtx_750;
    extern void* g_pFn_750;
    void Dispatch_1055BF0(void* pCtx, void* pFn, void* pItems, s32 count, void* pA, void* pB);

    extern u8 g_Obj_5D3[];
    extern Eng5D3_LZ11* g_pEng_5D3;
    extern const char g_szName_5D3[];
    extern u8 g_bActive_5D3;
    void Init5D3_5D0510(void* pObj);
    void Set5D3_5CF730(void* pObj, bool bFlag, void* pVal);

    s32 Q_stricmp_466D30(const char* a, const char* b);
    extern const char g_szKey_6E5[];
    extern Sys6E5_LZ11* g_pSys_6E5;
    void BasePanel6E5_4C9400(void* pThis, const char* pName);

    extern void* g_pCtx_5C3;
    extern void* g_pFn_5C3_154;
    extern void* g_pFn_5C3_153;
    extern void* g_pFn_5C3_152;

    extern EntTable63E_LZ11* g_pTbl_63E;
    void DroneFn_9A7570(void* pBase);

    void BaseDropship_6085D0(void* pThis);
    void SetActive_89E300(void* pBase, bool bVal, s32 arg);

    void EntFlagA_61A4D0(void* pThis);
    void EntFlagB_61A530(void* pThis);

    void BaseOnData_61DF10(void* pThis, s32 type);
    extern GlobalVars_LZ11* g_pGlobals_68D;

    extern const char g_szAssert_66F[];
    void AssertMsg_8DDB70(const char* pFmt, ...);

    extern void* g_pHost_5C2;
    extern u8 g_bFlag_5C2;
    extern s32 g_nCount_5C2;
    void PreUpdate_61DB80();
    void GetState_609E50(s32* pOut);
    void PostUpdate_45BF20(s32 val, s32 a, s64 b);

    static IMemAlloc* g_pMemAlloc_LZ11;

    extern const char g_szEmpty_720[];
    extern u8 g_StrTbl_720[];
    const char* LookupStr_7A1BF0(void* pTbl, const char* pStr);

    extern u8 g_StrTbl_71C[];
    void FreeStr_7A1D70(void* pTbl, const char* pStr);

    u16* DictFind_480190(void* pDict, u16* pOut, const char* pName);
    void DictDtor_2B00D0(void* pDict);

    extern const char g_szName_5D2[];
    extern u8 g_bActive_5D2;
    extern u8 g_Obj_5D2[];

    bool EntCheck_5F5580(void* pThis);

    extern Slot772_LZ11 g_Slots_772[];
    extern void* g_pCtx_772;

    void PlayerBase_623050(void* pThis);
    void VecCopy_42E410(void* pSrc, void* pDst);

    extern const char g_szErr_772B[];
    extern const char g_szErr_772A[];
    extern void* g_pSys_772A;
    s64 ToInt_47C4B0(const char* pStr);

    void Sub735_715CF0(void* pA, s32 idx, void* pB);

    extern u8 g_Dict_771[];
    u16 Find771_771020(void* pDict, const char* pName);
    extern Sys771_LZ11* g_pSys_771;

    extern const char g_szAssert_619[];

    s32 ToInt_47C560(const char* pStr);
    extern u8 g_Sys_6FA[];

    extern u8* g_pLocal_5C1;

    extern Sys6CA_LZ11* g_pSys_6CA;
    void SoundStop_6CAB90(void* pBase);
    void SoundPlay_6CAD00(void* pBase);
    void BaseStop_61E8E0(void* pThis);
    void BasePlay_61E720(void* pThis);

    void* Resolve63B_7D8850(void* pBase);

    extern Sys620_LZ11* g_pSys_620;

    s32 BaseMask_618EC0(void* pThis);
    bool Check618_618DE0(void* pBase);

    void BasePPC_61B960(void* pThis);
    extern void* g_pPostProcess_690;

    extern const char g_szAssert_624[];
}

extern "C" {

// @decomp va=0x140736ba0 symbol=CSimpleEmitter_vfunc0_W8 status=cleaned name=CSimpleEmitter::vfunc_0 subsys=client_entities
void* CSimpleEmitter_vfunc0_W8(SimpleEmitter_LZ11* pThis, u32 flags)
{
    pThis->vtbl = g_Vt_736S_0;
    pThis->m_n14C = 0;
    PartSubDtor_72CA20(reinterpret_cast<u8*>(pThis) + 0x10);
    pThis->vtbl = g_Vt_736SB_0_141426CB8;
    if (flags & 1)
        Free_117FCF0(pThis, 0x168);
    return pThis;
}

// @decomp va=0x14073af40 symbol=CPlayerPositionProxy_vfunc0_W8 status=cleaned name=CPlayerPositionProxy::vfunc_0 subsys=client_entities
bool CPlayerPositionProxy_vfunc0_W8(u8* pThis, void* pMat, void* pKV)
{
    if (!ProxyBaseInit_6E7860(pThis, pMat, pKV, 3))
        return false;
    *reinterpret_cast<float*>(pThis + 0x20) = KvGetFloat_474A20(pKV, g_szScale_73A, 0.005f);
    return true;
}

// @decomp va=0x1407594e0 symbol=CmdSetA_7594E0 status=cleaned name=sub_1407594e0 subsys=client_entities
void CmdSetA_7594E0(Cmd759_LZ11* pCmd)
{
    if (pCmd->m_nArgc == 2)
    {
        float v = static_cast<float>(strtod_11B2F0C(pCmd->m_pszArg1));
        g_pSys_759->vtbl->FnA0(g_pSys_759, v);
    }
    else
    {
        float a, b;
        g_pSys_759->vtbl->FnB8(g_pSys_759, &a, &b);
    }
}

// @decomp va=0x140759480 symbol=CmdSetB_759480 status=cleaned name=sub_140759480 subsys=client_entities
void CmdSetB_759480(Cmd759_LZ11* pCmd)
{
    if (pCmd->m_nArgc == 2)
    {
        float v = static_cast<float>(strtod_11B2F0C(pCmd->m_pszArg1));
        g_pSys_759->vtbl->Fn98(g_pSys_759, v);
    }
    else
    {
        float a, b;
        g_pSys_759->vtbl->FnB8(g_pSys_759, &a, &b);
    }
}

// @decomp va=0x140750fa0 symbol=VideoPanel_vfunc264_W8 status=cleaned name=VideoPanel::vfunc_264 subsys=client_entities
void VideoPanel_vfunc264_W8(VideoPanel_LZ11* pThis)
{
    pThis->vtbl->SetVisible(pThis, false);
    pThis->m_n46C = 1;
    if (g_pFn_750)
        Dispatch_1055BF0(g_pCtx_750, g_pFn_750, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x1405d3010 symbol=Init5D3_5D3010 status=cleaned name=sub_1405d3010 subsys=client_entities
void Init5D3_5D3010()
{
    Init5D3_5D0510(g_Obj_5D3);
    void* p = g_pEng_5D3->vtbl->FnD0(g_pEng_5D3, g_szName_5D3, 0);
    if (g_bActive_5D3)
        Set5D3_5CF730(g_Obj_5D3, true, p);
}

// @decomp va=0x1406e5330 symbol=CVGuiScreenPanel_vfunc101_W8 status=cleaned name=CVGuiScreenPanel::vfunc_101 subsys=client_entities
void CVGuiScreenPanel_vfunc101_W8(void* pThis, const char* pName)
{
    if (Q_stricmp_466D30(pName, g_szKey_6E5) != 0)
        g_pSys_6E5->vtbl->FnB8(g_pSys_6E5, pName);
    BasePanel6E5_4C9400(pThis, pName);
}

// @decomp va=0x14068d640 symbol=CPlayerResource_vfunc7_W8 status=cleaned name=C_PlayerResource::vfunc_7 subsys=client_entities
void CPlayerResource_vfunc7_W8(u8* pThis, s32 type)
{
    BaseOnData_61DF10(pThis, type);
    if (type == 1)
    {
        Dropship625_LZ11* pEnt = reinterpret_cast<Dropship625_LZ11*>(pThis - 0x18);
        pEnt->vtbl->SetNextThink(pEnt, g_pGlobals_68D->curtime + 1.0f);
    }
}

// @decomp va=0x1405c17d0 symbol=CHLClient_vfunc89_W8 status=cleaned name=CHLClient::vfunc_89 subsys=client_entities
void* CHLClient_vfunc89_W8()
{
    if (!g_pMemAlloc_LZ11)
        g_pMemAlloc_LZ11 = CreateGlobalMemAlloc();
    u8* p = static_cast<u8*>(g_pMemAlloc_LZ11->vtbl->Alloc(g_pMemAlloc_LZ11, 0x90));
    *reinterpret_cast<s32*>(p) = -1;
    *reinterpret_cast<s32*>(p + 4) = 0;
    *reinterpret_cast<u64*>(p + 8) = 0;
    p[0x80] = 0;
    return p;
}

// @decomp va=0x140707230 symbol=CMaterialProxyDict_vfunc1_W8 status=cleaned name=CMaterialProxyDict::vfunc_1 subsys=client_entities
void* CMaterialProxyDict_vfunc1_W8(ProxyDict_LZ11* pThis, u32 flags)
{
    DictDtor_2B00D0(reinterpret_cast<u8*>(pThis) + 8);
    pThis->vtbl = g_Vt_736SB_0_141401200;
    if (flags & 1)
        Free_117FCF0(pThis, 0x88);
    return pThis;
}

// @decomp va=0x1405d2fc0 symbol=Init5D2_5D2FC0 status=cleaned name=sub_1405d2fc0 subsys=client_entities
void Init5D2_5D2FC0()
{
    void* p = g_pEng_5D3->vtbl->FnD0(g_pEng_5D3, g_szName_5D2, 0);
    if (g_bActive_5D2)
        Set5D3_5CF730(g_Obj_5D2, true, p);
}

// @decomp va=0x14071c430 symbol=ReleaseStr_71C430 status=cleaned name=sub_14071c430 subsys=client_entities
void ReleaseStr_71C430(const char** ppStr, const char* pNew)
{
    const char* pOld = *ppStr;
    if (static_cast<size_t>(pOld - g_szEmpty_720) >= 0x1a)
        FreeStr_7A1D70(g_StrTbl_71C, pOld);
    *ppStr = pNew;
}

// @decomp va=0x140772110 symbol=InvokeSlot_772110 status=cleaned name=sub_140772110 subsys=client_entities
void InvokeSlot_772110(s32 idx)
{
    void* pFn = g_Slots_772[idx].m_pScript;
    if (pFn)
        Dispatch_1055BF0(g_pCtx_772, pFn, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x140772990 symbol=Call772B_772990 status=cleaned name=sub_140772990 subsys=client_entities
bool Call772B_772990(const char* pStr)
{
    if (!*pStr)
    {
        AssertMsg_8DDB70(g_szErr_772B);
        return false;
    }
    s64 v = ToInt_47C4B0(pStr);
    typedef bool (*Fn)(void*, s64);
    Fn* vtbl = *reinterpret_cast<Fn**>(g_pSys_772A);
    return vtbl[0xc50 / 8](g_pSys_772A, v);
}

// @decomp va=0x140772880 symbol=Call772A_772880 status=cleaned name=sub_140772880 subsys=client_entities
bool Call772A_772880(const char* pStr)
{
    if (!*pStr)
    {
        AssertMsg_8DDB70(g_szErr_772A);
        return false;
    }
    s64 v = ToInt_47C4B0(pStr);
    typedef bool (*Fn)(void*, s64);
    Fn* vtbl = *reinterpret_cast<Fn**>(g_pSys_772A);
    return vtbl[0xc28 / 8](g_pSys_772A, v);
}

// @decomp va=0x140771170 symbol=Dispatch771_771170 status=cleaned name=sub_140771170 subsys=client_entities
void Dispatch771_771170(const char* pName)
{
    u16 idx = Find771_771020(g_Dict_771, pName);
    if (idx != 0xffff)
        g_pSys_771->vtbl->Fn78(g_pSys_771, idx);
}

// @decomp va=0x1406fabf0 symbol=CmdCall6FA_6FABF0 status=cleaned name=sub_1406fabf0 subsys=client_entities
void CmdCall6FA_6FABF0(Cmd759_LZ11* pCmd)
{
    if (pCmd->m_nArgc < 2)
        return;
    s32 v = ToInt_47C560(pCmd->m_pszArg1);
    typedef void (*Fn)(void*, s32);
    Fn* vtbl = *reinterpret_cast<Fn**>(g_Sys_6FA);
    vtbl[0x160 / 8](g_Sys_6FA, v);
}

// @decomp va=0x1405c1f90 symbol=CHLClient_vfunc108_W8 status=cleaned name=CHLClient::vfunc_108 subsys=client_entities
void CHLClient_vfunc108_W8(void* unused, u32* pOut)
{
    u8* p = g_pLocal_5C1;
    if (!p)
        return;
    const u32* pSrc = reinterpret_cast<const u32*>(p + (p[0xa2e] == 0 ? 0xa00 : 0xa0c));
    pOut[0] = pSrc[0];
    pOut[1] = pSrc[1];
    pOut[2] = pSrc[2];
}

// @decomp va=0x1406caa90 symbol=CImportantOnEntSound_vfunc22_W8 status=cleaned name=C_ImportantOnEntSound::vfunc_22 subsys=client_entities
void CImportantOnEntSound_vfunc22_W8(u8* pThis)
{
    if (!g_pSys_6CA->vtbl->Fn7E8(g_pSys_6CA))
        SoundStop_6CAB90(pThis - 0x18);
    BaseStop_61E8E0(pThis);
}

// @decomp va=0x1406caa50 symbol=CImportantOnEntSound_vfunc21_W8 status=cleaned name=C_ImportantOnEntSound::vfunc_21 subsys=client_entities
void CImportantOnEntSound_vfunc21_W8(u8* pThis)
{
    if (!g_pSys_6CA->vtbl->Fn7E8(g_pSys_6CA))
        SoundPlay_6CAD00(pThis - 0x18);
    BasePlay_61E720(pThis);
}

// @decomp va=0x1406caad0 symbol=CImportantOnEntSound_vfunc7_W8 status=cleaned name=C_ImportantOnEntSound::vfunc_7 subsys=client_entities
void CImportantOnEntSound_vfunc7_W8(u8* pThis, s32 type)
{
    if (type == 1)
        SoundStop_6CAB90(pThis - 0x18);
    BaseOnData_61DF10(pThis, type);
}

// @decomp va=0x1406204f0 symbol=SetActive620_6204F0 status=cleaned name=shared_vfunc_6204f0 subsys=client_entities
void SetActive620_6204F0(u8* pThis, bool bVal)
{
    pThis[0x7fc] = bVal;
    if (bVal)
        *reinterpret_cast<float*>(pThis + 0x800) = g_pSys_620->vtbl->GetTime(g_pSys_620);
}

// @decomp va=0x140619020 symbol=GetFlags619_619020 status=cleaned name=shared_vfunc_619020 subsys=client_entities
u32 GetFlags619_619020(u8* pThis)
{
    u32 f = BaseMask_618EC0(pThis);
    if (Check618_618DE0(pThis - 0x10))
        f |= 2u;
    return f;
}

// @decomp va=0x1405dd8f0 symbol=OnUpdate5DD_5DD8F0 status=cleaned name=shared_vfunc_5dd8f0 subsys=client_entities
void OnUpdate5DD_5DD8F0(u8* pThis)
{
    BaseDropship_6085D0(pThis);
    if (pThis[0xa0e])
        pThis[0x19d1] = 0;
    SetActive_89E300(pThis - 0x18, true, 0);
}

// @decomp va=0x140690cc0 symbol=CPostProcessController_vfunc9_W8 status=cleaned name=C_PostProcessController::vfunc_9 subsys=client_entities
void CPostProcessController_vfunc9_W8(u8* pThis)
{
    BasePPC_61B960(pThis);
    if (pThis[0xa00])
        g_pPostProcess_690 = pThis - 0x18;
}

// @decomp va=0x140624430 symbol=CheckFlag624_624430 status=cleaned name=sub_140624430 subsys=client_entities
u8 CheckFlag624_624430(const u8* pThis)
{
    if (!pThis)
    {
        AssertMsg_8DDB70(g_szAssert_624);
        return 0;
    }
    return pThis[0x520];
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity, HUD, proxy, and utility routines
// ---------------------------------------------------------------------------

struct Vec3_LZ12 { float x, y, z; };

struct VecElem28_LZ12
{
    u8    pad_00[0x20];
    void* m_pObj; // +0x20
    u8    pad_28[0x00];
};
static_assert(sizeof(VecElem28_LZ12) == 0x28, "VecElem28");

struct UtlVec28_LZ12
{
    VecElem28_LZ12* m_pMemory; // +0x00
    u8              pad_08[0x10];
    s32             m_Size;    // +0x18
};

struct Obj7B0_LZ12
{
    u8  pad_00[0x7a0];
    u8  m_b7A0; // +0x7a0
    u8  pad_7a1[0x0f];
    s32 m_n7B0; // +0x7b0
};

struct Sys771_LZ12;
struct Sys771Vtbl_LZ12
{
    u8   pad_00[0x70];
    u8*  (*GetEnt)(Sys771_LZ12* pThis, s32 idx); // +0x70
};
struct Sys771_LZ12
{
    Sys771Vtbl_LZ12* vtbl;
};

struct Ent616_LZ12;
struct Ent616Vtbl_LZ12
{
    u8   pad_00[0x328];
    void (*OnChanged)(Ent616_LZ12* pThis); // +0x328
};
struct Ent616_LZ12
{
    Ent616Vtbl_LZ12* vtbl;
    u8               pad_08[0x184];
    u32              m_n18C; // +0x18c
    u32              m_n190; // +0x190
    u8               pad_194[0x258];
    u32              m_n3EC; // +0x3ec
    u8               pad_3f0[0x130];
    u8               m_b520; // +0x520
    u8               pad_521[0x4e3];
    float            m_flA04; // +0xa04
};

struct Elem188_LZ12 { u8 data[0x188]; };
struct UtlVec188_LZ12
{
    Elem188_LZ12* m_pMemory; // +0x00
    u8            pad_08[0x10];
    s32           m_Size;    // +0x18
};

struct Obj5DA_LZ12
{
    void* vtbl;   // +0x00
    u64   m_q08;  // +0x08
    s32   m_n10;  // +0x10
    u32   m_n14;  // +0x14
    u32   m_n18;  // +0x18
    float m_fl1C; // +0x1c
};

struct Sys6E6_LZ12;
struct Sys6E6Vtbl_LZ12
{
    u8   pad_00[0x20];
    void (*Fn20)(Sys6E6_LZ12* pThis, void* pData); // +0x20
};
struct Sys6E6_LZ12
{
    Sys6E6Vtbl_LZ12* vtbl;
};

struct ItemPtr_LZ12
{
    void* m_pPtr;
    s32   m_nPad;
    u32   m_nFlags;
};

struct Eng6E9_LZ12;
struct Eng6E9Vtbl_LZ12
{
    u8   pad_00[0xb0];
    void (*FnB0)(Eng6E9_LZ12* pThis, const char* pName, bool bFlag); // +0xb0
};
struct Eng6E9_LZ12
{
    Eng6E9Vtbl_LZ12* vtbl;
};

struct Entry6E9_LZ12
{
    u8 m_bName; // +0x00
    u8 pad_01[0x3ef7];
};

struct BreakProp_LZ12;
struct BreakPropVtbl_LZ12
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(BreakProp_LZ12* pThis, float flTime); // +0x3a0
};
struct BreakProp_LZ12
{
    BreakPropVtbl_LZ12* vtbl;
};

struct Sys60A_LZ12;
struct Sys60AVtbl_LZ12
{
    u8          pad_00[0x50];
    const char* (*GetName)(Sys60A_LZ12* pThis, s32 idx); // +0x50
};
struct Sys60A_LZ12
{
    Sys60AVtbl_LZ12* vtbl;
};

struct Sys772B_LZ12;
struct Sys772BVtbl_LZ12
{
    u8   pad_00[0xe8];
    s32  (*GetCount)(Sys772B_LZ12* pThis); // +0xe8
    bool (*Check)(Sys772B_LZ12* pThis, s32 idx); // +0xf0
};
struct Sys772B_LZ12
{
    Sys772BVtbl_LZ12* vtbl;
};

struct RefObj_LZ12
{
    u16   m_w00;
    u16   m_wRef; // +0x02
    u32   pad_04;
    void* m_pMem; // +0x08
};

struct HudPropSrc_LZ12
{
    u8          pad_00[0x18];
    const char* m_pszName; // +0x18
    u8          pad_20[0x08];
    void**      (*GetPtr)(void* pDst); // +0x28
};

extern "C"
{
    void VecRemove_90D200(void* pVec, s32 idx);
    void ObjReset_B18DF0(void* pObj, s32 a, bool b, s32 c, bool d);
    void PlayerBase73_5EC2D0(void* pThis);

    extern Sys771_LZ12* g_pSys_771F;
    extern const char g_szAssert_771F[];
    extern Vec3_LZ12 g_vecDef_771F;
    void AssertMsg_8DDB70(const char* pFmt, ...);

    extern u64 g_Bits_616[128];
    extern const char g_szWarn_616[];
    void Msg_464C60(const char* pMsg);

    extern const char g_szNullEnt_616[];
    extern const char g_szBadStateA_616[];
    extern const char g_szBadStateB_616[];
    extern const char g_szBadStateC_617[];
    extern const char g_szBadStateD_630[];
    extern const char g_szAssert_619B[];

    void ElemDtor_646410(void* pElem);

    static IMemAlloc* g_pMemAlloc_LZ12;
    extern void* g_Vt_5DA_0[];

    void BaseOnData_61DF10(void* pThis, s32 type);
    extern u8 g_bWorldFlag_6E6;
    extern Sys6E6_LZ12 g_Sys_6E6;

    void DropshipBase_607D20(void* pThis);
    extern u8 g_Evt_63E[];
    void FireEvt_771DF0(void* pEvt, s32* pVal, s32 a, s32 b);

    extern void* g_pFn_617;
    extern void* g_pCtx_617;
    void* EntToScript_7D9330(void* pEnt);
    void Dispatch_1055BF0(void* pCtx, void* pFn, void* pItems, s32 count, void* pA, void* pB);

    void Sub72F_72FA90(void* pElem);

    extern Eng6E9_LZ12* g_pEng_6E9;
    extern const char g_szFmt_6E9[];
    extern Entry6E9_LZ12 g_Entries_6E9[256];
    void Process6E9_6E8B00(s32 idx, void* pEntry);

    void CalcAbs_61F810(void* pThis);
    void TransformBox_42F4C0(const void* pMat, const void* pMins, const void* pMaxs, void* pOutMins, void* pOutMaxs);

    extern u8 g_bFlag_67E;
    extern s32 g_TableA_67E[];
    extern u8* g_pTableB_67E;
    extern const char g_szErr_67E[];

    extern u8 g_bInit_5C2E;
    bool Check5C2E_8DF7B0();
    extern void* g_pFn_5C2E;
    extern void* g_pCtx_5C2E;

    extern u8* g_pMgr_6BD;
    u16 Find6BD_B1C900(void* pSub, void* pKey);
    void* Get6BD_B1C8A0(void* pSub, u16 idx);
    void* Lookup6BD_5A8D70(void* pA, void* pB, void* pC, void* pD);

    extern Sys60A_LZ12* g_pSys_60A;
    void Q_strncpy_11BD6D0(char* pDst, const char* pSrc, size_t n);

    extern Sys772B_LZ12* g_pSys_772B;
    extern const char g_szAssert_772B[];

    extern void* g_pHost_5F4;
    void Dtor5F4_1DAE20(void* pObj);
    void Free_117FCF0(void* pMem, size_t sz);

    void Base5DD_5F81D0(void* pThis);
    void Sub5DD_7C6660(void* pBase);
    void Tail5DD_7BEB30(void* pBase);

    extern u8 g_TexSys_74C[];
    void* FindTex_6F1B50(void* pSys, const char* pName);

    extern s32 g_nState_648;
    extern s32 g_nVal_648;
    void Call648A_95B420(void* pObj);
    void Call648B_956660(s32 n);
    void Tail648_5FA430(void* pThis);

    extern s32 g_nActive_5C0;
    extern u8 g_bDirtyA_5C0;
    extern u8 g_bDirtyB_5C0;
    extern s32 g_nCounter_5C0;
    extern void* g_pHost_5C0;
    void Stop5C0_45BF20(s32 val, s32 a, s64 b);

    extern void* g_pFn_5C2A;
    extern void* g_pCtx_5C2A;

    void BaseVGui_617DC0(void* pThis);
    extern u8 g_EntFlags_6E4[];
    void EntFlagA_61A4D0(void* pThis);
    void EntFlagB_61A530(void* pThis);
}

extern "C" {

static __forceinline u8 CheckEnt_LZ12(const Ent616_LZ12* pThis)
{
    if (!pThis)
    {
        AssertMsg_8DDB70(g_szNullEnt_616);
        return 0;
    }
    return pThis->m_b520;
}

// @decomp va=0x140616720 symbol=SetBit190_616720 status=cleaned name=sub_140616720 subsys=client_entities
void SetBit190_616720(Ent616_LZ12* pThis, u32 bit)
{
    if (!CheckEnt_LZ12(pThis))
    {
        AssertMsg_8DDB70(g_szBadStateA_616);
        return;
    }
    pThis->m_n190 |= (1u << bit);
    pThis->m_n18C &= ~(1u << bit);
    pThis->vtbl->OnChanged(pThis);
}

// @decomp va=0x1406166b0 symbol=SetBit18C_6166B0 status=cleaned name=sub_1406166b0 subsys=client_entities
void SetBit18C_6166B0(Ent616_LZ12* pThis, u32 bit)
{
    if (!CheckEnt_LZ12(pThis))
    {
        AssertMsg_8DDB70(g_szBadStateB_616);
        return;
    }
    pThis->m_n18C |= (1u << bit);
    pThis->m_n190 &= ~(1u << bit);
    pThis->vtbl->OnChanged(pThis);
}

// @decomp va=0x140617d60 symbol=ClearFlag3EC_617D60 status=cleaned name=sub_140617d60 subsys=client_entities
void ClearFlag3EC_617D60(Ent616_LZ12* pThis)
{
    if (!CheckEnt_LZ12(pThis))
    {
        AssertMsg_8DDB70(g_szBadStateC_617);
        return;
    }
    pThis->m_n3EC &= ~0x20u;
    pThis->vtbl->OnChanged(pThis);
}

// @decomp va=0x140630910 symbol=SetFloatA04_630910 status=cleaned name=sub_140630910 subsys=client_entities
void SetFloatA04_630910(Ent616_LZ12* pThis, float flVal)
{
    if (!CheckEnt_LZ12(pThis))
    {
        AssertMsg_8DDB70(g_szBadStateD_630);
        return;
    }
    pThis->m_flA04 = flVal;
}

// @decomp va=0x140697c30 symbol=DestroyVec188_697C30 status=cleaned name=sub_140697c30 subsys=client_entities
void DestroyVec188_697C30(UtlVec188_LZ12* pVec)
{
    for (s32 i = pVec->m_Size - 1; i >= 0; --i)
        ElemDtor_646410(&pVec->m_pMemory[i]);
    pVec->m_Size = 0;
}

// @decomp va=0x14072ffb0 symbol=ClearRange72F_72FFB0 status=cleaned name=sub_14072ffb0 subsys=client_entities
void ClearRange72F_72FFB0(u64* pArr, u64 start, u64 count)
{
    for (u32 i = 0; i < count; ++i)
        Sub72F_72FA90(pArr + start + i);
}

// @decomp va=0x140648630 symbol=CPhysicsProp_vfunc80_W8 status=cleaned name=C_PhysicsProp::vfunc_80 subsys=client_entities
void CPhysicsProp_vfunc80_W8(u8* pThis, void* pOutMins, void* pOutMaxs)
{
    if (pOutMins && pOutMaxs)
    {
        CalcAbs_61F810(pThis);
        TransformBox_42F4C0(pThis + 0x870, pThis + 0x1340, pThis + 0x134c, pOutMins, pOutMaxs);
    }
}

// @decomp va=0x1406bda70 symbol=Lookup6BD_6BDA70 status=cleaned name=sub_1406bda70 subsys=client_entities
void* Lookup6BD_6BDA70(void* pKey)
{
    void* pSub = *reinterpret_cast<void**>(g_pMgr_6BD + 0x100);
    u16 idx = Find6BD_B1C900(pSub, pKey);
    if (idx != 0xffff)
    {
        void* pVal = Get6BD_B1C8A0(pSub, idx);
        if (pVal)
            return Lookup6BD_5A8D70(nullptr, pVal, nullptr, nullptr);
    }
    return nullptr;
}

// @decomp va=0x1406b2d90 symbol=ReleaseRefMem_6B2D90 status=cleaned name=sub_1406b2d90 subsys=client_entities
void ReleaseRefMem_6B2D90(RefObj_LZ12* pObj)
{
    if (pObj->m_wRef > 1)
    {
        if (!g_pMemAlloc_LZ12)
            g_pMemAlloc_LZ12 = CreateGlobalMemAlloc();
        g_pMemAlloc_LZ12->vtbl->Free(g_pMemAlloc_LZ12, pObj->m_pMem);
    }
    pObj->m_pMem = nullptr;
}

// @decomp va=0x1405f4ce0 symbol=FreeSub5F4_5F4CE0 status=cleaned name=shared_vfunc_5f4ce0 subsys=client_entities
void FreeSub5F4_5F4CE0(u8* pThis)
{
    if (*reinterpret_cast<s32*>(static_cast<u8*>(g_pHost_5F4) + 0x6c) != 0)
        return;
    void* p = *reinterpret_cast<void**>(pThis + 0xe68);
    if (p)
    {
        Dtor5F4_1DAE20(p);
        Free_117FCF0(p, 0x15a0);
        *reinterpret_cast<void**>(pThis + 0xe68) = nullptr;
    }
}

// @decomp va=0x14074c1c0 symbol=CHudTextureHandleProperty_vfunc2_W8 status=cleaned name=CHudTextureHandleProperty::vfunc_2 subsys=client_entities
void CHudTextureHandleProperty_vfunc2_W8(void* unused, void* pDst, HudPropSrc_LZ12* pSrc)
{
    void** ppOut = pSrc->GetPtr(pDst);
    if (pSrc->m_pszName && *pSrc->m_pszName)
        *ppOut = FindTex_6F1B50(g_TexSys_74C, pSrc->m_pszName);
    else
        *ppOut = nullptr;
}

// @decomp va=0x140648690 symbol=CStatueProp_vfunc2_W8 status=cleaned name=C_StatueProp::vfunc_2 subsys=client_entities
void CStatueProp_vfunc2_W8(u8* pThis)
{
    void* pSub = *reinterpret_cast<void**>(pThis + 0x1300);
    if (pSub && pThis[0x12fd])
    {
        g_nState_648 = 3;
        g_nVal_648 = *reinterpret_cast<s32*>(pThis + 0x20);
        Call648A_95B420(pSub);
        Call648B_956660(2);
    }
    Tail648_5FA430(pThis);
}

// @decomp va=0x1405c0540 symbol=CHLClient_vfunc49_W8 status=cleaned name=CHLClient::vfunc_49 subsys=client_entities
void CHLClient_vfunc49_W8()
{
    g_bDirtyA_5C0 = 1;
    if (g_nActive_5C0)
    {
        Stop5C0_45BF20(g_nActive_5C0, 0, -1);
        g_nActive_5C0 = 0;
    }
    if (*reinterpret_cast<s32*>(static_cast<u8*>(g_pHost_5C0) + 0x6c) != 0)
    {
        g_bDirtyB_5C0 = 1;
        g_nCounter_5C0 = 0;
    }
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity math, interpolation, reflection, and init helpers
// ---------------------------------------------------------------------------

struct Vec3LBW8
{
    float x, y, z;
};

struct GlobalVarsLBW8
{
    u8    pad_00[0x68];
    float curtime; // +0x68
};

struct CPlayerLBW8
{
    u8       pad_00[0xb8];
    Vec3LBW8 m_vecVelocity;     // +0x0b8
    u8       pad_0c4[0x2d8];
    Vec3LBW8 m_vecBaseOrigin;   // +0x39c
    Vec3LBW8 m_angBaseAngles;   // +0x3a8
    u8       pad_3b4[0x18a4];
    float    m_mat[3][4];       // +0x1c58..+0x1c87
};

struct CReflPlaneVtblLBW8
{
    u8  pad_00[0x18];
    s32 (*GetWidth)(void* pThis);  // +0x18
    s32 (*GetHeight)(void* pThis); // +0x20
};

struct CReflPlaneObjLBW8
{
    CReflPlaneVtblLBW8* vtbl;
};

struct CReflStateLBW8
{
    __m128   rows[4];     // +0x000..+0x03f
    __m128   outRows[4];  // +0x040..+0x07f
    u8       pad_080[0x40];
    u8       m_DstC0[0x40]; // +0x0c0
    u8       pad_100[0xa0];
    u64      m_u1A0;      // +0x1a0
    s32      m_nWidth;    // +0x1a8
    s32      m_nHeight;   // +0x1ac
    Vec3LBW8 m_vecPos;    // +0x1b0
    u32      pad_1bc;
    u8       pad_1c0[0x10];
    u32      m_nFlags;    // +0x1d0
};

struct LerpObjLBW8
{
    u8       m_u00;       // +0x00
    u8       pad_01[0x03];
    float    m_flA[10];   // +0x04..+0x2b
    u32      m_u2C;       // +0x2c
    u8       m_u30;       // +0x30
    u8       m_bA[3];     // +0x31..+0x33
    u8       pad_34;
    u8       m_bB[3];     // +0x35..+0x37
    u8       pad_38[0x04];
    float    m_flB[7];    // +0x3c..+0x57
    Vec3LBW8 m_vec58;     // +0x58..+0x63
    u32      m_u64;       // +0x64
};

struct SortPlaneLBW8
{
    Vec3LBW8 origin; // +0x00
    Vec3LBW8 normal; // +0x0c
};

struct SortVertLBW8
{
    float v[12]; // 48 bytes
};

struct Slot644LBW8
{
    s32 m_nVal;
    u8  pad_04[0x3c];
};

struct Entry644ALBW8
{
    s32 m_nVal;
    u8  pad_04[0x34];
};

struct Entry644BLBW8
{
    s32 m_nVal;
    u8  pad_04[0x118];
};

extern "C"
{
    extern GlobalVarsLBW8* g_pGlobalsLBW8;
    extern s32             g_nInit644_1;
    extern s32             g_nInit644_2;
    extern s32             g_nInit644_3;
    extern s32             g_nInit644_4;
    extern s32             g_nInit644_5;
    extern s32             g_nInit644_6;
    extern Entry644ALBW8   g_Arr644A[32];
    extern Slot644LBW8     g_Slots644[512];
    extern Entry644BLBW8   g_Arr644B[64];

    void      Player_CalcBaseOrigin(CPlayerLBW8* pThis, Vec3LBW8* pOutPos, Vec3LBW8* pOutAng);
    void      Refl_Finalize(__m128* pOut80, __m128* pOut40, u8* pOutC0);
    Vec3LBW8* LerpVec_636450(Vec3LBW8* pOut, const Vec3LBW8* pA, const Vec3LBW8* pB, float t);
}

static __forceinline __m128 HouseholderRowLBW8(__m128 v, __m128 plane, __m128 twoPlane)
{
    __m128 d = _mm_mul_ps(v, plane);
    __m128 t = _mm_add_ps(_mm_shuffle_ps(d, d, 0xb1), d);
    __m128 dot = _mm_add_ps(_mm_shuffle_ps(t, t, 0x1b), t);
    return _mm_sub_ps(v, _mm_mul_ps(dot, twoPlane));
}

static __forceinline float PlaneDistLBW8(const SortVertLBW8* pVert, const SortPlaneLBW8* pPlane)
{
    return (pVert->v[0] - pPlane->origin.x) * pPlane->normal.x
         + (pVert->v[1] - pPlane->origin.y) * pPlane->normal.y
         + (pVert->v[2] - pPlane->origin.z) * pPlane->normal.z;
}

static __forceinline void SwapVertLBW8(SortVertLBW8* a, SortVertLBW8* b)
{
    SortVertLBW8 tmp = *b;
    *b = *a;
    *a = tmp;
}

extern "C" {

// @decomp va=0x140644b00 symbol=InitTables_644B00 status=cleaned name=sub_140644b00 subsys=client_entities
void InitTables_644B00()
{
    g_Arr644A[0].m_nVal = -1;
    g_nInit644_1 = 0;
    g_nInit644_2 = 0;
    g_nInit644_3 = 0;
    g_nInit644_4 = 0;
    g_nInit644_5 = 0;
    for (int i = 1; i < 32; ++i)
        g_Arr644A[i].m_nVal = -1;
    for (int i = 0; i < 512; ++i)
        g_Slots644[i].m_nVal = -1;
    g_nInit644_6 = 0;
    for (int i = 0; i < 64; ++i)
        g_Arr644B[i].m_nVal = -1;
}

} // extern "C"
