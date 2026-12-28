#include <intrin.h>
#include "tier0/platform.h"

// ============================================================================
// Source / RTech MaterialSystem, RenderContext, & Shader Binding Helpers
// ============================================================================

extern "C" void* MatSystem_SelectShaderSlot(uint32 flags, uint8 variant, void* mat);
extern "C" void MatSystem_ResetRenderState(void* ctx, int a, int b, int c);
extern "C" void MatSystem_ApplyConfigMode(void* target, int mode);
extern "C" bool CMaterial_CheckDrawFlag(void* mat, int a, int b, int c);

struct MatHashNode
{
    uint32       m_nKey;   // +0x00
    uint32       m_nValue; // +0x04
    uint64       m_pad08;  // +0x08
    MatHashNode* m_pNext;  // +0x10
};

class IMatQueuedRenderContext
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void CopyRenderTargetToTextureEx(void* pTex, int rtId, const int* rect, int flags) = 0; // +0x38
};

struct MatTextureSlot
{
    uint8 m_pad00[0x18];
    void* m_pHandle; // +0x18
    uint8 m_pad20[0x38];
};
static_assert(sizeof(MatTextureSlot) == 0x58, "MatTextureSlot size");

class ID3DDeviceView
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void SetShaderB(void* res, int a, int b) = 0; // +0x48
    virtual void v10() = 0;
    virtual void SetShaderA(void* res, int a, int b) = 0; // +0x58
    virtual void v12() = 0; virtual void v13() = 0;
    virtual void CreateView(void* res, int a, int b, int c, void** outView) = 0; // +0x70
    virtual void ReleaseResource(void* res, int flags) = 0; // +0x78
};

struct MatResourceHolder
{
    uint8 m_pad00[0x108];
    void* m_pResource; // +0x108
};

struct MaterialSystemStats
{
    uint8  m_pad00[0x9C8];
    uint64 m_nStat0; // +0x9C8
    uint64 m_nStat1; // +0x9D0
    uint64 m_nStat2; // +0x9D8
    uint64 m_nStat3; // +0x9E0
};

struct JobSlotState
{
    uint64 m_nState;
    uint8  m_pad08[0x38];
};
static_assert(sizeof(JobSlotState) == 0x40, "JobSlotState size");

class IMaterialKeyed
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0;
    virtual uint64 GetMaterialKey() = 0; // +0x58
};

struct MatShaderHolder
{
    uint8  m_pad00[0x10];
    void** m_ppShader; // +0x10
};

struct MatBindState
{
    void* m_pShaderB; // +0x00
    void* m_pShaderA; // +0x08
};

struct MatConfigBlock
{
    uint8 m_Data[0x224];
};
static_assert(sizeof(MatConfigBlock) == 0x224, "MatConfigBlock size");

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IMaterialSubRect
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3) VPAD16(4) VPAD4(5a)
    virtual bool IsModeB() = 0; // slot 84 = +0x2A0
    virtual void vp_85() = 0; virtual void vp_86() = 0; virtual void vp_87() = 0;
    VPAD4(5c) VPAD4(5d)
    VPAD16(6) VPAD16(7) VPAD4(8a) VPAD4(8b)
    virtual void vp_136() = 0; virtual void vp_137() = 0; virtual void vp_138() = 0;
    virtual bool IsModeA() = 0; // slot 139 = +0x458
    virtual bool IsModeC() = 0; // slot 140 = +0x460

    uint8  m_pad08[0x10];
    int32  m_nRectX; // +0x18
    int32  m_nRectY; // +0x1C
    int32  m_nRectW; // +0x20
    int32  m_nRectH; // +0x24
    uint8  m_pad28[0x10];
    uint32 m_nFlags; // +0x38
};

class IInnerRenderContext
{
public:
    VPAD16(0) VPAD16(1)
    virtual void vp_32() = 0; virtual void vp_33() = 0;
    virtual void Forward110() = 0; // slot 34 = +0x110
    virtual void Forward118() = 0; // slot 35 = +0x118
    virtual void Forward120() = 0; // slot 36 = +0x120
    virtual void vp_37() = 0; virtual void vp_38() = 0; virtual void vp_39() = 0;
    VPAD4(2c) VPAD4(2d)
    VPAD16(3) VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7) VPAD16(8)
    VPAD4(9a) VPAD4(9b)
    virtual void vp_152() = 0; virtual void vp_153() = 0;
    virtual void Forward470() = 0; // wait: 0x470 / 8 = 142
};

class IInnerRenderContextFull
{
public:
    VPAD16(0) VPAD16(1)
    virtual void vp_32() = 0; virtual void vp_33() = 0;
    virtual void Forward110() = 0; // 34 = +0x110
    virtual void Forward118() = 0; // 35 = +0x118
    virtual void Forward120() = 0; // 36 = +0x120
    virtual void vp_37() = 0; virtual void vp_38() = 0; virtual void vp_39() = 0;
    VPAD4(2c) VPAD4(2d)
    VPAD16(3) VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD4(8a) VPAD4(8b) VPAD4(8c)
    virtual void vp_140() = 0; virtual void vp_141() = 0;
    virtual void Forward470() = 0; // 142 = +0x470
    virtual void vp_143() = 0;
    VPAD16(9) VPAD16(10) VPAD4(11a)
    virtual void vp_180() = 0; virtual void vp_181() = 0; virtual void vp_182() = 0;
    virtual void Forward5B8() = 0; // 183 = +0x5B8
    VPAD4(11d) VPAD4(12a) VPAD4(12b) VPAD4(12c) VPAD4(12d)
    virtual void vp_204() = 0; virtual void vp_205() = 0;
    virtual void Forward670() = 0; // 206 = +0x670
};

#undef VPAD16
#undef VPAD4

struct QueuedRenderContextWrapper
{
    uint8                    m_pad00[0x100];
    IInnerRenderContextFull* m_pInner; // +0x100
};

struct MatSysSubObj
{
    uint8 m_pad00[0x660];
    void* m_SubVtable; // +0x660
};

struct MatSysEntry24
{
    uint64 m_pad00;
    void*  m_pObj; // +0x08
    uint64 m_pad10;
};
static_assert(sizeof(MatSysEntry24) == 0x18, "MatSysEntry24 size");

struct MatSysConfigHolder
{
    uint8          m_pad00[0x3D8];
    MatSysEntry24* m_pEntries; // +0x3D8
    uint8          m_pad3E0[0x518];
    int32          m_nModeA;   // +0x8F8
    int32          m_nModeB;   // +0x8FC
    uint8          m_SubCfg[8]; // +0x900
};

class IMatNameObj
{
public:
    virtual const char* GetName() = 0; // +0x00
};

struct MatParamDesc6
{
    uint16 m_nVarIdx;
    uint8  m_pad02[4];
};
static_assert(sizeof(MatParamDesc6) == 6, "MatParamDesc6 size");

struct CMaterialRaw
{
    void*          vtable;       // +0x00
    uint8          m_pad08[8];
    IMatNameObj*   m_pNameObj;   // +0x10
    uint8          m_pad18[0x0E];
    uint8          m_nFlags26;   // +0x26
    uint8          m_pad27[0x11];
    uint8*         m_pVarTable;  // +0x38
    uint8          m_pad40[8];
    uint8*         m_pVarValues; // +0x48
    uint8          m_pad50[2];
    uint8          m_nVariant;   // +0x52
    uint8          m_pad53[0x2D];
    uint8          m_InlineData[0x58]; // +0x80
    uint32         m_nInlineSize;      // +0xD8
    uint8          m_padDC[0x48];
    int32          m_nDirtyCount;      // +0x124
    uint32         m_nTint0;           // +0x128
    uint32         m_nTint1;           // +0x12C
    uint32         m_nTint2;           // +0x130
};

struct CMaterialGlueRaw
{
    uint8  m_pad00[0x88];
    uint32 m_nMaskFlags; // +0x88
    uint8  m_pad8C[0x66];
    uint8  m_nTypeIdx;   // +0xF2
    uint8  m_nCategory;  // +0xF3
    uint8  m_padF4[0x0C];
};
static_assert(sizeof(CMaterialGlueRaw) == 0x100, "CMaterialGlueRaw size");

// ============================================================================
// External Globals
// ============================================================================

extern "C" MatHashNode* g_MatHashBuckets[256];
extern "C" int32 g_nQueuedFrameCountA;
extern "C" int32 g_nQueuedFrameCountB;
extern "C" int16 g_nMatTexBaseIndex;
extern "C" int16 g_nMatTexCurIndex;
extern "C" MatTextureSlot** g_ppMatTexPages;
extern "C" ID3DDeviceView* g_pD3DDevice;
extern "C" void* g_pAsyncJobContext;
extern "C" uint32 g_nAsyncJobHandle;
extern "C" JobSlotState g_AsyncJobSlots[4096];
extern "C" IMaterialKeyed* g_pCurrentBoundMaterial;
extern "C" MatBindState* g_pMatBindState;
extern "C" MatConfigBlock g_MatConfigs[64];
extern "C" CMaterialGlueRaw* g_MatGluePool;
extern "C" CMaterialGlueRaw g_MatGluePoolArray[256];
extern "C" CMaterialGlueRaw** g_ppDefaultGlueByType;
extern "C" void** g_ppMatVarTable;

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x1403ad1a0 symbol=CMaterial_vfunc_28 status=cleaned name=CMaterial::vfunc_28 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterial_vfunc_28(CMaterialRaw* self, uint32 flags)
{
    return MatSystem_SelectShaderSlot(flags, self->m_nVariant, self);
}

// @decomp va=0x1403bcf50 symbol=MatSystem_ClearState status=cleaned name=sub_1403bcf50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatSystem_ClearState(void* ctx)
{
    u32 last;
    _addcarry_u32(0, 0, 0, &last);
    u32 mask;
    _addcarry_u32(0, 0xffffffffu, 0, &mask);
    MatSystem_ResetRenderState(ctx, 0, mask, last);
}

// @decomp va=0x1403b79d0 symbol=CMatQueuedRenderContext_vfunc_34 status=cleaned name=CMatQueuedRenderContext::vfunc_34 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_34(QueuedRenderContextWrapper* self)
{
    self->m_pInner->Forward110();
}

// @decomp va=0x1403b79f0 symbol=CMatQueuedRenderContext_vfunc_35 status=cleaned name=CMatQueuedRenderContext::vfunc_35 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_35(QueuedRenderContextWrapper* self)
{
    self->m_pInner->Forward118();
}

// @decomp va=0x1403b7a10 symbol=CMatQueuedRenderContext_vfunc_36 status=cleaned name=CMatQueuedRenderContext::vfunc_36 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_36(QueuedRenderContextWrapper* self)
{
    self->m_pInner->Forward120();
}

// @decomp va=0x1403b8f40 symbol=CMatQueuedRenderContext_vfunc_142 status=cleaned name=CMatQueuedRenderContext::vfunc_142 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_142(QueuedRenderContextWrapper* self)
{
    self->m_pInner->Forward470();
}

// @decomp va=0x1403b9550 symbol=CMatQueuedRenderContext_Forward5B8 status=cleaned name=sub_1403b9550 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_Forward5B8(QueuedRenderContextWrapper* self)
{
    self->m_pInner->Forward5B8();
}

// @decomp va=0x1403ba570 symbol=CMaterialSystem_vfunc_8 status=cleaned name=CMaterialSystem::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_8(MatSysSubObj* self)
{
    reinterpret_cast<IInnerRenderContextFull*>(&self->m_SubVtable)->Forward670();
}

// @decomp va=0x1403bd6f0 symbol=CMaterialSystem_vfunc_47 status=cleaned name=CMaterialSystem::vfunc_47 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_47(MatSysConfigHolder* self, void* target)
{
    MatSystem_ApplyConfigMode(target, self->m_nModeA);
}

// @decomp va=0x1403b4290 symbol=CMaterialGlue_vfunc_18 status=cleaned name=CMaterialGlue::vfunc_18 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterialGlue_vfunc_18(const CMaterialGlueRaw* self, uint32 mask)
{
    return (1u << (self->m_nMaskFlags & 0xF)) & mask;
}

// @decomp va=0x1403adee0 symbol=CMaterial_vfunc_96 status=cleaned name=CMaterial::vfunc_96 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_96(CMaterialRaw* self, void** outPtr, uint32* outSize)
{
    *outPtr = self->m_InlineData;
    *outSize = self->m_nInlineSize;
}

// @decomp va=0x1403ba280 symbol=CMaterialSystem_vfunc_108 status=cleaned name=CMaterialSystem::vfunc_108 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem_vfunc_108(const MatSysConfigHolder* self, uint16 idx)
{
    return self->m_pEntries[idx].m_pObj;
}

// @decomp va=0x1403b4640 symbol=CMaterialGlue_vfunc_88 status=cleaned name=CMaterialGlue::vfunc_88 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialGlue_vfunc_88(void* self, float* outRgb)
{
    outRgb[0] = 1.0f;
    outRgb[1] = 1.0f;
    outRgb[2] = 1.0f;
}

// @decomp va=0x1403ab4a0 symbol=CMaterial_vfunc_84 status=cleaned name=CMaterial::vfunc_84 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterial_vfunc_84(CMaterialRaw* self)
{
    if (self->m_nFlags26 & 0x18)
        return true;
    return CMaterial_CheckDrawFlag(self, 0, 0, 0);
}

// @decomp va=0x1403b4610 symbol=CMaterialGlue_vfunc_86 status=cleaned name=CMaterialGlue::vfunc_86 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterialGlue_vfunc_86(const CMaterialGlueRaw* self)
{
    return self == g_ppDefaultGlueByType[self->m_nTypeIdx];
}

// @decomp va=0x1403ae060 symbol=CMaterial_vfunc_90 status=cleaned name=CMaterial::vfunc_90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CMaterial_vfunc_90(const CMaterialRaw* self)
{
    if (self->m_pNameObj)
        return self->m_pNameObj->GetName();
    return "";
}

// @decomp va=0x1403ad080 symbol=CMaterial_SetVarInt0 status=cleaned name=sub_1403ad080 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_SetVarInt0(CMaterialRaw* self, int32 val)
{
    *reinterpret_cast<int32*>(self->m_pVarValues) = val;
    self->m_nDirtyCount += (self->m_pVarTable[5] & 1);
}

// @decomp va=0x1403b4160 symbol=MatResource_ReleaseShaderView status=cleaned name=sub_1403b4160 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatResource_ReleaseShaderView(const MatResourceHolder* self)
{
    g_pD3DDevice->ReleaseResource(self->m_pResource, 0);
}

// @decomp va=0x1403b4680 symbol=CMaterialGlue_vfunc_93 status=cleaned name=CMaterialGlue::vfunc_93 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterialGlue_vfunc_93(const CMaterialGlueRaw* self)
{
    return self->m_nCategory == 4 && self->m_nTypeIdx == 9;
}

// @decomp va=0x1403b5b30 symbol=CMaterialSubRect_vfunc_9 status=cleaned name=CMaterialSubRect::vfunc_9 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc_9(const IMaterialSubRect* self, int32* outPos, int32* outSize)
{
    outPos[0] = self->m_nRectX;
    outPos[1] = self->m_nRectY;
    outSize[0] = self->m_nRectW;
    outSize[1] = self->m_nRectH;
}

// @decomp va=0x1403bbe90 symbol=CMaterialSystem_vfunc_14 status=cleaned name=CMaterialSystem::vfunc_14 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_14(MatSysConfigHolder* self, int32 modeA, int32 modeB)
{
    self->m_nModeA = modeA;
    self->m_nModeB = modeB;
    MatSystem_ApplyConfigMode(self->m_SubCfg, modeA);
}

// @decomp va=0x1403ad4c0 symbol=CMaterial_SetVarFloat5 status=cleaned name=sub_1403ad4c0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_SetVarFloat5(CMaterialRaw* self, float val)
{
    *reinterpret_cast<float*>(self->m_pVarValues + 0x14) = val;
    self->m_nDirtyCount += (self->m_pVarTable[0x17] & 1);
}

// @decomp va=0x1403ad7b0 symbol=CMaterial_vfunc_144 status=cleaned name=CMaterial::vfunc_144 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_144(const CMaterialRaw* self, uint32* outTint)
{
    outTint[0] = self->m_nTint0;
    outTint[1] = self->m_nTint1;
    outTint[2] = self->m_nTint2;
}

// @decomp va=0x1403b0500 symbol=CMaterial_vfunc_104 status=cleaned name=CMaterial::vfunc_104 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterial_vfunc_104(const CMaterialRaw* self, int16 idx)
{
    const MatParamDesc6* params = reinterpret_cast<const MatParamDesc6*>(self->m_pVarTable);
    return g_ppMatVarTable[params[idx].m_nVarIdx];
}

// @decomp va=0x1403bd670 symbol=CMaterialSystem_vfunc_37 status=cleaned name=CMaterialSystem::vfunc_37 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterialSystem_vfunc_37(void* self, int bucketIdx, uint32 key)
{
    for (MatHashNode* node = g_MatHashBuckets[bucketIdx]; node != NULL; node = node->m_pNext)
    {
        if (node->m_nKey == key)
            return node->m_nValue;
    }
    return 0;
}

// @decomp va=0x1403b9750 symbol=CMatQueuedRenderContext_vfunc_192 status=cleaned name=CMatQueuedRenderContext::vfunc_192 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CMatQueuedRenderContext_vfunc_192(void* self)
{
    if (g_nQueuedFrameCountA < 1)
        g_nQueuedFrameCountA++;
    if (g_nQueuedFrameCountB < 1)
        g_nQueuedFrameCountB++;
    return 0;
}

// @decomp va=0x1403b6f40 symbol=CMatQueuedRenderContext_vfunc_6 status=cleaned name=CMatQueuedRenderContext::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_6(IMatQueuedRenderContext* self, void* pTex)
{
    int rect[4] = { 0, 0, -1, -1 };
    self->CopyRenderTargetToTextureEx(pTex, 0, rect, 0);
}

// @decomp va=0x1403b5c00 symbol=CMaterialSubRect_vfunc_83 status=cleaned name=CMaterialSubRect::vfunc_83 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc_83(IMaterialSubRect* self)
{
    if (!self->IsModeA() && self->IsModeB())
        self->m_nFlags |= 1;
}

// @decomp va=0x1403bd550 symbol=CMaterialSystem_vfunc_145 status=cleaned name=CMaterialSystem::vfunc_145 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterialSystem_vfunc_145(void* self)
{
    uint32 idx = (uint32)(g_nMatTexCurIndex - g_nMatTexBaseIndex);
    return g_ppMatTexPages[idx >> 7][idx & 0x7F].m_pHandle != NULL;
}

// @decomp va=0x140399ec0 symbol=AsyncJob_IsCompleted status=cleaned name=sub_140399ec0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool AsyncJob_IsCompleted()
{
    if (!g_pAsyncJobContext)
        return true;
    uint32 handle = g_nAsyncJobHandle;
    uint32 gen = (uint32)(g_AsyncJobSlots[handle & 0xFFF].m_nState >> 32);
    return ((gen ^ g_nAsyncJobHandle) & 0xFFFFC000u) != 0;
}

// @decomp va=0x1403b4120 symbol=MatResource_CreateShaderView status=cleaned name=sub_1403b4120 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* MatResource_CreateShaderView(const MatResourceHolder* self)
{
    void* outView[2];
    g_pD3DDevice->CreateView(self->m_pResource, 0, 4, 0, outView);
    return outView[0];
}

// @decomp va=0x1403bd3f0 symbol=CMaterialSystem_vfunc_65 status=cleaned name=CMaterialSystem::vfunc_65 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_65(
    const MaterialSystemStats* self,
    uint64* p0,
    uint64* p1,
    uint64* p2,
    uint64* p3)
{
    if (p0)
        *p0 = self->m_nStat0;
    if (p1)
        *p1 = self->m_nStat1;
    if (p2)
        *p2 = self->m_nStat2;
    if (p3)
        *p3 = self->m_nStat3;
}

// @decomp va=0x1403bcef0 symbol=MatSystem_SetCurrentBoundMaterial status=cleaned name=sub_1403bcef0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatSystem_SetCurrentBoundMaterial(IMaterialKeyed* mat)
{
    IMaterialKeyed* cur = g_pCurrentBoundMaterial;
    if (cur == mat)
        return;
    if (cur && mat)
    {
        uint64 key = mat->GetMaterialKey();
        if (g_pCurrentBoundMaterial->GetMaterialKey() == key)
            return;
    }
    g_pCurrentBoundMaterial = mat;
}

// @decomp va=0x1403b51b0 symbol=MatSystem_BindShaderPair status=cleaned name=sub_1403b51b0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatSystem_BindShaderPair(const MatShaderHolder* a, void* unused, const MatShaderHolder* b)
{
    void* pA = *a->m_ppShader;
    g_pD3DDevice->SetShaderA(pA, 0, 0);
    g_pMatBindState->m_pShaderA = pA;

    void* pB = b ? *b->m_ppShader : NULL;
    g_pD3DDevice->SetShaderB(pB, 0, 0);
    g_pMatBindState->m_pShaderB = pB;
}

// @decomp va=0x1403bd5b0 symbol=CMaterialSystem_vfunc_35 status=cleaned name=CMaterialSystem::vfunc_35 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_35(void* self, int idx, MatConfigBlock* outConfig)
{
    *outConfig = g_MatConfigs[idx];
}

// ============================================================================
// MaterialSystem Dispatch Table Setup & Video Config Update
// ============================================================================

struct MatVideoConfig
{
    uint8  m_pad00[0x20];
    int32  m_nMode;        // +0x20
    int32  m_nLevel;       // +0x24
    int32  m_nQuality;     // +0x28
    uint8  m_bFlagA;       // +0x2C
    uint8  m_pad2D;        // +0x2D
    uint8  m_bFlagB;       // +0x2E
    uint8  m_pad2F;        // +0x2F
    int32  m_nOptionB;     // +0x30
    uint8  m_bFlagC;       // +0x34
    uint8  m_pad35[3];     // +0x35
    int32  m_nTail;        // +0x38
};
static_assert(sizeof(MatVideoConfig) == 0x3C, "MatVideoConfig size");

struct MatConVarRef
{
    uint8 m_pad00[0x6C];
    int32 m_nValue; // +0x6C
};

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IMatVideoConfigMgr
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2)
    virtual const MatVideoConfig* GetVideoConfig() = 0; // slot 48 = +0x180
    virtual void SetVideoConfig(const MatVideoConfig* cfg) = 0; // slot 49 = +0x188
};

#undef VPAD16
#undef VPAD4

extern "C" IMatVideoConfigMgr* g_pMatVideoConfigMgr;
extern "C" MatConVarRef* g_pCvarMatFlagA;
extern "C" MatConVarRef* g_pCvarMatMode;
extern "C" MatConVarRef* g_pCvarMatLevel;
extern "C" MatConVarRef* g_pCvarMatQuality;
extern "C" MatConVarRef* g_pCvarMatFlagB;
extern "C" MatConVarRef* g_pCvarMatOptionB;
extern "C" MatConVarRef* g_pCvarMatFlagC;

// @decomp va=0x1403ba670 symbol=MatSystem_UpdateVideoConfig status=cleaned name=sub_1403ba670 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatSystem_UpdateVideoConfig()
{
    MatVideoConfig cfg = *g_pMatVideoConfigMgr->GetVideoConfig();
    cfg.m_bFlagA = (g_pCvarMatFlagA->m_nValue != 0);
    int32 mode = g_pCvarMatMode->m_nValue;
    mode = (mode < 0) ? 0 : mode;
    mode = (mode < 2) ? mode : 2;
    cfg.m_nMode = mode;
    cfg.m_nLevel = g_pCvarMatLevel->m_nValue;
    int32 quality = g_pCvarMatQuality->m_nValue;
    cfg.m_nQuality = (quality > 1) ? quality : 1;
    if (!mode)
    {
        cfg.m_bFlagB = 0;
        cfg.m_nOptionB = 0;
    }
    else
    {
        cfg.m_bFlagB = (g_pCvarMatFlagB->m_nValue != 0);
        cfg.m_nOptionB = g_pCvarMatOptionB->m_nValue;
    }
    cfg.m_bFlagC = (g_pCvarMatFlagC->m_nValue != 0);
    g_pMatVideoConfigMgr->SetVideoConfig(&cfg);
}

struct MatShaderExportTable
{
    void* m_pFn[34];
};

extern "C" void MatExp_00();
extern "C" void MatExp_01();
extern "C" void MatExp_02();
extern "C" void MatExp_03();
extern "C" void MatExp_05();
extern "C" void MatExp_06();
extern "C" void MatExp_07();
extern "C" void MatExp_08();
extern "C" void MatExp_09();
extern "C" void MatExp_10();
extern "C" void MatExp_11();
extern "C" void MatExp_12();
extern "C" void MatExp_13();
extern "C" void MatExp_14();
extern "C" void MatExp_15();
extern "C" void MatExp_16();
extern "C" void MatExp_17();
extern "C" void MatExp_18();
extern "C" void MatExp_19();
extern "C" void MatExp_20();
extern "C" void MatExp_21();
extern "C" void MatExp_22();
extern "C" void MatExp_23();
extern "C" void MatExp_24();
extern "C" void MatExp_25();
extern "C" void MatExp_26();
extern "C" void MatExp_27();
extern "C" void MatExp_33();

// @decomp va=0x1403bcf60 symbol=CMaterialSystem_vfunc_18 status=cleaned name=CMaterialSystem::vfunc_18 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_18(void* self, MatShaderExportTable* outTbl)
{
    outTbl->m_pFn[0]  = (void*)&MatExp_00;
    outTbl->m_pFn[1]  = (void*)&MatExp_01;
    outTbl->m_pFn[2]  = (void*)&MatExp_02;
    outTbl->m_pFn[3]  = (void*)&MatExp_03;
    outTbl->m_pFn[5]  = (void*)&MatExp_05;
    outTbl->m_pFn[6]  = (void*)&MatExp_06;
    outTbl->m_pFn[7]  = (void*)&MatExp_07;
    outTbl->m_pFn[8]  = (void*)&MatExp_08;
    outTbl->m_pFn[9]  = (void*)&MatExp_09;
    outTbl->m_pFn[10] = (void*)&MatExp_10;
    outTbl->m_pFn[11] = (void*)&MatExp_11;
    outTbl->m_pFn[12] = (void*)&MatExp_12;
    outTbl->m_pFn[13] = (void*)&MatExp_13;
    outTbl->m_pFn[14] = (void*)&MatExp_14;
    outTbl->m_pFn[15] = (void*)&MatExp_15;
    outTbl->m_pFn[17] = (void*)&MatExp_17;
    outTbl->m_pFn[16] = (void*)&MatExp_16;
    outTbl->m_pFn[18] = (void*)&MatExp_18;
    outTbl->m_pFn[19] = (void*)&MatExp_19;
    outTbl->m_pFn[20] = (void*)&MatExp_20;
    outTbl->m_pFn[21] = (void*)&MatExp_21;
    outTbl->m_pFn[22] = (void*)&MatExp_22;
    outTbl->m_pFn[23] = (void*)&MatExp_23;
    outTbl->m_pFn[24] = (void*)&MatExp_24;
    outTbl->m_pFn[25] = (void*)&MatExp_25;
    outTbl->m_pFn[26] = (void*)&MatExp_26;
    outTbl->m_pFn[27] = (void*)&MatExp_27;
    outTbl->m_pFn[28] = (void*)&MatSystem_SetCurrentBoundMaterial;
    outTbl->m_pFn[30] = (void*)&MatResource_CreateShaderView;
    outTbl->m_pFn[31] = (void*)&MatResource_ReleaseShaderView;
    outTbl->m_pFn[32] = (void*)&MatSystem_ClearState;
    outTbl->m_pFn[33] = (void*)&MatExp_33;
    outTbl->m_pFn[4]  = (void*)&MatExp_03;
}
