#include "tier0/platform.h"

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
    void ErrorMsg_8DDB70(const char* psz);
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
