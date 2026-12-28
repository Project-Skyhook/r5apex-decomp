#include "tier0/platform.h"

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
    extern IEng66D_LZ6*       g_pEng_66D;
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
