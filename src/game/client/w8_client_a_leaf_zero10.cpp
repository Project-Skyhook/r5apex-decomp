#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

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
    u8  pad_00[0x8028];
    s32 m_nNext; // +0x8028
};

struct ShadowMgr_LZ10
{
    s32             m_nFreeHead;   // +0x00
    s32             m_nCount;      // +0x04
    ShadowSlot_LZ10* m_pSlots;     // +0x08
    s32             m_n10;         // +0x10
    s32             m_n14;         // +0x14
    s32             m_nCap;        // +0x18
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
        g_ShadowMgr_5CF.m_n10 = 0;
        g_ShadowMgr_5CF.m_n14 = 0x8028;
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
