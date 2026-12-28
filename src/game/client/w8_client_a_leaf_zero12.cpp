#include "tier0/platform.h"
#include <intrin.h>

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

struct IMemAlloc_LZ12;
struct IMemAllocVtbl_LZ12
{
    u8    pad_00[0x08];
    void* (*Alloc)(IMemAlloc_LZ12* pThis, size_t sz); // +0x08
    u8    pad_10[0x18];
    void  (*Free)(IMemAlloc_LZ12* pThis, void* pMem); // +0x28
};
struct IMemAlloc_LZ12
{
    IMemAllocVtbl_LZ12* vtbl;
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

    IMemAlloc_LZ12* CreateGlobalMemAlloc();
    static IMemAlloc_LZ12* g_pMemAlloc_LZ12;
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
