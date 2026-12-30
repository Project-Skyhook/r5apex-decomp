#include "tier0/platform.h"

// ============================================================================
// Source Engine Color Correction System & Related Subsystems
// ============================================================================

extern "C" void LoadVideoDefaults_1403BA850(void* tbl);
extern "C" void SQTable_Release(void* tbl, int flags);
extern "C" void operator_delete_sized(void* ptr, size_t size);

extern "C" void* g_CColorCorrectionRegen_vftable;

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct VTableHolder
{
    void* vtable;
};

struct color24
{
    uint8 r;
    uint8 g;
    uint8 b;
};
static_assert(sizeof(color24) == 3, "color24 size");

class IColorCorrectionMgr
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0;
    virtual int AddLookup(const char* name) = 0; // +0x148
};

extern "C" IColorCorrectionMgr* g_pColorCorrectionMgr;

struct ColorCorrectionLookup
{
    int32    m_Handle;       // +0x00
    void*    m_pTexture;     // +0x08
    color24* m_pColorData;   // +0x10
    bool     m_bLocked;      // +0x18
    float    m_flWeight;     // +0x1C
    bool     m_bResetable;   // +0x20
};

struct CColorCorrectionSystem
{
    void*                   vtable;               // +0x00
    ColorCorrectionLookup** m_pLookups;           // +0x08
    int32                   m_nCapacity;          // +0x10
    int32                   m_nGrowSize;          // +0x14
    void*                   m_pPad18;             // +0x18
    int32                   m_nCount;             // +0x20
    int32                   m_nPad24;             // +0x24
    int32                   m_DefaultHandle;      // +0x28
    bool                    m_bEnabled;           // +0x2C
    float                   m_flDesaturation;     // +0x30
    bool                    m_bExclusionEnabled;  // +0x34

    DECOMP_NOINLINE color24 ConvertToColor24(uint16 rgb);
};

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x1403a8f20 symbol=CColorCorrectionSystem_SetColorCorrectionDesaturation status=cleaned name=CColorCorrectionSystem::SetColorCorrectionDesaturation subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_SetColorCorrectionDesaturation(CColorCorrectionSystem* self, float desat)
{
    self->m_flDesaturation = desat;
}

// @decomp va=0x1403b4850 symbol=CThread_Run status=cleaned name=CThread::Run subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CThread_Run()
{
    return -1;
}

// @decomp va=0x1403b4630 symbol=ClientModeShared_GetColorCorrectionScale status=cleaned name=ClientModeShared::GetColorCorrectionScale subsys=files_and_rpak
extern "C" DECOMP_NOINLINE float ClientModeShared_GetColorCorrectionScale()
{
    return 1.0f;
}

// @decomp va=0x1403b9d20 symbol=C_GameMovement_GameMovement_DiffPrint status=cleaned name=C_GameMovement::GameMovement_DiffPrint subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void C_GameMovement_GameMovement_DiffPrint(void* self, const char* fmt, ...)
{
}

// @decomp va=0x1403a8f00 symbol=CColorCorrectionSystem_GetLookupWeightByOrderedIndex status=cleaned name=CColorCorrectionSystem::GetLookupWeightByOrderedIndex subsys=files_and_rpak
extern "C" DECOMP_NOINLINE float CColorCorrectionSystem_GetLookupWeightByOrderedIndex(const CColorCorrectionSystem* self, int idx)
{
    if (idx < self->m_nCount)
        return self->m_pLookups[idx]->m_flWeight;
    return 0.0f;
}

// @decomp va=0x1403bcec0 symbol=SQTable_Finalize status=cleaned name=SQTable::Finalize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SQTable_Finalize(void* self)
{
    LoadVideoDefaults_1403BA850(self);
    SQTable_Release(self, 0);
}

// @decomp va=0x1403a7f00 symbol=CColorCorrectionRegen_VectorDeletingDtor status=cleaned name=CColorCorrectionRegen::`vector_deleting_destructor' subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CColorCorrectionRegen_VectorDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_CColorCorrectionRegen_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x10);
    return self;
}

// @decomp va=0x1403a8110 symbol=CColorCorrectionSystem_Init status=cleaned name=CColorCorrectionSystem::Init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_Init(CColorCorrectionSystem* self)
{
    self->m_DefaultHandle = g_pColorCorrectionMgr->AddLookup("unnamed");
    self->m_bEnabled = true;
    self->m_flDesaturation = 0.0f;
    self->m_bExclusionEnabled = false;
}

// @decomp va=0x1403aa050 symbol=?ConvertToColor24@CColorCorrectionSystem@@QEAA?AUcolor24@@G@Z status=cleaned name=CColorCorrectionSystem::ConvertToColor24 subsys=files_and_rpak
DECOMP_NOINLINE color24 CColorCorrectionSystem::ConvertToColor24(uint16 rgb)
{
    color24 out;
    out.r = (uint8)(((rgb & 0x1F) << 3) | ((rgb & 0x1F) >> 2));
    out.g = (uint8)((((rgb >> 5) & 0x1F) << 3) | (((rgb >> 5) & 0x1F) >> 2));
    out.b = (uint8)((((rgb >> 10) & 0x1F) << 3) | (((rgb >> 10) & 0x1F) >> 2));
    return out;
}
