#include "tier0/platform.h"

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
    extern void* g_Vt_736SB_0[];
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

    struct IMemAlloc_LZ11;
    struct IMemAllocVtbl_LZ11
    {
        u8    pad_00[0x08];
        void* (*Alloc)(IMemAlloc_LZ11* pThis, size_t sz);
    };
    struct IMemAlloc_LZ11 { IMemAllocVtbl_LZ11* vtbl; };
    IMemAlloc_LZ11* CreateGlobalMemAlloc();
    static IMemAlloc_LZ11* g_pMemAlloc_LZ11;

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
    pThis->vtbl = g_Vt_736SB_0;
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
    pThis->vtbl = g_Vt_736SB_0;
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
