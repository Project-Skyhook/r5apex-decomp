#include "tier0/platform.h"
#include <intrin.h>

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

    void ErrorMsg_8DDB70(const char* psz);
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
