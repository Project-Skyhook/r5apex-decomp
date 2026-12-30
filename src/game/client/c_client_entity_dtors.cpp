// Client entity, HUD panel, and Squirrel table destructors and cleanup helpers.
#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <string.h>

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};
static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity scalar deleting destructors
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_ED1()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct EntBaseVtbls_ED1
{
    void* vtbl0; // +0x00
    u64   pad08; // +0x08
    void* vtbl1; // +0x10
    void* vtbl2; // +0x18
    void* vtbl3; // +0x20
    void* vtbl4; // +0x28
};

struct GlobalVecPtr_ED1
{
    void** m_pMemory; // +0x00
    s64    m_nAlloc;  // +0x08
    s64    m_nGrow;   // +0x10
    s32    m_Size;    // +0x18
};

struct CamEnt_ED1 : EntBaseVtbls_ED1
{
    u8          pad_30[0x9d0];
    CamEnt_ED1* m_pNext; // +0xa00
    u8          pad_a08[0x84];
    s32         m_nIdxB; // +0xa8c
    s32         m_nIdxA; // +0xa90
    s32         m_nPad;  // +0xa94
    s32         m_nZero; // +0xa98
};

struct WeaponCloneOwner_ED1
{
    u8    pad_00[0x2a80];
    void* m_pClone; // +0x2a80
};

struct WeaponClone_ED1 : EntBaseVtbls_ED1
{
    u8                    pad_30[0x1308];
    WeaponCloneOwner_ED1* m_pOwner; // +0x1338
};

struct EntHandle_ED1
{
    u32 m_Index;
};

struct EntEntry_ED1
{
    void* m_pEnt;
    s32   m_Serial;
    u8    pad[0x14];
};

struct SoundscapeEnt_ED1 : EntBaseVtbls_ED1
{
    u8    pad_30[0xa70];
    void* m_pHandle; // +0xaa0
};

struct SubSysED1
{
    void* vtbl;
    void  (*Remove)(void* pSys, void* pHandle);
};

struct FogVolEnt_ED1 : EntBaseVtbls_ED1
{
    u8    pad_30[0x9d0];
    void* m_pHandle; // +0xa00
};

struct TriggerMoveEnt_ED1 : EntBaseVtbls_ED1
{
    u8                  pad_30[0xa50];
    TriggerMoveEnt_ED1* m_pNext; // +0xa80
};

struct DissolveChild_ED1
{
    u8  pad_00[0xa8];
    u16 m_wA8;  // +0xa8
    u8  pad_aa[0x16];
    u32 m_nC0;  // +0xc0
    u8  pad_c4[0x88];
    u32 m_n14C; // +0x14c
    s32 m_n150; // +0x150
};

struct DissolveEnt_ED1 : EntBaseVtbls_ED1
{
    u8                 pad_30[0xa28];
    DissolveChild_ED1* m_pChild; // +0xa58
};

#define DECL_VTBLS(tag) \
    extern void* g_Vt_##tag##_0[]; \
    extern void* g_Vt_##tag##_1[]; \
    extern void* g_Vt_##tag##_2[]; \
    extern void* g_Vt_##tag##_3[]; \
    extern void* g_Vt_##tag##_4[]

#define SET_VTBLS(p, tag) \
    (p)->vtbl0 = g_Vt_##tag##_0; \
    (p)->vtbl1 = g_Vt_##tag##_1; \
    (p)->vtbl2 = g_Vt_##tag##_2; \
    (p)->vtbl3 = g_Vt_##tag##_3; \
    (p)->vtbl4 = g_Vt_##tag##_4

extern "C"
{
    void EntBaseDtor_616890(void* pThis);
    void EntBaseDtor_5EB920(void* pThis);
    void EntBaseDtor_5DD520(void* pThis);
    void FreeSized_1B3280(void* pThis, size_t sz);

    DECL_VTBLS(68F);
    DECL_VTBLS(62C);
    DECL_VTBLS(6D8);
    DECL_VTBLS(5E0);
    DECL_VTBLS(63D);
    DECL_VTBLS(6D6);
    DECL_VTBLS(6C8);
    DECL_VTBLS(638);
    DECL_VTBLS(690);
    DECL_VTBLS(68D);

    extern u8              g_CamFlagsA_68F[];
    extern u8              g_CamFlagsB_68F[];
    extern CamEnt_ED1*     g_pCamHead_68F;

    extern GlobalVecPtr_ED1 g_Vec_62C;
    extern GlobalVecPtr_ED1 g_Vec_6D8;
    extern GlobalVecPtr_ED1 g_Vec_5E0;

    extern EntHandle_ED1   g_hDrone_63D;
    extern EntEntry_ED1    g_EntList_63D[];
    extern float           g_flDroneTime_63D;

    extern TriggerMoveEnt_ED1* g_pTriggerHead_6D6;
    extern SubSysED1       g_SoundSys_6C8;
    extern SubSysED1       g_FogSys_638;
    extern void*           g_pPostProcess_690;
    extern void*           g_pPlayerResource_68D;
}

static __forceinline void FastRemovePtr_ED1(GlobalVecPtr_ED1* pVec, void* pEnt)
{
    s32 count = pVec->m_Size;
    s32 i = 0;
    if (count <= 0)
        return;
    void** pArr = pVec->m_pMemory;
    void** pCur = pArr;
    while (*pCur != pEnt)
    {
        ++i;
        ++pCur;
        if (i >= count)
            return;
    }
    if (i == -1)
        return;
    if (count <= 0)
        return;
    if (i != count - 1)
        pArr[i] = pArr[count - 1];
    --pVec->m_Size;
}

extern "C" {

// @decomp va=0x1406c8750 symbol=CTriggerSoundscape_vfunc1_W8 status=cleaned name=C_TriggerSoundscape::vfunc_1 subsys=client_entities
void* CTriggerSoundscape_vfunc1_W8(SoundscapeEnt_ED1* pThis, u32 flags)
{
    SET_VTBLS(pThis, 6C8);
    if (pThis->m_pHandle)
        g_SoundSys_6C8.Remove(&g_SoundSys_6C8, pThis->m_pHandle);
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_ED1()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xb80);
    }
    return pThis;
}

// @decomp va=0x140638240 symbol=CFogVolume_vfunc1_W8 status=cleaned name=C_FogVolume::vfunc_1 subsys=client_entities
void* CFogVolume_vfunc1_W8(FogVolEnt_ED1* pThis, u32 flags)
{
    SET_VTBLS(pThis, 638);
    if (pThis->m_pHandle)
        g_FogSys_638.Remove(&g_FogSys_638, pThis->m_pHandle);
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_ED1()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xa40);
    }
    return pThis;
}

// @decomp va=0x140690c00 symbol=CPostProcessController_vfunc1_W8 status=cleaned name=C_PostProcessController::vfunc_1 subsys=client_entities
void* CPostProcessController_vfunc1_W8(EntBaseVtbls_ED1* pThis, u32 flags)
{
    SET_VTBLS(pThis, 690);
    if (g_pPostProcess_690 == pThis)
        g_pPostProcess_690 = nullptr;
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_ED1()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xa40);
    }
    return pThis;
}

// @decomp va=0x140631b70 symbol=CEntityDissolve_vfunc1_W8 status=cleaned name=C_EntityDissolve::vfunc_1 subsys=client_entities
void* CEntityDissolve_vfunc1_W8(DissolveEnt_ED1* pThis, u32 flags)
{
    DissolveChild_ED1* pChild = pThis->m_pChild;
    if (pChild && --pChild->m_n150 == 0 && (pChild->m_n14C & 2) && pChild->m_wA8 == 0)
        pChild->m_nC0 |= 1u;
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_ED1()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xa80);
    }
    return pThis;
}

} // extern "C"

#undef DECL_VTBLS
#undef SET_VTBLS

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity and HUD panel scalar deleting destructors
// ---------------------------------------------------------------------------

static __forceinline IMemAlloc* GetMemAlloc_ED2()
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

#undef DECL_VTBLS_ED2
#undef SET_VTBLS_ED2

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity & vgui destructors and table cleanup helpers
// ---------------------------------------------------------------------------

struct D1_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern D1_IMemAlloc* g_pD1MemAlloc;
extern "C" D1_IMemAlloc* D1_CreateGlobalMemAlloc(void);

static __forceinline void D1_FreeDirect(void* pMem)
{
    D1_IMemAlloc* a = g_pD1MemAlloc;
    if (!a)
    {
        a = D1_CreateGlobalMemAlloc();
        g_pD1MemAlloc = a;
    }
    a->Free(pMem);
}


struct D1_EntInfo
{
    void* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

struct D1_VecPtr
{
    void** m_pMemory;        // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10
    int m_Size;              // +0x18
};

struct D1_VecHandle
{
    u32* m_pMemory;          // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10
    int m_Size;              // +0x18
};

extern D1_EntInfo g_D1EntList[];
extern D1_VecPtr g_D1DecoyList;
extern D1_VecHandle g_D1WaypointList;

extern void* g_pD1Vtbl_Decoy0, *g_pD1Vtbl_Decoy10, *g_pD1Vtbl_Decoy18, *g_pD1Vtbl_Decoy20, *g_pD1Vtbl_Decoy28;
extern void* g_pD1Vtbl_Wp0, *g_pD1Vtbl_Wp10, *g_pD1Vtbl_Wp18, *g_pD1Vtbl_Wp20, *g_pD1Vtbl_Wp28;

extern "C" void D1_CleanupField8AD630(void* p);
extern "C" void D1_CleanupFieldFB3D80(void* p);
extern "C" void D1_DestroyDecoyBase(void* p);
extern "C" void D1_DestroyWaypointBase(void* p);


static __forceinline void* D1_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    D1_EntInfo* pInfo = &g_D1EntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}


struct D1_SQRefObj
{
    u32 m_uiType;       // +0x00
    u32 m_pad04;
    u32 m_uiRef;        // +0x08
};

struct D1_SQSharedState
{
    u8 pad_00[0x4050];
    u8 m_gcState;
};

struct D1_SQVM
{
    u8 pad_00[0x60];
    D1_SQSharedState* _sharedstate; // +0x60
};

struct D1_SQHandleHost
{
    u8 pad_00[0x08];
    D1_SQVM* m_pVM;     // +0x08
};

struct D1_Entry20
{
    u8 pad_00[0x18];
    D1_SQRefObj* m_pObj;// +0x18
};

struct D1_Entry18
{
    D1_SQRefObj* m_pObj;// +0x00
    u8 pad_08[0x10];
};

extern "C" void D1_SQRelease(D1_SQSharedState* ss, D1_SQRefObj* pObj);

extern D1_SQHandleHost* g_pD1SQHost;
extern D1_Entry18 g_D1GlobalEntries[9];

// @decomp va=0x1408ddef0 symbol=SQTable_ReleaseEntries8DDEF0 status=cleaned name=sub_1408ddef0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SQTable_ReleaseEntries8DDEF0(D1_SQHandleHost* host, D1_Entry20* entries, int count)
{
    if (!host)
        return;
    for (int i = 0; i < count; ++i)
    {
        D1_SQRefObj* pObj = entries[i].m_pObj;
        if (pObj)
        {
            if (pObj->m_uiType & 0x08000000u)
                D1_SQRelease((D1_SQSharedState*)&host->m_pVM->_sharedstate->m_gcState, pObj);
            operator_delete_sized(pObj, 0x10);
        }
        entries[i].m_pObj = nullptr;
    }
}

// @decomp va=0x1408de080 symbol=SQTable_ReleaseGlobalEntries8DE080 status=cleaned name=sub_1408de080 subsys=client_entities
extern "C" DECOMP_NOINLINE void SQTable_ReleaseGlobalEntries8DE080(void)
{
    D1_SQHandleHost* host = g_pD1SQHost;
    if (!host)
        return;
    for (int i = 0; i < 9; ++i)
    {
        D1_SQRefObj* pObj = g_D1GlobalEntries[i].m_pObj;
        if (pObj)
        {
            if (pObj->m_uiType & 0x08000000u)
                D1_SQRelease((D1_SQSharedState*)&host->m_pVM->_sharedstate->m_gcState, pObj);
            operator_delete_sized(pObj, 0x10);
        }
        g_D1GlobalEntries[i].m_pObj = nullptr;
    }
}

struct D1_VGuiAlloc
{
    void* vtbl;
};

static __forceinline void D1_FreePanel(void* p)
{
    extern D1_VGuiAlloc g_D1VGuiPanelPool;
    typedef void (__fastcall* FreeFn)(void*, void*);
    (*(FreeFn*)((u8*)g_D1VGuiPanelPool.vtbl + 0x10))(&g_D1VGuiPanelPool, p);
}

extern "C" void D1_ShutdownSubPanel473210(void* p);

extern void* g_pD1Vtbl_URLBtn;
extern void* g_pD1Vtbl_VControls;
extern void* g_pD1Vtbl_PlayerList;
extern void* g_pD1Vtbl_FlyoutMenu;
extern void* g_pD1Vtbl_FooterPanel;

extern "C" void D1_DestroyButtonBase(void* p);
extern "C" void D1_DestroySectionedListBase(void* p);
extern "C" void D1_DestroyPlayerListBase(void* p);
extern "C" void D1_DestroyFlyoutBase(void* p);
extern "C" void D1_DestroyFooterItem(void* p);
extern "C" void D1_DestroyFooterBase(void* p);

struct D1_IUnknownPanel
{
    void* vtbl;
};

struct D1_ISurface
{
    void* vtbl;
};

extern D1_ISurface* g_pD1MatSystemSurface;
extern void* g_pD1ActiveFlyout;

// @decomp va=0x1409256b0 symbol=vgui_URLButton_vfunc37 status=cleaned name=vgui::URLButton::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* vgui_URLButton_vfunc37(u8* self, u32 flags)
{
    void* pSub = *(void**)(self + 0x328);
    *(void**)self = &g_pD1Vtbl_URLBtn;
    if (pSub)
    {
        D1_ShutdownSubPanel473210(pSub);
        D1_FreePanel(pSub);
    }
    D1_DestroyButtonBase(self);
    if (flags & 1)
        operator_delete_sized(self, 0x340);
    return self;
}

// @decomp va=0x140926490 symbol=VControlsListPanel_vfunc37 status=cleaned name=VControlsListPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* VControlsListPanel_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_VControls;
    D1_IUnknownPanel* pChild = *(D1_IUnknownPanel**)(self + 0x3b8);
    typedef void (__fastcall* Fn)(void*);
    (*(Fn*)((u8*)pChild->vtbl + 0x2b0))(pChild);
    D1_DestroySectionedListBase(self);
    if (flags & 1)
        operator_delete_sized(self, 0x3c8);
    return self;
}

// @decomp va=0x140932c20 symbol=CPlayerList_vfunc37 status=cleaned name=CPlayerList::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPlayerList_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_PlayerList;
    typedef void (__fastcall* RemoveFn)(void*, void*, u32);
    D1_ISurface* pSurf = g_pD1MatSystemSurface;
    (*(RemoveFn*)((u8*)pSurf->vtbl + 0x120))(pSurf, *(void**)(self + 0x68), *(u16*)(self + 0x3e8));

    void* pSub = *(void**)(self + 0x3e0);
    if (pSub)
    {
        D1_ShutdownSubPanel473210(pSub);
        D1_FreePanel(pSub);
        *(void**)(self + 0x3e0) = nullptr;
    }
    D1_DestroyPlayerListBase(self);
    if (flags & 1)
        operator_delete_sized(self, 0x3f0);
    return self;
}

// @decomp va=0x14093b7b0 symbol=BaseModUI_FlyoutMenu_vfunc37 status=cleaned name=BaseModUI::FlyoutMenu::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* BaseModUI_FlyoutMenu_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_FlyoutMenu;
    if (g_pD1ActiveFlyout == self)
        g_pD1ActiveFlyout = nullptr;
    D1_DestroyFlyoutBase(self);
    if (flags & 1)
        operator_delete_sized(self, 0x510);
    return self;
}

// @decomp va=0x14093e3b0 symbol=BaseModUI_FooterPanel_vfunc37 status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* BaseModUI_FooterPanel_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_FooterPanel;
    u8* pItems = self + 0x9a0;
    for (int i = 0; i < 3; ++i)
    {
        pItems -= 0xd8;
        D1_DestroyFooterItem(pItems);
    }
    D1_DestroyFooterBase(self);
    if (flags & 1)
        operator_delete_sized(self, 0xa10);
    return self;
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client scalar deleting destructors & CUtlVector purge helpers
// ---------------------------------------------------------------------------

struct FF_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern FF_IMemAlloc* g_pFFMemAlloc;
extern "C" FF_IMemAlloc* FF_CreateGlobalMemAlloc(void);

static __forceinline void FF_FreeDirect(void* pMem)
{
    if (!g_pFFMemAlloc)
        g_pFFMemAlloc = FF_CreateGlobalMemAlloc();
    g_pFFMemAlloc->Free(pMem);
}

static __forceinline void FF_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            FF_IMemAlloc* a = g_pFFMemAlloc;
            if (!a)
            {
                a = FF_CreateGlobalMemAlloc();
                p = *ppMem;
                g_pFFMemAlloc = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

struct FF_VecPtr
{
    void** m_pMemory;       // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    int m_Size;             // +0x18
    int m_pad1c;
};

struct FF_EntInfo
{
    void* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

extern FF_VecPtr g_FFList786;
extern void* g_pFFVtbl_GRP0, *g_pFFVtbl_GRP10, *g_pFFVtbl_GRP18, *g_pFFVtbl_GRP20, *g_pFFVtbl_GRP28;
extern void* g_pFFGameRulesProxy;
extern void* g_pFFVtbl_GR0, *g_pFFVtbl_Base;
extern void* g_pFFVtbl_PS0, *g_pFFVtbl_PS10, *g_pFFVtbl_PS18, *g_pFFVtbl_PS20, *g_pFFVtbl_PS28;
extern FF_VecPtr g_FFPropList;
extern FF_EntInfo g_FFEntList[];
extern void* g_pFFVtbl_SND0, *g_pFFVtbl_SND10, *g_pFFVtbl_SND18, *g_pFFVtbl_SND20, *g_pFFVtbl_SND28;
extern void* g_pFFNetDataGlobal;
extern u8 g_FFMapFE[];

extern "C" void FF_Release786(void* p);
extern "C" void FF_FreeSized(void* p, size_t sz);
extern "C" void FF_DestroyBaseEntity(void* p);
extern "C" void FF_DestroyGameRulesBase(void* p);
extern "C" void FF_Destroy880Sub(void* p);
extern "C" void FF_DestroyPropBase(void* p);
extern "C" void FF_DestroySNDBase(void* p);
extern "C" void sub_140900000(void);
extern "C" void FF_Destroy90ASub(void* p);

// @decomp va=0x140786e60 symbol=FF_PurgeList786 status=cleaned name=FF_PurgeList786 subsys=client_entities
extern "C" DECOMP_NOINLINE void FF_PurgeList786(void)
{
    for (int i = 0; i < g_FFList786.m_Size; ++i)
        FF_Release786(g_FFList786.m_pMemory[i]);
    g_FFList786.m_Size = 0;
    FF_PurgeMemory((void**)&g_FFList786.m_pMemory, &g_FFList786.m_nAllocationCount, g_FFList786.m_nGrowSize);
}

// @decomp va=0x14082aee0 symbol=C_GameRulesProxy_vfunc1 status=cleaned name=C_GameRulesProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRulesProxy_vfunc1(u8* self, u32 flags)
{
    *(void**)(self + 0x00) = &g_pFFVtbl_GRP0;
    *(void**)(self + 0x10) = &g_pFFVtbl_GRP10;
    *(void**)(self + 0x18) = &g_pFFVtbl_GRP18;
    *(void**)(self + 0x20) = &g_pFFVtbl_GRP20;
    *(void**)(self + 0x28) = &g_pFFVtbl_GRP28;
    if (g_pFFGameRulesProxy == self)
        g_pFFGameRulesProxy = nullptr;
    FF_DestroyBaseEntity(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            FF_FreeDirect(self);
        else
            FF_FreeSized(self, 0xa00);
    }
    return self;
}

// @decomp va=0x14082b200 symbol=C_GameRules_vfunc10 status=cleaned name=C_GameRules::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRules_vfunc10(u8* self, u32 flags)
{
    *(void**)self = &g_pFFVtbl_GR0;
    FF_DestroyGameRulesBase(self);
    *(void**)self = &g_pFFVtbl_Base;
    FF_DestroyGameRulesBase(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            FF_FreeDirect(self);
        else
            FF_FreeSized(self, 0x98);
    }
    return self;
}

struct FF_VecRaw
{
    void* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    ~FF_VecRaw()
    {
        FF_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
        FF_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
    }
};

struct FF_Obj880
{
    void* vtbl;
    u8 pad[0x28];
    FF_VecRaw vec;
    ~FF_Obj880()
    {
        FF_Destroy880Sub(&vec);
        vec.~FF_VecRaw();
        vtbl = &g_pFFVtbl_Base;
        FF_DestroyGameRulesBase(this);
    }
};



// @decomp va=0x1408feba0 symbol=FF_DestroyMapFE status=cleaned name=FF_DestroyMapFE subsys=client_entities
extern "C" DECOMP_NOINLINE void FF_DestroyMapFE(void)
{
    sub_140900000();
    *(u16*)(g_FFMapFE + 0x1c) = 0xFFFF;
    FF_PurgeMemory((void**)g_FFMapFE, (s64*)(g_FFMapFE + 0x08), *(s64*)(g_FFMapFE + 0x10));
    *(u16*)(g_FFMapFE + 0x1e) = 0xFFFF;
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client CUtlMemory/CUtlVector purge & destructor helpers
// ---------------------------------------------------------------------------

struct MP_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern MP_IMemAlloc* g_pMPMemAlloc;
extern "C" MP_IMemAlloc* MP_CreateGlobalMemAlloc(void);

static __forceinline void MP_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            MP_IMemAlloc* a = g_pMPMemAlloc;
            if (!a)
            {
                a = MP_CreateGlobalMemAlloc();
                p = *ppMem;
                g_pMPMemAlloc = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

extern void* g_pMPBaseVtbl883;
extern void* g_pMPBaseVtbl911;
extern "C" void MP_DestroyBase883(void* self);
extern "C" void MP_DestroyBase8B6(void* self);

struct MP_Obj911
{
    void* vtbl;
    void* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    int m_Size;
    ~MP_Obj911()
    {
        vtbl = &g_pMPBaseVtbl911;
        m_Size = 0;
        MP_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
        MP_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
    }
};


// @decomp va=0x140883cf0 symbol=MP_DestroyObj883 status=cleaned name=MP_DestroyObj883 subsys=client_entities
extern "C" DECOMP_NOINLINE void MP_DestroyObj883(u8* self)
{
    *(int*)(self + 0x30) = 0;
    MP_PurgeMemory((void**)(self + 0x18), (s64*)(self + 0x20), *(s64*)(self + 0x28));
    MP_PurgeMemory((void**)(self + 0x18), (s64*)(self + 0x20), *(s64*)(self + 0x28));
    *(void**)self = &g_pMPBaseVtbl883;
    MP_DestroyBase883(self);
}

// @decomp va=0x1408b66d0 symbol=MP_DestroyObj8B6 status=cleaned name=MP_DestroyObj8B6 subsys=client_entities
extern "C" DECOMP_NOINLINE void MP_DestroyObj8B6(u8* self)
{
    *(u64*)(self + 0x170) = 0;
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_DestroyBase8B6(self);
}

// @decomp va=0x1408b8420 symbol=MP_DestroyObj8B8 status=cleaned name=MP_DestroyObj8B8 subsys=client_entities
extern "C" DECOMP_NOINLINE void MP_DestroyObj8B8(u8* self)
{
    *(int*)(self + 0xe8) = 0;
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_DestroyBase8B6(self);
}

struct MP_VecHeader
{
    void* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    int m_Size;             // +0x18
    int m_pad1c;
};

extern MP_VecHeader g_MPVecList;

// ===========================================================================
// Client entity scalar deleting destructors (0x140680000..0x140780000).

namespace ClientEntityDtorsA
{

extern "C" IMemAlloc* g_pMemAlloc;

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void* g_vtbl_68f5e0_0[];
extern "C" void* g_vtbl_68f5e0_1[];
extern "C" void* g_vtbl_68f5e0_2[];
extern "C" void* g_vtbl_68f5e0_3[];
extern "C" void* g_vtbl_68f5e0_4[];
extern "C" void* g_head_68f5e0;
extern "C" u8 g_flagsA_68f5e0[];
extern "C" u8 g_flagsB_68f5e0[];

extern "C" void* g_vtbl_6d8f10_0[];
extern "C" void* g_vtbl_6d8f10_1[];
extern "C" void* g_vtbl_6d8f10_2[];
extern "C" void* g_vtbl_6d8f10_3[];
extern "C" void* g_vtbl_6d8f10_4[];

struct PtrVec
{
    void** m_pMemory;
    s64    m_nAllocationCount;
    s64    m_nGrowSize;
    s32    m_Size;
};
extern "C" PtrVec g_list_6d8f10;

extern "C" void BaseEntityDtor_140616890(void* self);
extern "C" void FreeSized_1401B3280(void* p, size_t sz);

struct Ent68F5E0
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0x9d0];
    Ent68F5E0* m_pNext;
    u8     padA08[0x84];
    s32    m_idxB;
    s32    m_idxA;
    s32    m_idxA2;
    s32    m_stateA;
    u8     padA9C[0x24];
};
static_assert(sizeof(Ent68F5E0) == 0xac0, "Ent68F5E0");

struct Ent6D8F10
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0xa90];
};
static_assert(sizeof(Ent6D8F10) == 0xac0, "Ent6D8F10");

static FORCEINLINE void UnlinkEnt68F5E0(Ent68F5E0* self)
{
    Ent68F5E0** ppCur = reinterpret_cast<Ent68F5E0**>(&g_head_68f5e0);
    while (*ppCur)
    {
        if (*ppCur == self)
        {
            *ppCur = (*ppCur)->m_pNext;
            return;
        }
        ppCur = &(*ppCur)->m_pNext;
    }
}

static FORCEINLINE void* FinishScalarDelete(void* self, u32 flags, size_t sz)
{
    BaseEntityDtor_140616890(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetMemAlloc()->Free(self);
        else
            FreeSized_1401B3280(self, sz);
    }
    return self;
}

} // namespace ClientEntityDtorsA
namespace ClientEntityDtorsA
{

extern "C" {

// @decomp va=0x14068f5e0 symbol=Ent68F5E0_ScalarDeletingDtor_14068F5E0 status=cleaned name=ClientEnt_68F5E0::ScalarDeletingDtor subsys=client_entities
DECOMP_NOINLINE void* Ent68F5E0_ScalarDeletingDtor_14068F5E0(Ent68F5E0* self, u32 flags)
{
    self->v0 = g_vtbl_68f5e0_0;
    self->v1 = g_vtbl_68f5e0_1;
    self->v2 = g_vtbl_68f5e0_2;
    self->v3 = g_vtbl_68f5e0_3;
    self->v4 = g_vtbl_68f5e0_4;
    if (self->m_idxA != -1)
        g_flagsA_68f5e0[self->m_idxA] = 0;
    self->m_idxA = -1;
    self->m_idxA2 = -1;
    self->m_stateA = 0;
    if (self->m_idxB != -1)
    {
        g_flagsB_68f5e0[self->m_idxB] = 0;
        self->m_idxB = -1;
    }
    UnlinkEnt68F5E0(self);
    return FinishScalarDelete(self, flags, sizeof(Ent68F5E0));
}

// @decomp va=0x1406d8f10 symbol=Ent6D8F10_ScalarDeletingDtor_1406D8F10 status=cleaned name=ClientEnt_6D8F10::ScalarDeletingDtor subsys=client_entities
DECOMP_NOINLINE void* Ent6D8F10_ScalarDeletingDtor_1406D8F10(Ent6D8F10* self, u32 flags)
{
    self->v0 = g_vtbl_6d8f10_0;
    self->v1 = g_vtbl_6d8f10_1;
    self->v2 = g_vtbl_6d8f10_2;
    self->v3 = g_vtbl_6d8f10_3;
    self->v4 = g_vtbl_6d8f10_4;
    for (s32 i = 0; i < g_list_6d8f10.m_Size; ++i)
    {
        if (g_list_6d8f10.m_pMemory[i] == self)
        {
            if (i != -1 && g_list_6d8f10.m_Size > 0)
            {
                s32 last = g_list_6d8f10.m_Size - 1;
                if (i != last)
                    g_list_6d8f10.m_pMemory[i] = g_list_6d8f10.m_pMemory[last];
                --g_list_6d8f10.m_Size;
            }
            break;
        }
    }
    return FinishScalarDelete(self, flags, sizeof(Ent6D8F10));
}

} // extern "C"
} // namespace ClientEntityDtorsA

// ===========================================================================
// Additional client entity scalar deleting destructor (0x140680000..0x140780000).

namespace ClientEntityDtorsB
{

extern "C" IMemAlloc* g_pMemAlloc;

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void BaseEntityDtor_140616890(void* self);
extern "C" void FreeSized_1401B3280(void* p, size_t sz);
extern "C" void UnregisterFlag_140B34440(void* mgr, void* flagsPtr);

extern "C" void* g_vtbl_6d70b0_0[];
extern "C" void* g_vtbl_6d70b0_1[];
extern "C" void* g_vtbl_6d70b0_2[];
extern "C" void* g_vtbl_6d70b0_3[];
extern "C" void* g_vtbl_6d70b0_4[];

struct MgrRoot
{
    u8 pad0[8];
    struct Inner
    {
        u8 pad0[0x60];
        u8* sub;
    }* inner;
};
extern "C" MgrRoot* g_pMgrRoot_6d70b0;

struct Ent6D70B0
{
    void** v0;
    u64    pad08;
    void** v1;
    void** v2;
    void** v3;
    void** v4;
    u8     pad30[0xab8];
    u32    m_flags;
    u8     padAEC[0x14];
};
static_assert(sizeof(Ent6D70B0) == 0xb00, "Ent6D70B0");

static FORCEINLINE void* FinishScalarDelete(void* self, u32 flags, size_t sz)
{
    BaseEntityDtor_140616890(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetMemAlloc()->Free(self);
        else
            FreeSized_1401B3280(self, sz);
    }
    return self;
}

} // namespace ClientEntityDtorsB
namespace ClientEntityDtorsB
{

extern "C" {

// @decomp va=0x1406d70b0 symbol=Ent6D70B0_ScalarDeletingDtor_1406D70B0 status=cleaned name=ClientEnt_6D70B0::ScalarDeletingDtor subsys=client_entities
DECOMP_NOINLINE void* Ent6D70B0_ScalarDeletingDtor_1406D70B0(Ent6D70B0* self, u32 flags)
{
    void* flagsPtr = &self->m_flags;
    self->v0 = g_vtbl_6d70b0_0;
    self->v1 = g_vtbl_6d70b0_1;
    self->v2 = g_vtbl_6d70b0_2;
    self->v3 = g_vtbl_6d70b0_3;
    self->v4 = g_vtbl_6d70b0_4;
    if (*static_cast<u32*>(flagsPtr) & 0x8000000)
        UnregisterFlag_140B34440(g_pMgrRoot_6d70b0->inner->sub + 0x4050, flagsPtr);
    return FinishScalarDelete(self, flags, sizeof(Ent6D70B0));
}

} // extern "C"
} // namespace ClientEntityDtorsB
