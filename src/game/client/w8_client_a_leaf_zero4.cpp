#include "tier0/platform.h"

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

    extern IEngine5FB_LZ4*    g_pEng_66D;
    extern void*              g_pObj_66D;
    const char* GetStrA_68DB80(void* pObj, s32 id);
    const char* GetStrB_68DC40(void* pObj, s32 id);
    extern const char         g_szEmpty_66D[];

    extern GlobalVecPanel_LZ4 g_Panels_753;
    extern GlobalVecTeam_LZ4  g_Teams_6CE;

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
    for (s32 i = 0; i < g_Teams_6CE.m_Size; ++i)
    {
        if (g_Teams_6CE.m_pMemory[i]->m_nTeamNum == teamNum)
            return g_Teams_6CE.m_pMemory[i];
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
