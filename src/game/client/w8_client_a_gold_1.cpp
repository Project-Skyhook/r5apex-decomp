#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entity, leaf system, proxy, and render state helpers
// ---------------------------------------------------------------------------

struct IMemAlloc_G1W8;
struct IMemAllocVtbl_G1W8
{
    u8    pad_00[0x08];
    void* (*Alloc)(IMemAlloc_G1W8* pThis, u64 nSize);
};
struct IMemAlloc_G1W8
{
    IMemAllocVtbl_G1W8* vtbl;
};

extern "C" IMemAlloc_G1W8* CreateGlobalMemAlloc();
static IMemAlloc_G1W8* g_pMemAlloc;

struct Vec3G1W8
{
    float x, y, z;
};

struct GlobalVarsG1W8
{
    u8    pad_00[0x10];
    float curtime;           // +0x10
    u8    pad_14[0x0c];
    float interpolation_amt; // +0x20
};

struct IRenderableVtblG1W8
{
    u8  pad_00[0x68];
    s32 (*GetModelIndex)(void* pThis);  // +0x68
    u8  pad_70[0x78];
    s32 (*GetBody)(void* pThis);        // +0xe8
    u16 (*GetSkin)(void* pThis);        // +0xf0
};

struct IRenderableG1W8
{
    IRenderableVtblG1W8* vtbl;
};

struct ModelInfoG1W8;
struct ModelInfoVtblG1W8
{
    u8  pad_00[0x98];
    s32 (*Fn98)(ModelInfoG1W8* pThis, void* pModel, s32 a, u16 b, s32 c, s32 d); // +0x98
};
struct ModelInfoG1W8
{
    ModelInfoVtblG1W8* vtbl;
};

struct Ent61AG1W8;
struct Ent61AVtblG1W8
{
    u8        pad_00[0x40];
    Vec3G1W8* (*GetMins)(Ent61AG1W8* pThis);   // +0x40
    Vec3G1W8* (*GetMaxs)(Ent61AG1W8* pThis);   // +0x48
    u8        pad_50[0x2c0];
    s32       (*GetMode)(Ent61AG1W8* pThis, s32 neg1); // +0x310
    u8        (*GetFlag)(Ent61AG1W8* pThis);           // +0x318
};

struct Ent61AG1W8
{
    Ent61AVtblG1W8*  vtbl;
    u8               pad_08[0x08];
    IRenderableG1W8  m_Renderable; // +0x10
    u8               pad_18[0x30];
    void*            m_pModel;     // +0x48
    u8               pad_50[0xf0];
    Vec3G1W8         m_vec140;     // +0x140
    u8               pad_14c[0x5f5];
    u8               m_b741;       // +0x741
    u16              m_hSlot;      // +0x742
    u8               pad_744[0x225];
    u8               m_b969;       // +0x969
};

struct EntFlagSlotG1W8
{
    u8  pad_00[0x2c44];
};

struct EntFlagEntryG1W8
{
    u8  pad_00[0x04];
    u32 m_nFlags;
    u8  pad_08[0x08];
};

struct BBoxG1W8
{
    __m128 m_vBounds;  // +0x00 (min.x, max.x, min.y, max.y)
    float  m_flArea;   // +0x10
    float  m_flScale;  // +0x14
    s32    m_nDepth;   // +0x18
    float  m_flCost;   // +0x1c
    u8     m_b20;      // +0x20
    u8     m_b21;      // +0x21
};

struct JobSlotG1W8
{
    void*       pFunc;
    u64         u08;
    u64         u10;
    u64         u18;
    const char* pszName;
    u64         u28;
    u32         u30;
    u8          b34;
    u8          pad_35[0x0b];
    u64         u40;
    u8          pad_48[0x38];
};

struct JobMgrG1W8
{
    u8          pad_00[0x10];
    u64         nMask;   // +0x10
    u8          pad_18[0x1f];
    volatile s8 nNextId; // +0x37
};

struct InterpStateG1W8
{
    u8    pad_00[0xb98];
    float m_flStartA;  // +0xb98
    float m_flEndA;    // +0xb9c
    float m_flT0A;     // +0xba0
    float m_flT1A;     // +0xba4
    u8    m_bActive;   // +0xba8
    u8    pad_ba9[0x03];
    float m_flStartB;  // +0xbac
    float m_flEndB;    // +0xbb0
    float m_flT0B;     // +0xbb4
    float m_flT1B;     // +0xbb8
};

struct VehicleG1W8
{
    u8       pad_00[0x7fc];
    u8       m_b7FC;     // +0x7fc
    u8       pad_7fd[0xb83];
    Vec3G1W8 m_vec1380;  // +0x1380
};

struct CopyObjG1W8
{
    char   m_szA[0x40];  // +0x00
    char   m_szB[0x40];  // +0x40
    u8     m_b80;        // +0x80
    u8     pad_81;
    u8     m_b82;        // +0x82
    u8     pad_83;
    s32    m_n84;        // +0x84
    s32    m_n88;        // +0x88
    __m128 m_v8C;        // +0x8c (unaligned)
    s32    m_n9C;        // +0x9c
    __m128 m_vA0;        // +0xa0 (unaligned)
};

struct AllocObj5D7G1W8
{
    void** vtbl;       // +0x00
    u64    m_u08;      // +0x08
    s16    m_w10;      // +0x10
    u16    pad_12;
    s32    m_n14;      // +0x14
    u8     m_Sub18[0x10]; // +0x18
};

struct SaveState75AG1W8
{
    u8     pad_00[0x100];
    __m128 m_v100; // +0x100
    __m128 m_v110; // +0x110
    __m128 m_v120; // +0x120
    __m128 m_v130; // +0x130
    __m128 m_v140; // +0x140
    __m128 m_v150; // +0x150
    __m128 m_v160; // +0x160
    __m128 m_v170; // +0x170
    __m128 m_v180; // +0x180
};

struct StrSysG1W8;
struct StrSysVtblG1W8
{
    u8   pad_00[0xa18];
    void (*GetName)(StrSysG1W8* pThis, const char* pszKey, s32 a, s32 b, char* pOut, s32 outLen, u64 zero); // +0xa18
};
struct StrSysG1W8
{
    StrSysVtblG1W8* vtbl;
};

struct Shared5FCG1W8
{
    u8  pad_00[0x8e4];
    u16 m_hReg;  // +0x8e4
    u8  pad_8e6[0x9ee];
    u8  m_b12D4; // +0x12d4
};

struct Shared5FCListG1W8
{
    u8             pad_00[0x180038];
    Shared5FCG1W8* m_ppList[1];
};

struct ProgressWithFracG1W8
{
    u8 pad_00[0x20];
    u8 m_Input[0x18]; // +0x20
};

extern "C"
{
    extern ModelInfoG1W8*   g_pModelInfo_61A420;
    extern u8               g_EntFlagsRaw_61A4D0[];
    extern GlobalVarsG1W8*  g_pGlobals_5FC610;
    extern JobMgrG1W8       g_JobMgr_5C6670;
    extern JobSlotG1W8      g_JobSlots_5C6670[];
    extern u8               g_JobId_5C6670;
    extern void*            g_Vtbl_5D73C0[];
    extern const char       g_szEmpty_5D73C0[];
    extern StrSysG1W8*      g_pStrSys_68C2A0;
    extern char             g_szBuf_68C2A0[0x100];
    extern volatile s32     g_nRegIdx_5FCD00;
    extern Shared5FCListG1W8 g_RegList_5FCD00;

    void LeafJob_5C6670();
    void Warn_5FC610(const char* msg);
    void Vehicle_5F5B30(VehicleG1W8* pThis, Vec3G1W8* pOut);
    void SubInit_5D73C0(void* pSub, const char* pszStr);
    void CallState_75AC40(SaveState75AG1W8* pThis);
    void Shared_61E8E0(void* pSub);
    bool ProxyInit_723C10(void* pInput, void* pMat, void* pKV, const char* pszName, bool bFlag, float flDef);
    bool ProxyFin_723C10(ProgressWithFracG1W8* pThis, void* pMat, void* pKV, s32 nType);
}

extern "C" {

// @decomp va=0x14061a630 symbol=Ent_GetBounds_61A630 status=cleaned name=shared_vfunc_61a630 subsys=client_entities
bool Ent_GetBounds_61A630(Ent61AG1W8* pThis, s32 unused, Vec3G1W8* pMins, Vec3G1W8* pMaxs)
{
    const Vec3G1W8* pMin = pThis->vtbl->GetMins(pThis);
    pMins->x = pMin->x;
    pMins->y = pMin->y;
    pMins->z = pMin->z;
    const Vec3G1W8* pMax = pThis->vtbl->GetMaxs(pThis);
    pMaxs->x = pMax->x;
    pMaxs->y = pMax->y;
    pMaxs->z = pMax->z;
    return true;
}

// @decomp va=0x1405d73c0 symbol=AllocObj_5D73C0 status=cleaned name=sub_1405d73c0 subsys=client_entities
AllocObj5D7G1W8* AllocObj_5D73C0()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    AllocObj5D7G1W8* p = static_cast<AllocObj5D7G1W8*>(g_pMemAlloc->vtbl->Alloc(g_pMemAlloc, 0x28));
    if (p)
    {
        p->vtbl = g_Vtbl_5D73C0;
        p->m_u08 = 0;
        p->m_n14 = 9;
        p->m_w10 = -1;
        SubInit_5D73C0(p->m_Sub18, g_szEmpty_5D73C0);
        return p;
    }
    return nullptr;
}

// @decomp va=0x14068c2a0 symbol=GetLocalizedStr_68C2A0 status=cleaned name=sub_14068c2a0 subsys=client_entities
const char* GetLocalizedStr_68C2A0()
{
    if (!g_szBuf_68C2A0[0])
        g_pStrSys_68C2A0->vtbl->GetName(g_pStrSys_68C2A0, "#UNCONNECTED_PLAYER_NAME", 0, 0, g_szBuf_68C2A0, 0x100, 0);
    return g_szBuf_68C2A0;
}

// @decomp va=0x140723c10 symbol=CProgressBarWithFracProxy_vfunc0_W8 status=cleaned name=CProgressBarWithFracProxy::vfunc_0 subsys=client_entities
bool CProgressBarWithFracProxy_vfunc0_W8(ProgressWithFracG1W8* pThis, void* pMat, void* pKV)
{
    if (!ProxyInit_723C10(pThis->m_Input, pMat, pKV, "fraction", true, 1.0f))
        return false;
    return ProxyFin_723C10(pThis, pMat, pKV, 6);
}

} // extern "C"
