#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entity and HUD panel scalar deleting destructors
// ---------------------------------------------------------------------------

struct IMemAlloc_ED2
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_ED2* g_pMemAlloc;
extern "C" IMemAlloc_ED2* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_ED2* GetMemAlloc_ED2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem64_ED2
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_ED2()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec64_ED2
{
    UtlMem64_ED2 m_Memory; // +0x00
    s32          m_Size;   // +0x18

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct EntBaseVtbls_ED2
{
    void* vtbl0; // +0x00
    u64   pad08; // +0x08
    void* vtbl1; // +0x10
    void* vtbl2; // +0x18
    void* vtbl3; // +0x20
    void* vtbl4; // +0x28
};

struct GlobalVecPtr_ED2
{
    void** m_pMemory; // +0x00
    s64    m_nAlloc;  // +0x08
    s64    m_nGrow;   // +0x10
    s32    m_Size;    // +0x18
};

struct TeamEnt_ED2 : EntBaseVtbls_ED2
{
    u8           pad_30[0x9e8];
    UtlVec64_ED2 m_Vec; // +0xa18
};

struct RopeNode_ED2
{
    void* m_pEnt;
    u32   m_Pad08;
    s32   m_nNext; // +0x0c
};

struct RopeList_ED2
{
    RopeNode_ED2* m_pNodes; // +0x00
    u8            pad_08[0x10];
    s32           m_nHead;  // +0x18
    u8            pad_1c[0x04];
    s32           m_nFree;  // +0x20
};

struct RopeObj_ED2;
struct RopeObjVtbl_ED2
{
    u8   pad_00[0x68];
    void (*Release)(RopeObj_ED2* pThis); // +0x68
};
struct RopeObj_ED2
{
    RopeObjVtbl_ED2* vtbl;
};

struct RopeEnt_ED2 : EntBaseVtbls_ED2
{
    u8           pad_30[0xe28];
    RopeObj_ED2* m_pObj; // +0xe58
};

struct HudMsg_ED2
{
    void*        vtbl0;        // +0x00
    u8           pad_08[0x48];
    void*        vtbl1;        // +0x50
    u8           pad_58[0x270];
    void*        vtbl2;        // +0x2c8
    u8           pad_2d0[0x210];
    UtlVec64_ED2 m_Vec;        // +0x4e0
};

struct HudMenu_ED2
{
    u8           pad_00[0x50];
    u8           m_Panel;      // +0x50
    u8           pad_51[0x27f];
    UtlVec64_ED2 m_Vec;        // +0x2d0
};

struct PlayerVeh_ED2 : EntBaseVtbls_ED2
{
    u8  pad_30[0x1314];
    u32 m_h1344; // +0x1344
    u32 m_h1348; // +0x1348
};

struct ColorCorrEnt_ED2 : EntBaseVtbls_ED2
{
    u8    pad_30[0xb18];
    void* m_pHandle; // +0xb48
};

struct GibEnt_ED2 : EntBaseVtbls_ED2
{
    u8 pad_30[0x154];
    u8 m_b184; // +0x184
};

struct GibList_ED2
{
    s32   m_nCount;     // +0x00
    u32   m_pad04;      // +0x04
    void* m_pEnts[512]; // +0x08
};

struct TrigCylEnt_ED2 : EntBaseVtbls_ED2
{
    u8  pad_30[0xab8];
    u32 m_nFlags; // +0xae8
};

struct TrigSysInner_ED2
{
    u8 pad_00[0x60];
    u8* m_pObj; // +0x60
};

struct TrigSys_ED2
{
    u8                pad_00[0x08];
    TrigSysInner_ED2* m_pInner; // +0x08
};

struct SubPanel_ED2;
struct SubPanelVtbl_ED2
{
    u8   pad_00[0x128];
    void (*Destroy)(SubPanel_ED2* pThis, s32 flags); // +0x128
};
struct SubPanel_ED2
{
    SubPanelVtbl_ED2* vtbl;
};

struct HudSubtitles_ED2
{
    void*         vtbl0;   // +0x00
    u8            pad_08[0x48];
    void*         vtbl1;   // +0x50
    u8            pad_58[0x2d0];
    SubPanel_ED2* m_pSub;  // +0x328
};

struct BaseCC_ED2
{
    u8  pad_00[0x1768];
    u32 m_h1768; // +0x1768
    u32 m_h176c; // +0x176c
    u8  pad_1770[0x08];
    u32 m_h1778; // +0x1778
};

struct CaptionProxy_ED2
{
    void* vtbl0; // +0x00
    u8    pad_08[0x48];
    void* vtbl1; // +0x50
};

#define DECL_VTBLS_ED2(tag) \
    extern void* g_Vt_##tag##_0[]; \
    extern void* g_Vt_##tag##_1[]; \
    extern void* g_Vt_##tag##_2[]; \
    extern void* g_Vt_##tag##_3[]; \
    extern void* g_Vt_##tag##_4[]

#define SET_VTBLS_ED2(p, tag) \
    (p)->vtbl0 = g_Vt_##tag##_0; \
    (p)->vtbl1 = g_Vt_##tag##_1; \
    (p)->vtbl2 = g_Vt_##tag##_2; \
    (p)->vtbl3 = g_Vt_##tag##_3; \
    (p)->vtbl4 = g_Vt_##tag##_4

extern "C"
{
    void EntBaseDtor_616890(void* pThis);
    void EntBaseDtor_5EB920(void* pThis);
    void FreeSized_1B3280(void* pThis, size_t sz);
    void PanelDtor_4C3050(void* pPanel);
    void PanelDtor_49E930(void* pPanel);
    void HudBaseDtor_6F0B70(void* pThis);
    void HandleDtor_8AD630(void* pHandle);
    void RopeUnlink_7118C0(RopeList_ED2* pList, s32 idx);
    void ColorCorrRemove_5AB110(void* pSys, void* pHandle);
    void GibCleanup_7D76A0(void* pThis);
    void TrigCylRemove_B34440(void* pSys, void* pFlags);

    DECL_VTBLS_ED2(6CD);
    DECL_VTBLS_ED2(6C3);
    DECL_VTBLS_ED2(6E0);
    DECL_VTBLS_ED2(62C0);
    DECL_VTBLS_ED2(63B);
    DECL_VTBLS_ED2(6D7);

    extern void* g_Vt_725_0[];
    extern void* g_Vt_725_1[];
    extern void* g_Vt_725_2[];
    extern void* g_pHudMsg_725;

    extern void* g_Vt_6FA_0[];
    extern void* g_Vt_6FA_1[];

    extern void* g_Vt_6F5M_0[];
    extern void* g_Vt_6F5M_1[];
    extern void* g_Vt_6F5S_0[];
    extern void* g_Vt_6F5S_1[];

    extern GlobalVecPtr_ED2 g_Teams_6CD;
    extern RopeList_ED2     g_RopeList_6C3;
    extern GlobalVecPtr_ED2 g_Ropes_6C3;
    extern GlobalVecPtr_ED2 g_Vehs_6E0;
    extern u8               g_ColorCorrSys_62C0[];
    extern GlobalVecPtr_ED2 g_ColorCorrs_62C0;
    extern GibList_ED2      g_GibList_63B;
    extern TrigSys_ED2*     g_pTrigSys_6D7;
}

static __forceinline void FastRemovePtr_ED2(GlobalVecPtr_ED2* pVec, void* pEnt)
{
    s32 count = pVec->m_Size;
    if (count <= 0)
        return;
    void** pArr = pVec->m_pMemory;
    s32 i = 0;
    for (; i < count; ++i)
    {
        if (pArr[i] == pEnt)
            goto found;
    }
    return;
found:
    if (i == -1)
        return;
    if (count <= 0)
        return;
    if (i != count - 1)
        pArr[i] = pArr[count - 1];
    --pVec->m_Size;
}

static __forceinline void* FreeEnt_ED2(void* pThis, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_ED2()->Free(pThis);
        else
            FreeSized_1B3280(pThis, sz);
    }
    return pThis;
}

extern "C" {

// @decomp va=0x1407246a0 symbol=CHudMenu_vfunc0_W8 status=cleaned name=CHudMenu::vfunc_0 subsys=client_entities
void* CHudMenu_vfunc0_W8(HudMenu_ED2* pThis, u32 flags)
{
    pThis->m_Vec.Destroy();
    PanelDtor_4C3050(&pThis->m_Panel);
    HudBaseDtor_6F0B70(pThis);
    return FreeEnt_ED2(pThis, flags, 0x368);
}

// @decomp va=0x1406fa820 symbol=CHudSubtitles_vfunc0_W8 status=cleaned name=CHudSubtitles::vfunc_0 subsys=client_entities
void* CHudSubtitles_vfunc0_W8(HudSubtitles_ED2* pThis, u32 flags)
{
    pThis->vtbl0 = g_Vt_6FA_0;
    pThis->vtbl1 = g_Vt_6FA_1;
    if (pThis->m_pSub)
        pThis->m_pSub->vtbl->Destroy(pThis->m_pSub, 1);
    pThis->m_pSub = nullptr;
    PanelDtor_49E930(&pThis->vtbl1);
    HudBaseDtor_6F0B70(pThis);
    return FreeEnt_ED2(pThis, flags, 0x338);
}

// @decomp va=0x1406f5890 symbol=HudCloseCaptionMPPositioningProxy_vfunc0_W8 status=cleaned name=HudCloseCaptionMPPositioningProxy::vfunc_0 subsys=client_entities
void* HudCloseCaptionMPPositioningProxy_vfunc0_W8(CaptionProxy_ED2* pThis, u32 flags)
{
    pThis->vtbl0 = g_Vt_6F5M_0;
    pThis->vtbl1 = g_Vt_6F5M_1;
    PanelDtor_4C3050(&pThis->vtbl1);
    HudBaseDtor_6F0B70(pThis);
    return FreeEnt_ED2(pThis, flags, 0x2d0);
}

// @decomp va=0x1406f54e0 symbol=HudCloseCaptionSPPositioningProxy_vfunc0_W8 status=cleaned name=HudCloseCaptionSPPositioningProxy::vfunc_0 subsys=client_entities
void* HudCloseCaptionSPPositioningProxy_vfunc0_W8(CaptionProxy_ED2* pThis, u32 flags)
{
    pThis->vtbl0 = g_Vt_6F5S_0;
    pThis->vtbl1 = g_Vt_6F5S_1;
    PanelDtor_4C3050(&pThis->vtbl1);
    HudBaseDtor_6F0B70(pThis);
    return FreeEnt_ED2(pThis, flags, 0x2d0);
}

} // extern "C"
