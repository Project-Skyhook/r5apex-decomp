#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity scalar deleting destructors
// ---------------------------------------------------------------------------

struct IMemAlloc_ED1
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_ED1* g_pMemAlloc;
extern "C" IMemAlloc_ED1* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_ED1* GetMemAlloc_ED1()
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
