// MaterialSystem shader parameter, render state, and graphics utility routines.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <stdarg.h>

struct VMatrix4x4
{
    f32 m[4][4];
};

struct MatSysExportsTable
{
    void* m_pFn[16];
};

struct ShaderRenderTable160
{
    u64 m_nHeader00;             // +0x00
    u8 m_Pad08[0x08];
    u64 m_nCounter10;            // +0x10
    u8* m_pItems18;              // +0x18
};

struct ShaderDepthStencilDesc
{
    u32 m_bDepthEnable;          // +0x00
    u32 m_nDepthWriteMask;       // +0x04
    u32 m_nDepthFunc;            // +0x08
    u32 m_bStencilEnable;        // +0x0C
    u8 m_nStencilReadMask;       // +0x10
    u8 m_nStencilWriteMask;      // +0x11
    u16 m_nPad12;
    u32 m_nFrontFailOp;          // +0x14
    u32 m_nFrontDepthFailOp;     // +0x18
    u32 m_nFrontPassOp;          // +0x1C
    u32 m_nFrontFunc;            // +0x20
    u32 m_nBackFailOp;           // +0x24
    u32 m_nBackDepthFailOp;      // +0x28
    u32 m_nBackPassOp;           // +0x2C
    u32 m_nBackFunc;             // +0x30
};
static_assert(sizeof(ShaderDepthStencilDesc) == 0x34, "ShaderDepthStencilDesc size");

struct ID3DDeviceDepthStencil
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0;
    virtual s32 CreateDepthStencilState(const ShaderDepthStencilDesc* pDesc, void** ppState) = 0; // +0xA8
};

struct ShaderConVarVal
{
    u8 m_Pad00[0x6C];
    s32 m_nInt6C;                // +0x6C
};

struct ShaderCompilerDiagCtx
{
    u8* m_pToken00;              // +0x00
    void* m_pSrc08;              // +0x08
    void* m_pName10;             // +0x10
    u64 m_nPad18;
    s32 m_nErrCount20;           // +0x20
};

struct ShaderHashBucket32
{
    u64 m_nKey00;                // +0x00
    u64 m_nVal08;
    u64 m_nVal10;
    u64 m_nVal18;
};
static_assert(sizeof(ShaderHashBucket32) == 0x20, "ShaderHashBucket32 size");

struct IShaderReleaseObj
{
    virtual void V00() = 0;
    virtual void V01() = 0;
    virtual u32 Release() = 0;   // +0x10
};

struct ShaderIndexBufObj
{
    s32 m_nIndexCount00;         // +0x00
    u16 m_wPoolSlot04;           // +0x04
    u16 m_wPad06;
    IShaderReleaseObj* m_pBuf08; // +0x08
    u64 m_nPad10;
    IShaderReleaseObj* m_pView18;// +0x18
};

struct ShaderVertBufObj
{
    u64 m_nPad00;
    s32 m_nVertCount08;          // +0x08
    u16 m_wStride0C;             // +0x0C
    u16 m_wPoolSlot0E;           // +0x0E
    s32 m_nConstPoolId10;        // +0x10
    u32 m_nPad14;
    IShaderReleaseObj* m_pBuf18; // +0x18
    u64 m_nPad20;
    IShaderReleaseObj* m_pView28;// +0x28
};

struct ShaderPoolBitset1170
{
    u8 m_Pad0000[0x1170];
    u64 m_Bits[1024];            // +0x1170
};

struct ShaderPoolBitset780
{
    u8 m_Pad000[0x780];
    u64 m_Bits[1024];            // +0x780
};

struct ShaderSlotEntry128
{
    u8 m_Pad00[0x7C];
    s32 m_nNextFree7C;           // +0x7C
};
static_assert(sizeof(ShaderSlotEntry128) == 0x80, "ShaderSlotEntry128 size");

struct ShaderSlotAllocTable
{
    u8 m_Pad000000[0x12CF80];
    ShaderSlotEntry128 m_Entries[0x4000]; // +0x12CF80 -> entry[0]+0x7C = 0x12CFFC
};
static_assert(__builtin_offsetof(ShaderSlotAllocTable, m_Entries) + 0x7C == 0x12CFFC, "m_Entries+0x7C");

struct ShaderStreamReader
{
    u8 m_Pad000[0x2B0];
    u8* m_pReadPtr2B0;           // +0x2B0
    u8 m_Pad2B8[0x290];
    u64 m_nSkipRem548;           // +0x548
    u64 m_nDstRem550;            // +0x550
    u8* m_pDst558;               // +0x558
    u64 m_nTotalRem560;          // +0x560
};
static_assert(__builtin_offsetof(ShaderStreamReader, m_nTotalRem560) == 0x560, "m_nTotalRem560");

struct ShaderTexEntry88
{
    u8 m_Pad00[0x4E];
    u16 m_wFlags4E;              // +0x4E
    u8 m_Pad50[0x08];
};
static_assert(sizeof(ShaderTexEntry88) == 0x58, "ShaderTexEntry88 size");

struct ShaderTexGroupUpdate
{
    s32 m_nCount00;              // +0x00
    u8 m_Pad04[0x0C];
    s16* m_pHandles10;           // +0x10
    u64 m_nPad18;
    void* m_pSecondary20;        // +0x20
};

struct IShaderTextureHandle
{
    virtual void T00() = 0; virtual void T01() = 0; virtual void T02() = 0; virtual void T03() = 0;
    virtual void T04() = 0; virtual void T05() = 0; virtual void T06() = 0; virtual void T07() = 0;
    virtual void T08() = 0; virtual void T09() = 0; virtual void T0A() = 0; virtual void T0B() = 0;
    virtual void T0C() = 0; virtual void T0D() = 0; virtual void T0E() = 0; virtual void T0F() = 0;
    virtual void T10() = 0; virtual void T11() = 0; virtual void T12() = 0; virtual void T13() = 0;
    virtual void T14() = 0; virtual void T15() = 0; virtual void T16() = 0; virtual void T17() = 0;
    virtual void T18() = 0; virtual void T19() = 0; virtual void T1A() = 0; virtual void T1B() = 0;
    virtual void T1C() = 0; virtual void T1D() = 0; virtual void T1E() = 0; virtual void T1F() = 0;
    virtual void T20() = 0; virtual void T21() = 0; virtual void T22() = 0; virtual void T23() = 0;
    virtual void T24() = 0; virtual void T25() = 0; virtual void T26() = 0; virtual void T27() = 0;
    virtual void T28() = 0; virtual void T29() = 0; virtual void T2A() = 0;
    virtual u16 GetTexSlot158(s32 nFrame) = 0; // +0x158
};

struct TSAAParamArray
{
    u8 m_Pad00[0x48];
    IShaderTextureHandle* m_pTex48; // +0x48
    IShaderTextureHandle* m_pTex50; // +0x50
    u32 m_nVal58;                   // +0x58
    u32 m_nVal5C;                   // +0x5C
};

struct TSAADrawPacket
{
    u16 m_wSlot00;               // +0x00
    u16 m_wSlot02;               // +0x02
    u16 m_wSlot04;               // +0x04
    u16 m_wSlot06;               // +0x06
    u16 m_wSlot08;               // +0x08
    u16 m_wSlot0A;               // +0x0A
    u32 m_nVal0C;                // +0x0C
    u32 m_nVal10;                // +0x10
};

struct TSAADrawContext
{
    u8 m_Pad00[0x78];
    TSAADrawPacket* m_pPacket78; // +0x78
};

struct ShaderCopyObj
{
    void* m_pVTable00;           // +0x00
    u64 m_nField08;              // +0x08
    u64 m_nField10;              // +0x10
};

extern "C"
{
    void Shader_ZeroMem(void* pDst, s32 nVal, u64 nSize);
    void Shader_MemCopy(void* pDst, const void* pSrc, u64 nSize);
    extern u8 g_MatSysExportFn0;
    extern u8 g_MatSysExportFn1;
    extern u8 g_MatSysExportFn2;
    extern u8 g_MatSysExportFn3;
    extern u8 g_MatSysExportFn4;
    extern u8 g_MatSysExportFn5;
    extern u8 g_MatSysExportFn6;
    extern u8 g_MatSysExportFn7;
    extern u8 g_MatSysExportFn8;
    extern u8 g_MatSysExportFn9;
    extern u8 g_MatSysExportFn10;
    extern u8 g_MatSysExportFn11;
    extern u8 g_MatSysExportFn12;
    extern u8 g_MatSysExportFn13;
    extern u8 g_MatSysExportFn14;
    extern u8 g_MatSysExportFn15;
    extern ShaderRenderTable160* g_pShaderRenderTable160;

    extern ShaderConVarVal* g_pDepthTestCvar;
    extern ID3DDeviceDepthStencil* g_pD3DDeviceDS;

    void Shader_InitStandardParam(void* pParams, s32 nParam, s32 nFlags, u8 bDefault);

    const char* ShaderComp_FormatLoc(void* pSrc, void* pName, s32 nOffset);
    const char* ShaderComp_FormatErr(const char* pszFmt, const char* pszLoc);
    void ShaderComp_LogPrint(s32 nLevel, const char* pszFmt, const char* pszMsg);
    extern u8 g_bShaderCompPrintErrs;

    extern u8 g_nMatSysListenerCountA;
    extern void* g_apMatSysListenersA[256];
    extern u8 g_nMatSysListenerCountB;
    extern void* g_apMatSysListenersB[256];

    extern u32* g_pShaderHashIndices;
    extern ShaderHashBucket32 g_ShaderHashBuckets[1];
    extern u32 g_nShaderHashMask;
    extern s32* g_pShaderHashTable;

    extern u64 g_ShaderCRC64Table[8][256];

    void MatRenderData_InitBuffer(void* pBuf, const char* pszName, u32 nSize, u32 nGranularity, u64 nAlign);
    extern u8 g_MatRenderDataBuf0[64];
    extern u8 g_MatRenderDataBuf1[64];
    extern s32 g_nMatRenderDataRefCount;
    extern s32 g_nMatRenderDataStateA;
    extern s32 g_nMatRenderDataStateB;

    extern u16 g_wTSAABaseTexSlot;
    extern u16 g_wTSAAExtraTexSlot;
    IShaderTextureHandle* Shader_FindNamedTex(const char* pszName);

    extern void (__stdcall* g_pfnEnterCritSec)(void* pCS);
    extern void (__stdcall* g_pfnLeaveCritSec)(void* pCS);
    extern u8 g_ShaderBufPoolCS[40];
    extern ShaderPoolBitset1170 g_ShaderIBPool;
    extern ShaderPoolBitset780 g_ShaderVBPool;
    extern s32 g_nShaderIBMemTotal;
    extern s32 g_nShaderVBMemTotal;
    void Shader_FreeConstPoolId(s32 nId);

    extern ShaderSlotAllocTable g_ShaderSlotAllocTable;
    extern s32 g_nShaderSlotFreeHead;
    extern s32 g_nShaderSlotAllocCount;
    extern u32 g_nShaderSlotHighWater;

    extern s16 g_wShaderTexHandleBase;
    extern ShaderTexEntry88* g_ppShaderTexEntryPages[128];

    void Shader_CopyStdException(void* pSrc, void* pDst);
    extern u8 g_ShaderExcBaseVTable[8];
    extern u8 g_ShaderExcDerivedVTableA[8];
    extern u8 g_ShaderExcDerivedVTableB[8];
}

// @decomp va=0x1404364e0 symbol=MatrixBuildOrtho status=matched name=MatrixBuildOrtho subsys=rendering
extern "C" DECOMP_NOINLINE void MatrixBuildOrtho(VMatrix4x4* pOut, f32 flLeft, f32 flRight, f32 flBottom, f32 flTop, f32 flNear, f32 flFar)
{
    f32 invRL = 1.0f / (flLeft - flRight);
    pOut->m[0][0] = invRL * -2.0f;
    pOut->m[0][1] = 0.0f;
    pOut->m[0][2] = 0.0f;
    pOut->m[0][3] = (flLeft + flRight) * invRL;

    f32 invTB = 1.0f / (flTop - flBottom);
    pOut->m[1][0] = 0.0f;
    pOut->m[1][1] = invTB * -2.0f;
    pOut->m[1][2] = 0.0f;
    pOut->m[1][3] = (flBottom + flTop) * invTB;

    f32 invFN = 1.0f / (flFar - flNear);
    pOut->m[2][0] = 0.0f;
    pOut->m[2][1] = 0.0f;
    pOut->m[2][2] = invFN;
    pOut->m[2][3] = -(invFN * flNear);

    pOut->m[3][0] = 0.0f;
    pOut->m[3][1] = 0.0f;
    pOut->m[3][2] = 0.0f;
    pOut->m[3][3] = 1.0f;
}

// @decomp va=0x14042f200 symbol=Hermite_SplineVector status=matched name=Hermite_SplineVector subsys=rendering
extern "C" DECOMP_NOINLINE void Hermite_SplineVector(const Vector* p1, const Vector* p2, const Vector* d1, const Vector* d2, f32 t, Vector* pOut)
{
    f32 tSqr = t * t;
    f32 tCube = tSqr * t;
    f32 b1 = 2.0f * tCube - 3.0f * tSqr + 1.0f;
    f32 b2 = 1.0f - b1;
    f32 b3 = tCube - 2.0f * tSqr + t;
    f32 b4 = tCube - tSqr;

    pOut->x = b1 * p1->x;
    pOut->y = b1 * p1->y;
    pOut->z = b1 * p1->z;

    pOut->x += b2 * p2->x;
    pOut->y += b2 * p2->y;
    pOut->z += b2 * p2->z;

    pOut->x += b3 * d1->x;
    pOut->y += b3 * d1->y;
    pOut->z += b3 * d1->z;

    pOut->x += b4 * d2->x;
    pOut->y += b4 * d2->y;
    pOut->z += b4 * d2->z;
}

// @decomp va=0x1403c6430 symbol=CMaterialSystem_GetExportTable status=matched name=CMaterialSystem::vfunc_162 subsys=rendering
extern "C" DECOMP_NOINLINE bool CMaterialSystem_GetExportTable(void* pThis, MatSysExportsTable* pOut)
{
    (void)pThis;
    Shader_ZeroMem(pOut, 0, sizeof(MatSysExportsTable));
    pOut->m_pFn[0] = &g_MatSysExportFn0;
    pOut->m_pFn[1] = &g_MatSysExportFn1;
    pOut->m_pFn[2] = &g_MatSysExportFn2;
    pOut->m_pFn[3] = &g_MatSysExportFn3;
    pOut->m_pFn[4] = &g_MatSysExportFn4;
    pOut->m_pFn[5] = &g_MatSysExportFn5;
    pOut->m_pFn[6] = &g_MatSysExportFn6;
    pOut->m_pFn[7] = &g_MatSysExportFn7;
    pOut->m_pFn[8] = &g_MatSysExportFn8;
    pOut->m_pFn[9] = &g_MatSysExportFn9;
    pOut->m_pFn[10] = &g_MatSysExportFn10;
    pOut->m_pFn[11] = &g_MatSysExportFn11;
    pOut->m_pFn[12] = &g_MatSysExportFn12;
    pOut->m_pFn[13] = &g_MatSysExportFn13;
    pOut->m_pFn[14] = &g_MatSysExportFn14;
    pOut->m_pFn[15] = &g_MatSysExportFn15;
    return true;
}

// @decomp va=0x1403f46d0 symbol=ShaderRenderTable_ClearSlots status=matched name=ShaderRenderTable_ClearSlots subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderRenderTable_ClearSlots()
{
    ShaderRenderTable160* pTable = g_pShaderRenderTable160;
    if (pTable->m_nHeader00)
    {
        pTable->m_nCounter10 = 0;
        for (s32 i = 0; i < 50; ++i)
        {
            *(u64*)(pTable->m_pItems18 + i * 0xA0 + 0x90) = 0;
        }
    }
}



// ============================================================================
// Wave 4 Batch 3: Sweet-spot MaterialSystem & CShader routines
// ============================================================================

struct MatMatrix64_R3
{
    f32 m[16];
};
static_assert(sizeof(MatMatrix64_R3) == 0x40, "MatMatrix64_R3");

struct MatMatrixStacks_R3
{
    MatMatrix64_R3 m_Stacks[16][16];
};

struct ShaderTexFormat16_R3
{
    u8 m_Pad00[0x08];
    u8 m_nBytes08;
    u8 m_Pad09[0x06];
    u8 m_bCompressed0F;
};
static_assert(sizeof(ShaderTexFormat16_R3) == 0x10, "ShaderTexFormat16_R3");

struct ShaderStateCtx_R3
{
    u8 m_Pad00[0x120];
    void* m_pCurMat120;           // +0x120
    u16 m_wCurFlag128;            // +0x128
    u8 m_Pad12A[0x06];
    void* m_pPrevMat130;          // +0x130
    u16 m_wPrevFlag138;           // +0x138
};

struct ShaderToggleBase_R3
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0;
    virtual void OnToggleChanged630() = 0;                  // +0x630

    u8 m_Pad08[0xF0];
    u8 m_nFlagsF8;                // +0xF8
};

struct IShaderTexDim_R3
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0;
    virtual s32 GetHeight28() = 0;                          // +0x28
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual s32 GetTotalSize90() = 0;                       // +0x90
};

struct ShaderTexEntryFull_R3
{
    u8 m_Pad00[0x10];
    void* m_pResource10;          // +0x10
    u8 m_Pad18[0x20];
    void* m_pRTV38;               // +0x38
    u8 m_Pad40[0x08];
    u8 m_bFlag48;                 // +0x48
    u8 m_Pad49[0x05];
    u16 m_wFlags4E;               // +0x4E
    u8 m_Pad50[0x08];
};
static_assert(sizeof(ShaderTexEntryFull_R3) == 0x58, "ShaderTexEntryFull_R3");

struct ShaderSlotClear40_R3
{
    u64 m_Pad00;
    u64 m_Pad08;
    u64 m_Pad10;
    u64* m_pBlock18;              // +0x18
    u64 m_Pad20;
};
static_assert(sizeof(ShaderSlotClear40_R3) == 0x28, "ShaderSlotClear40_R3");

struct ShaderSlotClearMgr_R3
{
    u8 m_Pad00[0x30];
    ShaderSlotClear40_R3* m_pSlots30; // +0x30
};

struct BikParams_R3
{
    u8 m_Pad00[0x18];
    s32 m_nFrame18;               // +0x18
    u8 m_Pad1C[0x2C];
    IShaderTextureHandle* m_pTex48; // +0x48
    IShaderTextureHandle* m_pTex50; // +0x50
    IShaderTextureHandle* m_pTex58; // +0x58
    IShaderTextureHandle* m_pTex60; // +0x60
};

struct BikPacketOut_R3
{
    u8 m_Pad00[0x78];
    u16 m_wSlot78;                // +0x78
    u16 m_wSlot7A;                // +0x7A
    u16 m_wSlot7C;                // +0x7C
    u16 m_wSlot7E;                // +0x7E
};

struct ShaderPassCfg_R3
{
    u8 m_Pad00[0x38];
    u64 m_nFlags38;               // +0x38
    const char* m_pszPS40;        // +0x40
    const char* m_pszVS48;        // +0x48
    u8 m_Pad50[0x20];
    u32 m_nVal70;                 // +0x70
    u32 m_nVal74;                 // +0x74
};

struct ShaderPassOut_R3
{
    u32 m_nPad00;
    u32 m_nMode04;                // +0x04
    u64 m_nZero08;                // +0x08
};

struct ShaderComboEntry8_R3
{
    u32 m_nFlags00;
    u32 m_nPad04;
};

struct IShaderDevClear_R3
{
    virtual void D00() = 0; virtual void D01() = 0; virtual void D02() = 0; virtual void D03() = 0;
    virtual void D04() = 0; virtual void D05() = 0; virtual void D06() = 0; virtual void D07() = 0;
    virtual void D08() = 0; virtual void D09() = 0; virtual void D0A() = 0; virtual void D0B() = 0;
    virtual void D0C() = 0; virtual void D0D() = 0; virtual void D0E() = 0; virtual void D0F() = 0;
    virtual void D10() = 0; virtual void D11() = 0; virtual void D12() = 0; virtual void D13() = 0;
    virtual void D14() = 0; virtual void D15() = 0; virtual void D16() = 0; virtual void D17() = 0;
    virtual void D18() = 0; virtual void D19() = 0; virtual void D1A() = 0; virtual void D1B() = 0;
    virtual void D1C() = 0; virtual void D1D() = 0; virtual void D1E() = 0; virtual void D1F() = 0;
    virtual void D20() = 0; virtual void D21() = 0; virtual void D22() = 0; virtual void D23() = 0;
    virtual void D24() = 0; virtual void D25() = 0; virtual void D26() = 0; virtual void D27() = 0;
    virtual void D28() = 0; virtual void D29() = 0; virtual void D2A() = 0; virtual void D2B() = 0;
    virtual void D2C() = 0; virtual void D2D() = 0; virtual void D2E() = 0; virtual void D2F() = 0;
    virtual void CopyResource178(void* pDst, void* pSrc) = 0; // +0x178
    virtual void UpdateSubres180(void* pRes, u32 nSub, void* pBox, void* pData, u32 nRowPitch, u32 nDepthPitch) = 0; // +0x180
    virtual void D31() = 0;
    virtual void ClearRTV190(void* pRTV, const f32* pColor) = 0; // +0x190
};

struct ShaderTexUpdateObj_R3
{
    u8 m_Pad00[0x12];
    u16 m_wDiv12;                 // +0x12
    u32 m_nPad14;
    u32 m_nSize18;                // +0x18
    u8 m_Pad1C[0x144];
    void* m_pResource160;         // +0x160
};

struct ShaderClearSlot128_R3
{
    u8 m_Data[0x80];
};
static_assert(sizeof(ShaderClearSlot128_R3) == 0x80, "ShaderClearSlot128_R3");

extern "C"
{
    extern u32 g_nMatMatrixDirtyMask_R3;
    extern s32 g_anMatMatrixDepths_R3[16];
    extern MatMatrixStacks_R3 g_MatMatrixStacks_R3;
    void MatMatrix_Multiply_R3(MatMatrix64_R3* pOut, const MatMatrix64_R3* pIn, const MatMatrix64_R3* pPrev);

    extern IShaderDevClear_R3* g_pShaderDevCtx_R3;
    s32 Shader_CalcImageMem_R3(s32 w, s32 h, s32 d, s32 nFmt, s32 nMips, u64 nZero);
    void Shader_FlushStage0_R3(s32 nZero);
    void Shader_FlushStage1_R3();
    extern u8* g_pShaderStateA_R3;
    extern u8* g_pShaderStateB_R3;
    void Shader_InitBufTmp_R3(void* pBuf, void* pArg, s32 nSize, u8 bFlag);
    void Shader_FinishBufTmp_R3(void* pBuf);
    extern ShaderTexFormat16_R3 g_ShaderTexFmts_R3[64];
    void Shader_UploadTexInternal_R3(s32 a, s32 b, s32 c, s32 d, void* e, s32 f, s32 g, u8 h);
    extern ShaderTexEntryFull_R3* g_ppShaderTexFullPages_R3[128];
    extern ShaderComboEntry8_R3 g_ShaderComboTable_R3[256];
    extern s32 g_anShaderSlotFreeArray_R3[0x4000][32];
    extern void* (*g_pfnShaderAllocA_R3)();
    extern void* (*g_pfnShaderAllocB_R3)();
    void* Shader_AllocFnA_R3();
    void* Shader_AllocFnB_R3();
    void Shader_OnAllocReady_R3(void* pObj);
    extern void* g_pShaderDefaultMat_R3;
    extern u8 g_bShaderBindEnabled_R3;
    void Shader_OnBindMaterial_R3(void* pMat, u16 wFlag);
    extern u16 g_wShaderColorMask_R3;
    extern ShaderSlotClearMgr_R3* g_pShaderSlotClearMgr_R3;
    void Shader_SetSlotMatrix_R3(void* pSlot, void* pMat, s32 nOne);
    extern ShaderClearSlot128_R3 g_ShaderSlotDataTable_R3[0x4000];
    IShaderTexDim_R3* Shader_GetTexByIdx_R3(s32 nIdx);
    extern u8 g_ShaderZeroArrA_R3[0x200000];
    extern u8 g_ShaderZeroArrB_R3[0x40000];
    extern u8 g_ShaderZeroArrC_R3[0x4000];
    extern s32 g_nShaderResetHighWater_R3;
    extern s32 g_nShaderResetLimit_R3;
    extern s32 g_nShaderResetCursor_R3;
    extern s32 g_nShaderResetFree_R3;
}

// @decomp va=0x140404720 symbol=ShaderTex_UploadWithPitch status=matched name=ShaderTex_UploadWithPitch subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderTex_UploadWithPitch(s32 a, s32 b, s32 w, s32 h, void* pData, s32 nFmt, u8 bFlag)
{
    s32 nBpp = (g_ShaderTexFmts_R3[nFmt + 1].m_bCompressed0F & 1) ? 0 : g_ShaderTexFmts_R3[nFmt + 1].m_nBytes08;
    Shader_UploadTexInternal_R3(a, b, w, h, pData, nFmt, nBpp * w, bFlag);
}

// @decomp va=0x1403d0fd0 symbol=CMatRenderContext_SetSlotMatrix32 status=matched name=CMatRenderContext::vfunc_32 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetSlotMatrix32(void* pThis, s32 nSlot, void* pMat)
{
    (void)pThis;
    Shader_SetSlotMatrix_R3(&g_ShaderSlotDataTable_R3[nSlot + 0x20], pMat, 1);
    u32 nHigh;
    _addcarry_u32(0, nSlot + 0x21, 0, &nHigh);
    u32 nCur = g_nShaderSlotHighWater;
    g_nShaderSlotHighWater = (nCur <= nHigh) ? nHigh : nCur;
}



// ============================================================================
// Wave 4 Batch 4: Zero-callee-saved Math, Matrix & RenderContext helpers
// ============================================================================

#include <math.h>
#include <xmmintrin.h>

struct ShaderMat3x4_R4
{
    f32 m[3][4];
};

struct ShaderMat4x4_R4
{
    f32 m[4][4];
};

struct ShaderSlotLight128_R4
{
    u8 m_Pad00[0x50];
    Vector m_vecDir50;            // +0x50
    f32 m_flPad5C;
    Vector m_vecAxisA60;          // +0x60
    f32 m_flPad6C;
    Vector m_vecAxisB70;          // +0x70
    f32 m_flPad7C;
};
static_assert(sizeof(ShaderSlotLight128_R4) == 0x80, "ShaderSlotLight128_R4");

struct ShaderMatStack_R4
{
    u8 m_Pad00[0x578];
    s32 m_anTop578[6];            // +0x578
    ShaderMat4x4_R4 m_aStacks590[6][16]; // +0x590
};

struct ShaderCamState_R4
{
    Vector m_vecPos00;
    Vector m_vecFwd0C;
    Vector m_vecUp18;
};

struct ShaderDrawCallDesc_R4
{
    void* m_pData00;              // +0x00
    s32 m_nVal08;                 // +0x08
    s32 m_nPad0C;
    s32 m_nVal10;                 // +0x10
};

struct ShaderDrawCallPair_R4
{
    s32 m_nA00;                   // +0x00
    s32 m_nB04;                   // +0x04
};

extern "C"
{
    extern ShaderSlotLight128_R4 g_ShaderLightSlots_R4[];
    extern u32 g_nShaderLightHighWater_R4;
    extern u32 g_nShaderMatDirtyFlags_R4;
    extern ShaderMatStack_R4 g_ShaderMatStack_R4;
    extern ShaderMat4x4_R4 g_ShaderIdentityMat_R4;
    extern f32 g_aflClearColor_R4[4];
    extern u32 g_nCamDirtyFlags_R4;
    extern Vector g_vecCamA_R4;
    extern Vector g_vecCamB_R4;
    extern Vector g_vecCamC_R4;
    extern f32 g_flCamParam_R4;
    extern s32 g_nFrameTimeIdx_R4;
    extern f64 g_flLastFrameTime_R4;
    extern f64 g_aflFrameTimeRing_R4[512];
    extern void* g_pShaderDeviceCtxA_R4;
    extern void* g_pShaderDeviceCtxB_R4;
    extern void Shader_AngleMatrix_R4(const Vector* pAngles, ShaderMat3x4_R4* pMat);
    extern f32 Shader_CalcLineParam_R4(const Vector* pPt, const Vector* pA, const Vector* pB, Vector* pDir);
    extern void Shader_VectorVectors_R4(const Vector* pFwd, Vector* pRight, Vector* pUp);
    extern void Shader_SubmitDraw93_R4(void* pCtxA, void* pData, s32 nVal08, s32 nUnused, s32 nVal10, void* pUnused2, void* pUnused3, void* pCtxB, s32 nA, s32 nB, void* pArg9, void* pUnused4, void* pArg5, s32 nArg6);
    extern void Shader_CreateTexture176_R4(s32 a, s32 b, void* c, s32 d, u16 wFlags);
}



// ============================================================================
// Wave 4 Batch 5: Prong A compact helpers & Prong B shader system routines
// ============================================================================

struct IShaderDevV78_R5
{
    virtual void D00() = 0; virtual void D01() = 0; virtual void D02() = 0; virtual void D03() = 0;
    virtual void D04() = 0; virtual void D05() = 0; virtual void D06() = 0; virtual void D07() = 0;
    virtual void D08() = 0; virtual void D09() = 0; virtual void D0A() = 0; virtual void D0B() = 0;
    virtual void D0C() = 0; virtual void D0D() = 0; virtual void D0E() = 0;
    virtual void Call78(void* pRes, s32 nZero) = 0; // +0x78
};

struct ShaderResSlot32_R5
{
    void* m_pObj00;
    u8 m_Pad08[0x18];
};
static_assert(sizeof(ShaderResSlot32_R5) == 0x20, "ShaderResSlot32_R5");

struct IShaderInner18_R5
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0;
    virtual void Call18() = 0; // +0x18
    virtual void Call20() = 0; // +0x20
};

struct ShaderRefCountSlot16_R5
{
    volatile long m_nRef00;
    u8 m_Pad04[0x0C];
};
static_assert(sizeof(ShaderRefCountSlot16_R5) == 0x10, "ShaderRefCountSlot16_R5");

struct ShaderZeroBlock24_R5
{
    u64 a, b, c;
};

struct IShaderCore40_R5
{
    virtual void C00(); virtual void C01(); virtual void C02(); virtual void C03();
    virtual void C04(); virtual void C05(); virtual void C06(); virtual void C07();
    virtual void Call40(); // +0x40
};

struct IShaderRenderBase660_R5
{
    virtual void R00() = 0; virtual void R01() = 0; virtual void R02() = 0; virtual void R03() = 0;
    virtual void R04() = 0; virtual void R05() = 0; virtual void R06() = 0; virtual void R07() = 0;
    virtual void R08() = 0; virtual void R09() = 0; virtual void R0A() = 0; virtual void R0B() = 0;
    virtual void R0C() = 0; virtual void R0D() = 0; virtual void R0E() = 0; virtual void R0F() = 0;
    virtual void R10() = 0; virtual void R11() = 0; virtual void R12() = 0; virtual void R13() = 0;
    virtual void R14() = 0; virtual void R15() = 0; virtual void R16() = 0; virtual void R17() = 0;
    virtual void R18() = 0; virtual void R19() = 0; virtual void R1A() = 0; virtual void R1B() = 0;
    virtual void R1C() = 0; virtual void R1D() = 0; virtual void R1E() = 0; virtual void R1F() = 0;
    virtual void R20() = 0; virtual void R21() = 0; virtual void R22() = 0; virtual void R23() = 0;
    virtual void R24() = 0; virtual void R25() = 0; virtual void R26() = 0; virtual void R27() = 0;
    virtual void R28() = 0; virtual void R29() = 0; virtual void R2A() = 0; virtual void R2B() = 0;
    virtual void R2C() = 0; virtual void R2D() = 0; virtual void R2E() = 0; virtual void R2F() = 0;
    virtual void R30() = 0; virtual void R31() = 0; virtual void R32() = 0; virtual void R33() = 0;
    virtual void R34() = 0; virtual void R35() = 0; virtual void R36() = 0; virtual void R37() = 0;
    virtual void R38() = 0; virtual void R39() = 0; virtual void R3A() = 0; virtual void R3B() = 0;
    virtual void R3C() = 0; virtual void R3D() = 0; virtual void R3E() = 0; virtual void R3F() = 0;
    virtual void R40() = 0; virtual void R41() = 0; virtual void R42() = 0; virtual void R43() = 0;
    virtual void R44() = 0; virtual void R45() = 0; virtual void R46() = 0; virtual void R47() = 0;
    virtual void R48() = 0; virtual void R49() = 0; virtual void R4A() = 0; virtual void R4B() = 0;
    virtual void R4C() = 0; virtual void R4D() = 0; virtual void R4E() = 0; virtual void R4F() = 0;
    virtual void R50() = 0; virtual void R51() = 0; virtual void R52() = 0; virtual void R53() = 0;
    virtual void R54() = 0; virtual void R55() = 0; virtual void R56() = 0; virtual void R57() = 0;
    virtual void R58() = 0; virtual void R59() = 0; virtual void R5A() = 0; virtual void R5B() = 0;
    virtual void R5C() = 0; virtual void R5D() = 0; virtual void R5E() = 0; virtual void R5F() = 0;
    virtual void R60() = 0; virtual void R61() = 0; virtual void R62() = 0; virtual void R63() = 0;
    virtual void R64() = 0; virtual void R65() = 0; virtual void R66() = 0; virtual void R67() = 0;
    virtual void R68() = 0; virtual void R69() = 0; virtual void R6A() = 0; virtual void R6B() = 0;
    virtual void R6C() = 0; virtual void R6D() = 0; virtual void R6E() = 0; virtual void R6F() = 0;
    virtual void R70() = 0; virtual void R71() = 0; virtual void R72() = 0; virtual void R73() = 0;
    virtual void R74() = 0; virtual void R75() = 0; virtual void R76() = 0; virtual void R77() = 0;
    virtual void R78() = 0; virtual void R79() = 0; virtual void R7A() = 0; virtual void R7B() = 0;
    virtual void R7C() = 0; virtual void R7D() = 0; virtual void R7E() = 0; virtual void R7F() = 0;
    virtual void R80() = 0; virtual void R81() = 0; virtual void R82() = 0; virtual void R83() = 0;
    virtual void R84() = 0; virtual void R85() = 0; virtual void R86() = 0; virtual void R87() = 0;
    virtual void R88() = 0; virtual void R89() = 0; virtual void R8A() = 0; virtual void R8B() = 0;
    virtual void R8C() = 0; virtual void R8D() = 0; virtual void R8E() = 0; virtual void R8F() = 0;
    virtual void R90() = 0; virtual void R91() = 0; virtual void R92() = 0; virtual void R93() = 0;
    virtual void R94() = 0; virtual void R95() = 0; virtual void R96() = 0; virtual void R97() = 0;
    virtual void R98() = 0; virtual void R99() = 0; virtual void R9A() = 0; virtual void R9B() = 0;
    virtual void R9C() = 0; virtual void R9D() = 0; virtual void R9E() = 0; virtual void R9F() = 0;
    virtual void RA0() = 0; virtual void RA1() = 0; virtual void RA2() = 0; virtual void RA3() = 0;
    virtual void RA4() = 0; virtual void RA5() = 0; virtual void RA6() = 0; virtual void RA7() = 0;
    virtual void RA8() = 0; virtual void RA9() = 0; virtual void RAA() = 0; virtual void RAB() = 0;
    virtual void RAC() = 0; virtual void RAD() = 0; virtual void RAE() = 0; virtual void RAF() = 0;
    virtual void RB0() = 0; virtual void RB1() = 0; virtual void RB2() = 0; virtual void RB3() = 0;
    virtual void RB4() = 0; virtual void RB5() = 0; virtual void RB6() = 0; virtual void RB7() = 0;
    virtual void RB8() = 0; virtual void RB9() = 0; virtual void RBA() = 0; virtual void RBB() = 0;
    virtual void RBC() = 0; virtual void RBD() = 0; virtual void RBE() = 0; virtual void RBF() = 0;
    virtual void RC0() = 0; virtual void RC1() = 0; virtual void RC2() = 0; virtual void RC3() = 0;
    virtual void RC4() = 0; virtual void RC5() = 0; virtual void RC6() = 0; virtual void RC7() = 0;
    virtual void RC8() = 0; virtual void RC9() = 0; virtual void RCA() = 0; virtual void RCB() = 0;
    virtual void Call660() = 0; // +0x660
};

struct IShaderDestroyable00_R5
{
    virtual void Destroy00(s32 nFlags) = 0;
};

struct IShaderInner10_R5
{
    virtual void I00() = 0; virtual void I01() = 0;
    virtual IShaderDestroyable00_R5* Detach10() = 0; // +0x10
};

struct IShaderTexture158_R5
{
    virtual void T00() = 0; virtual void T01() = 0; virtual void T02() = 0; virtual void T03() = 0;
    virtual void T04() = 0; virtual void T05() = 0; virtual void T06() = 0; virtual void T07() = 0;
    virtual void T08() = 0; virtual void T09() = 0; virtual void T0A() = 0; virtual void T0B() = 0;
    virtual void T0C() = 0; virtual void T0D() = 0; virtual void T0E() = 0; virtual void T0F() = 0;
    virtual void T10() = 0; virtual void T11() = 0; virtual void T12() = 0; virtual void T13() = 0;
    virtual void T14() = 0; virtual void T15() = 0; virtual void T16() = 0; virtual void T17() = 0;
    virtual void T18() = 0; virtual void T19() = 0; virtual void T1A() = 0; virtual void T1B() = 0;
    virtual void T1C() = 0; virtual void T1D() = 0; virtual void T1E() = 0; virtual void T1F() = 0;
    virtual void T20() = 0; virtual void T21() = 0; virtual void T22() = 0; virtual void T23() = 0;
    virtual void T24() = 0; virtual void T25() = 0; virtual void T26() = 0; virtual void T27() = 0;
    virtual void T28() = 0; virtual void T29() = 0; virtual void T2A() = 0;
    virtual u16 GetFrameTex158(s32 nFrame) = 0; // +0x158
};

struct ShaderCvarInt6C_R5
{
    u8 m_Pad00[0x6C];
    s32 m_nInt6C;                 // +0x6C
};

struct ShaderStdWString_R5
{
    union
    {
        u16 m_awInline[8];
        u16* m_pHeap;
    };
    u64 m_nLen10;                 // +0x10
    u64 m_nCap18;                 // +0x18
};

struct ShaderRenderQueueState_R5
{
    u8 m_Pad00[0x58];
    u8* m_pStack58;               // +0x58
    u8 m_Pad60[0x10];
    s32 m_nDepth70;               // +0x70
};

struct ShaderQueueEntry_R5
{
    u8 m_Pad00[0x08];
    u8* m_pBuf08;                 // +0x08
    u32 m_nPad10;
    u32 m_nReadOff14;             // +0x14
};

extern "C"
{
    extern IShaderDevV78_R5* g_pShaderDev78_R5;
    extern ShaderResSlot32_R5 g_ShaderResTable_R5[];
    extern u32 g_nShaderRingIdx_R5;
    extern void* g_apShaderRing_R5[2];
    extern ShaderRefCountSlot16_R5 g_ShaderRefSlots_R5[];
    extern ShaderZeroBlock24_R5 g_ShaderZeroBlock24_R5;
    extern u8 g_ShaderCore40Raw_R5[];
    extern u16 g_wShaderStateBits_R5;
    extern u8 g_bTexBindEnabled_R5;
    extern u32 g_nShaderMatDirty_R5;
    extern s32 g_anShaderMatTop_R5[6];
    extern void* g_pDefaultShader_R5;
    extern ShaderCvarInt6C_R5* g_pSkyCvar_R5;
    extern void Shader_CreateTex177_R5(s32 a, s32 b, void* c, void* d, u16 wFlags);
    extern void Shader_BindParamD120_R5(void* pParam, s32 nSlot, s32 nFlags, u8 bVal);
    extern IShaderInner18_R5* Shader_GetInner18_R5();
    extern void Shader_PopMatrixInner_R5(s32 nMode);
    extern void Shader_BindTexHandle_R5(s32 nStage, u16 wHandle);
    extern void* Shader_FindByName_R5(const char* pszName);
    extern void* Shader_LoadByName_R5(const char* pszName, s32 a, s32 b, s32 nFlag, u64 nZero);
    extern void Shader_FreeWString_R5(void* pPtr, u64 nBytes);
    [[noreturn]] extern void Shader_InvalidParam_R5();
    extern void Shader_LoadTexParam_R5(void* pParam, s32 nSlot);
}

// --- Prong A: Compact rendering helpers ---

// Test 1 queue dispatcher to see if 14.44 matches `call qword ptr [rax]`
// --- Prong B: Clean call-chain rendering routines ---



// ============================================================================
// Wave 4 Batch 6: Large call-chain Shader & RenderSystem routines (118..330B)
// ============================================================================

#include <string.h>

struct ShaderMatVarRef_R6
{
    u8* m_pDesc00;                // +0x00
    u8* m_pMat08;                 // +0x08
};

struct ShaderErrCtx_R6
{
    void* m_pA00;                 // +0x00
    void* m_pB08;                 // +0x08
    u64 m_nPad10;
    s32 m_nIdx18;                 // +0x18
    s32 m_nMax1C;                 // +0x1C
};

struct IShaderMatObj88_R6
{
    virtual const char* GetName00() = 0; // +0x00
    virtual void M01() = 0; virtual void M02() = 0; virtual void M03() = 0; virtual void M04() = 0;
    virtual void M05() = 0; virtual void M06() = 0; virtual void M07() = 0; virtual void M08() = 0;
    virtual void M09() = 0; virtual void M0A() = 0; virtual void M0B() = 0; virtual void M0C() = 0;
    virtual void M0D() = 0; virtual void M0E() = 0; virtual void M0F() = 0; virtual void M10() = 0;
    virtual void PostLoad88(s32 a, s32 b, s32 c) = 0; // +0x88
};

struct ShaderRingBuf_R6
{
    u8 m_Pad00[0x288];
    u8* m_pRingBase288;           // +0x288
    u64 m_nRingMask290;           // +0x290
    u64 m_nPad298;
    u64 m_nReadPos2A0;            // +0x2A0
    u8 m_Pad2A8[0x2A0];
    u64 m_nSkipLeft548;           // +0x548
    u64 m_nDstCap550;             // +0x550
    u8* m_pDstPtr558;             // +0x558
    u64 m_nRemain560;             // +0x560
};
static_assert(__builtin_offsetof(ShaderRingBuf_R6, m_nRemain560) == 0x560, "m_nRemain560");

extern "C"
{
    extern u8 g_bShaderHighQual_R6;
    extern void* g_apShaderList_R6[];
    extern u8 g_bShaderVerboseErr_R6;
    extern u8 g_ShaderMatDict_R6[];
    extern void Shader_InitLockTmp_R6(void* pBuf, s32 nStart, s32 nCap, u8 bFlag);
    extern void Shader_UnlockTmp_R6(void* pBuf);
    extern s32 Shader_Stricmp_R6(const char* a, const char* b);
    extern void Shader_LoadParamTex_R6(ShaderMatVarRef_R6* pRef, s32 nSlot);
    extern const char* Shader_EvalStringParam_R6(u8* pDescOff, u8* pMat);
    extern const char* Shader_FormatErrLoc_R6(void* pA, void* pB, s32 nCode);
    extern const char* Shader_FormatErrMsg_R6(const char* pszFmt, const char* pszArg, const char* pszLoc);
    extern void Shader_EmitWarning_R6(s32 nLevel, const char* pszFmt, const char* pszMsg);
    extern IShaderMatObj88_R6* Shader_CreateMatInner_R6(void* a, void* b, void* c, void* d, s32 e, s32 f, s32 g);
    extern void Shader_InsertMatDict_R6(void* pDict, const char* pszName, IShaderMatObj88_R6** ppMat);
}

// ============================================================================
// Wave 4 Batch 7: Cat1 clean MaterialSystem, Shader & RenderContext routines
// ============================================================================

struct ShaderDListNode_R7
{
    u8 m_Pad00[0x30];
    ShaderDListNode_R7* m_pPrev30; // +0x30
    ShaderDListNode_R7* m_pNext38; // +0x38
};

struct ShaderRingArena_R7
{
    u8* m_pCur00;                 // +0x00
    u8* m_pEnd08;                 // +0x08
    u64 m_nPad10;
    u8* m_pBase18;                // +0x18
    u8 m_Pad20[0x11];
    u8 m_bFlag31;                 // +0x31
    u8 m_Pad32[0x0E];
    s64 m_nThreshold40;           // +0x40
    u8 m_Pad48[0x18];
    u64 m_nReserve60;             // +0x60
};
static_assert(sizeof(ShaderRingArena_R7) == 0x68, "ShaderRingArena_R7");

struct ShaderFixedArray_R7
{
    u32 m_nHead00;                // +0x00
    u32 m_nTail04;                // +0x04
    u32 m_nStride08;              // +0x08
    u32 m_nCap0C;                 // +0x0C
    u8* m_pData10;                // +0x10
    u32 m_nCount18;               // +0x18
};

struct ShaderPagedList200_R7
{
    u8** m_ppPages00;             // +0x00
    s32 m_nNumPages08;            // +0x08
    s32 m_nShiftAndMask0C;        // +0x0C
    u16 m_wHead10;                // +0x10
    u16 m_wTail12;                // +0x12
    u16 m_wPad14;
    u16 m_wCount16;               // +0x16
    u16 m_wPad18;
    u16 m_wMaxIdx1A;              // +0x1A
};

struct ShaderEdgeDesc_R7
{
    u32* m_pFlags00;              // +0x00
    u32 m_nPad08;
    u8 m_nMode0C;                 // +0x0C
};

struct ShaderEdgeOut_R7
{
    u32 m_nPad00;
    u32 m_nMode04;                // +0x04
    u64 m_nZero08;                // +0x08
};

struct ShaderEdgeState_R7
{
    u8 m_Pad00[0x38];
    u64 m_nFlags38;               // +0x38
    const char* m_pszPS40;        // +0x40
    const char* m_pszVS48;        // +0x48
    const char* m_pszGS50;        // +0x50
    u8 m_Pad58[0x18];
    u32 m_nVal70;                 // +0x70
    u64 m_nVal74;                 // +0x74 (unaligned 8-byte write)
};

struct ShaderScissorRect16_R7
{
    s32 x, y, w, h;
};

struct ShaderRenderCtx163_R7
{
    u8 m_Pad00[0x80];
    ShaderScissorRect16_R7* m_pStack80; // +0x80
    u8 m_Pad88[0x10];
    s32 m_nDepth98;               // +0x98
};

struct IShaderScissorDev_R7
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0;
    virtual void SetScissorRects168(u32 nCount, const ShaderScissorRect16_R7* pRect) = 0; // +0x168
};

struct ShaderTexSlot88_R7
{
    u8 m_Pad00[0x10];
    void* m_pResource10;          // +0x10
    void* m_pSRV18;               // +0x18
    void* m_pUAV20;               // +0x20
    u8 m_Pad28[0x10];
    void* m_pRTV38;               // +0x38
    u8 m_Pad40[0x18];
};
static_assert(sizeof(ShaderTexSlot88_R7) == 0x58, "ShaderTexSlot88_R7");

struct IShaderBumpAlloc_R7
{
    virtual void* Alloc00(u32 nSize, u32 nAlign) = 0; // +0x00
};

struct ShaderBumpChunk_R7
{
    ShaderBumpChunk_R7* m_pNext00; // +0x00
    u32 m_nCap08;                  // +0x08
    u32 m_nUsed0C;                 // +0x0C
};

struct ShaderBumpPool_R7
{
    IShaderBumpAlloc_R7* m_pAlloc00; // +0x00
    u32 m_nChunkSize08;              // +0x08
    u32 m_nPad0C;
    u64 m_nPad10;
    ShaderBumpChunk_R7* m_pCur18;    // +0x18
};

struct IShaderD3DResDesc_R7
{
    virtual void R00() = 0; virtual void R01() = 0; virtual void R02() = 0; virtual void R03() = 0;
    virtual void R04() = 0; virtual void R05() = 0; virtual void R06() = 0; virtual void R07() = 0;
    virtual void GetDesc40(void* pDesc) = 0; // +0x40
    virtual void R09() = 0;
    virtual void GetBufDesc50(void* pDesc) = 0; // +0x50
};

struct IShaderD3DCtxMap_R7
{
    virtual void C00() = 0; virtual void C01() = 0; virtual void C02() = 0; virtual void C03() = 0;
    virtual void C04() = 0; virtual void C05() = 0; virtual void C06() = 0; virtual void C07() = 0;
    virtual void C08() = 0; virtual void C09() = 0; virtual void C0A() = 0; virtual void C0B() = 0;
    virtual void C0C() = 0; virtual void C0D() = 0;
    virtual s32 Map70(void* pRes, u32 nSub, s32 nMapType, u32 nFlags, void* pMapped) = 0; // +0x70
    virtual void Unmap78(void* pRes, u32 nSub) = 0; // +0x78
    virtual void C10() = 0; virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0;
    virtual void C14() = 0; virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0;
    virtual void C18() = 0; virtual void C19() = 0; virtual void C1A() = 0; virtual void C1B() = 0;
    virtual void C1C() = 0; virtual void C1D() = 0; virtual void C1E() = 0; virtual void C1F() = 0;
    virtual void C20() = 0; virtual void C21() = 0; virtual void C22() = 0; virtual void C23() = 0;
    virtual void C24() = 0; virtual void C25() = 0; virtual void C26() = 0; virtual void C27() = 0;
    virtual void C28() = 0; virtual void C29() = 0; virtual void C2A() = 0; virtual void C2B() = 0;
    virtual void C2C() = 0; virtual void C2D() = 0; virtual void C2E() = 0; virtual void C2F() = 0;
    virtual void C30() = 0; virtual void C31() = 0; virtual void C32() = 0; virtual void C33() = 0;
    virtual void C34() = 0; virtual void C35() = 0; virtual void C36() = 0; virtual void C37() = 0;
    virtual void C38() = 0;
    virtual void CopySubresRegion1C8(void* pDst, u32 nDstSub, void* pSrc, u32 nSrcSub, u32 nFmt) = 0; // +0x1C8
};

struct IShaderD3DDevCreate_R7
{
    virtual void D00() = 0; virtual void D01() = 0; virtual void D02() = 0; virtual void D03() = 0;
    virtual void D04() = 0; virtual void D05() = 0; virtual void D06() = 0;
    virtual s32 CreateSRV38(void* pRes, const void* pDesc, void* ppOut) = 0; // +0x38
    virtual s32 CreateUAV40(void* pRes, const void* pDesc, void* ppOut) = 0; // +0x40
    virtual void SetVS48(void* pShader, void* pClasses, u32 nCount) = 0; // +0x48
};

struct IShaderSwapChain_R7
{
    virtual s32 QueryInterface00(const void* pIID, void** ppOut) = 0; // +0x00
    virtual u32 AddRef08() = 0;
    virtual u32 Release10() = 0; // +0x10
    virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
    virtual s32 EnumOutputs38(u32 nIdx, void** ppOut) = 0; // +0x38
    virtual void S08() = 0; virtual void S09() = 0;
    virtual s32 SetFullscreen50(s32 bFullscreen, void* pTarget) = 0; // +0x50
    virtual s32 GetFullscreen58(s32* pbFullscreen, void** ppTarget) = 0; // +0x58
    virtual s32 SetMaxLatency60(s32 nLatency) = 0; // +0x60
};

struct IShaderSwapChainExt_R7
{
    virtual void E00() = 0; virtual void E01() = 0; virtual void E02() = 0; virtual void E03() = 0;
    virtual void E04() = 0; virtual void E05() = 0; virtual void E06() = 0; virtual void E07() = 0;
    virtual void E08() = 0; virtual void E09() = 0; virtual void E0A() = 0; virtual void E0B() = 0;
    virtual s32 GetDesc60(void* pDesc) = 0; // +0x60
};

struct IShaderMatSysFind_R7
{
    virtual void M00() = 0; virtual void M01() = 0; virtual void M02() = 0; virtual void M03() = 0;
    virtual void M04() = 0; virtual void M05() = 0; virtual void M06() = 0; virtual void M07() = 0;
    virtual void M08() = 0; virtual void M09() = 0; virtual void M0A() = 0; virtual void M0B() = 0;
    virtual void M0C() = 0; virtual void M0D() = 0; virtual void M0E() = 0; virtual void M0F() = 0;
    virtual void M10() = 0; virtual void M11() = 0; virtual void M12() = 0; virtual void M13() = 0;
    virtual void M14() = 0; virtual void M15() = 0; virtual void M16() = 0; virtual void M17() = 0;
    virtual void M18() = 0; virtual void M19() = 0; virtual void M1A() = 0; virtual void M1B() = 0;
    virtual void M1C() = 0; virtual void M1D() = 0; virtual void M1E() = 0; virtual void M1F() = 0;
    virtual void M20() = 0; virtual void M21() = 0; virtual void M22() = 0; virtual void M23() = 0;
    virtual void M24() = 0; virtual void M25() = 0; virtual void M26() = 0; virtual void M27() = 0;
    virtual void M28() = 0; virtual void M29() = 0; virtual void M2A() = 0; virtual void M2B() = 0;
    virtual void M2C() = 0; virtual void M2D() = 0; virtual void M2E() = 0; virtual void M2F() = 0;
    virtual void M30() = 0; virtual void M31() = 0; virtual void M32() = 0; virtual void M33() = 0;
    virtual void M34() = 0; virtual void M35() = 0; virtual void M36() = 0; virtual void M37() = 0;
    virtual void M38() = 0; virtual void M39() = 0; virtual void M3A() = 0; virtual void M3B() = 0;
    virtual void M3C() = 0; virtual void M3D() = 0; virtual void M3E() = 0; virtual void M3F() = 0;
    virtual void M40() = 0; virtual void M41() = 0; virtual void M42() = 0; virtual void M43() = 0;
    virtual void M44() = 0; virtual void M45() = 0; virtual void M46() = 0; virtual void M47() = 0;
    virtual void M48() = 0; virtual void M49() = 0; virtual void M4A() = 0; virtual void M4B() = 0;
    virtual void M4C() = 0; virtual void M4D() = 0; virtual void M4E() = 0; virtual void M4F() = 0;
    virtual void M50() = 0; virtual void M51() = 0; virtual void M52() = 0; virtual void M53() = 0;
    virtual void M54() = 0; virtual void M55() = 0; virtual void M56() = 0; virtual void M57() = 0;
    virtual void M58() = 0; virtual void M59() = 0; virtual void M5A() = 0; virtual void M5B() = 0;
    virtual void M5C() = 0; virtual void M5D() = 0; virtual void M5E() = 0; virtual void M5F() = 0;
    virtual void M60() = 0; virtual void M61() = 0; virtual void M62() = 0; virtual void M63() = 0;
    virtual void M64() = 0; virtual void M65() = 0; virtual void M66() = 0; virtual void M67() = 0;
    virtual void M68() = 0; virtual void M69() = 0; virtual void M6A() = 0; virtual void M6B() = 0;
    virtual void M6C() = 0; virtual void M6D() = 0;
    virtual void ShutdownA370() = 0; // +0x370
    virtual void* FindTex378(const char* pszName, bool bCreate) = 0; // +0x378
};

struct IShaderMatCompare_R7
{
    virtual void M00() = 0; virtual void M01() = 0; virtual void M02() = 0; virtual void M03() = 0;
    virtual void M04() = 0; virtual void M05() = 0; virtual void M06() = 0; virtual void M07() = 0;
    virtual void M08() = 0; virtual void M09() = 0; virtual void M0A() = 0;
    virtual void* GetShader58() = 0; // +0x58
};

struct IShaderMatCtx19_R7
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0;
    virtual IShaderMatCompare_R7* GetRealMat5F8() = 0; // +0x5F8
};

struct IShaderVisCap_R7
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B();
    virtual void V2C();
    virtual bool SupportsVis168(); // +0x168
};

struct ShaderComTriple32_R7
{
    IShaderSwapChain_R7* m_pA00;
    IShaderSwapChain_R7* m_pB08;
    IShaderSwapChain_R7* m_pC10;
    u64 m_nPad18;
};
static_assert(sizeof(ShaderComTriple32_R7) == 0x20, "ShaderComTriple32_R7");

struct IShaderCvarSys_R7
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0;
    virtual void Register48(void* pCmd) = 0; // +0x48
    virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void* FindVar60(const char* pszName) = 0; // +0x60
};

struct IShaderConCmdBase_R7
{
    virtual void V00() = 0;
    virtual bool IsCommand08() = 0; // +0x08
    virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0;
    virtual const char* GetName30() = 0; // +0x30
};

struct IShaderCvarRef_R7
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual void CopyFrom18(void* pSrc) = 0; // +0x18
};

struct IShaderSubCap18_R7
{
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual u32 GetMax18(); // +0x18
};

struct ShaderNodePrint_R7
{
    const char* m_pszName00;      // +0x00
    u8 m_Val08[0x10];             // +0x08
    ShaderNodePrint_R7* m_pNext18; // +0x18
};

struct ShaderD3DBufDesc24_R7
{
    u32 m_nByteWidth00;
    u32 m_nUsage04;
    u32 m_nBindFlags08;
    u32 m_nCPUAccess0C;
    u32 m_nMiscFlags10;
    u32 m_nStride14;
};

struct ShaderD3DViewDesc24_R7
{
    u32 m_nFmt00;
    u32 m_nDim04;
    u32 m_nFirst08;
    u32 m_nNumElems0C;
    u32 m_nFlags10;
    u32 m_nPad14;
};

struct ShaderBloomCBuf20_R7
{
    u32 d[5];
};

struct ShaderBoxCBuf32_R7
{
    u32 d0;
    u32 d1;
    u32 d2;
    u32 dPad;
    __m128i v10;
};

struct ShaderD3DMapped16_R7
{
    void* m_pData00;
    u32 m_nRowPitch08;
    u32 m_nDepthPitch0C;
};

extern "C"
{
    extern u8 g_ShaderDListSentinel_R7[];
    extern ShaderDListNode_R7* g_pShaderDListHead_R7;
    extern ShaderDListNode_R7* g_pShaderDListTail_R7;
    extern u64 g_nShaderDListCount_R7;
    extern bool Shader_DListCheck_R7(void* pList, ShaderDListNode_R7* pNode, void* pSentinel);

    extern s32 g_nQueuedFrameZero_R7;
    extern s32 g_nQueuedBufIdx_R7;
    extern ShaderRingArena_R7 g_aQueuedArenas_R7[2];
    extern void Shader_RingFlush_R7(ShaderRingArena_R7* pArena, u8* pEnd, u8* pBase);

    extern u64 g_anShaderFmtCaps_R7[];
    extern void Shader_EdgeSetup_R7(u32 nFlags, u8 nMode, ShaderEdgeState_R7* pState);
    extern IShaderScissorDev_R7* g_pShaderScissorDev_R7;

    extern s16 g_wShaderTexBase_R7;
    extern s16 g_wShaderTexSpecial_R7;
    extern s16 g_wShaderTexOffset_R7;
    extern ShaderTexSlot88_R7* g_ppShaderTexPages_R7[];
    extern IShaderTexture158_R5* Shader_FindTexByName_R7(const char* pszName);
    extern IShaderTexture158_R5* Shader_FindTexByIdx_R7(s32 nIdx);

    extern void (*g_apfnShaderCleanup64_R7[])(void* pObj);
    extern ShaderFixedArray_R7 g_ShaderGlobalPool_R7;

    extern IShaderD3DCtxMap_R7* g_pShaderD3DCtx_R7;
    extern IShaderD3DDevCreate_R7* g_pShaderD3DDev_R7;
    extern IShaderSwapChain_R7* g_pShaderDXGIDev_R7;
    extern u8 g_ShaderDXGIIID_R7[16];
    extern s32 Shader_Atoi_R7(const char* pszStr);

    extern IShaderMatCompare_R7* g_pShaderCurBoundMat_R7;

    extern u8 g_ShaderVisCapRaw_R7[];
    extern void* g_pShaderVisVS_R7;
    extern void Shader_SetVSCombo_R7(s32 nCombo);
    extern bool Shader_SetPSCombo_R7(s32 a, s32 b, s32 c);

    extern IShaderMatSysFind_R7* g_pShaderMatSys_R7;
    extern IShaderSwapChain_R7* g_pShaderSwapChain_R7;
    extern IShaderSwapChain_R7* g_pShaderAdapter_R7;
    extern u8 g_bShaderFullscreenState_R7;
    extern f32 g_flShaderGamma_R7;
    extern void Shader_ShutdownA_R7();
    extern void Shader_ShutdownB_R7();
    extern void Shader_ShutdownC_R7();
    extern void Shader_ApplyGamma_R7(f32 flGamma);
    extern void* g_pShaderSwapAux_R7;
    extern __m128i g_ShaderSwapZero16_R7;
    extern void* g_pShaderCtxPtr_R7;

    extern ShaderComTriple32_R7 g_aShaderComPool_R7[2048];
    extern u8 g_ShaderComCritSec_R7[40];
    extern ShaderFixedArray_R7 g_ShaderComFixedArr_R7;
    __declspec(dllimport) void __stdcall Shader_EnterCS_R7(void* pCS);
    __declspec(dllimport) void __stdcall Shader_LeaveCS_R7(void* pCS);

    extern IShaderCvarSys_R7* g_pShaderCvarSys_R7;

    extern u32 g_nShaderLodCur_R7;
    extern u8 g_ShaderLodCapRaw_R7[];
    extern IShaderSwapChain_R7* g_apShaderLodObjs_R7[32];
    extern void Shader_OnLodChangeA_R7();
    extern void Shader_OnLodChangeB_R7();

    extern void Shader_PrintFmt_R7(const char* pszFmt, ...);
    extern void Shader_PrintVal_R7(void* pVal, s32 nDepth);
}

// ============================================================================
// Wave 4 Batch 8: Straight-Line Shader, RenderContext & Cat2 Rendering Helpers
// ============================================================================

struct IShaderDepthCreate_R8
{
    virtual void D00() = 0; virtual void D01() = 0; virtual void D02() = 0; virtual void D03() = 0;
    virtual void D04() = 0; virtual void D05() = 0; virtual void D06() = 0; virtual void D07() = 0;
    virtual void D08() = 0; virtual void D09() = 0; virtual void D0A() = 0; virtual void D0B() = 0;
    virtual void D0C() = 0; virtual void D0D() = 0; virtual void D0E() = 0; virtual void D0F() = 0;
    virtual void D10() = 0; virtual void D11() = 0; virtual void D12() = 0; virtual void D13() = 0;
    virtual void D14() = 0;
    virtual s32 CreateDepthStencilA8(const void* pDesc, void** ppOut) = 0; // +0xA8
};

struct ShaderDepthDesc_R8
{
    u32 m_bDepthEnable00;
    u32 m_nDepthWriteMask04;
    u32 m_nDepthFunc08;
    u32 m_bStencilEnable0C;
    u8 m_nStencilReadMask10;
    u8 m_nStencilWriteMask11;
    u16 m_wPad12;
    u32 m_nFrontFail14;
    u32 m_nFrontDepthFail18;
    u32 m_nFrontPass1C;
    u32 m_nFrontFunc20;
    u32 m_nBackFail24;
    u32 m_nBackDepthFail28;
    u32 m_nBackPass2C;
    u32 m_nBackFunc30;
};

struct IShaderTexRef98_R8
{
    virtual void* GetName00() = 0; // +0x00
    virtual void T01() = 0; virtual void T02() = 0;
    virtual s32 GetWidth18() = 0; // +0x18
    virtual s32 GetHeight20() = 0; // +0x20
    virtual s32 GetHeight28() = 0; // +0x28
    virtual void T06() = 0; virtual void T07() = 0; virtual void T08() = 0; virtual void T09() = 0;
    virtual void T0A() = 0; virtual void T0B() = 0; virtual void T0C() = 0; virtual void T0D() = 0;
    virtual void T0E() = 0; virtual void T0F() = 0; virtual void T10() = 0;
    virtual void InitTex88(s32 a, s32 b, s32 c) = 0; // +0x88
    virtual s32 GetTotalSize90() = 0; // +0x90
    virtual void AddRef98() = 0; // +0x98
};

struct IShaderHwCfg_R8
{
    virtual void H00() = 0; virtual void H01() = 0; virtual void H02() = 0; virtual void H03() = 0;
    virtual void H04() = 0; virtual void H05() = 0; virtual void H06() = 0; virtual void H07() = 0;
    virtual void H08() = 0; virtual void H09() = 0; virtual void H0A() = 0; virtual void H0B() = 0;
    virtual void H0C() = 0; virtual void H0D() = 0; virtual void H0E() = 0; virtual void H0F() = 0;
    virtual void H10() = 0; virtual void H11() = 0; virtual void H12() = 0; virtual void H13() = 0;
    virtual void H14() = 0; virtual void H15() = 0; virtual void H16() = 0; virtual void H17() = 0;
    virtual void H18() = 0; virtual void H19() = 0; virtual void H1A() = 0; virtual void H1B() = 0;
    virtual void H1C() = 0; virtual void H1D() = 0; virtual void H1E() = 0; virtual void H1F() = 0;
    virtual void H20() = 0; virtual void H21() = 0; virtual void H22() = 0; virtual void H23() = 0;
    virtual void H24() = 0;
    virtual bool SupportsFeature128() = 0; // +0x128
    virtual void H26() = 0; virtual void H27() = 0; virtual void H28() = 0; virtual void H29() = 0;
    virtual void H2A() = 0; virtual void H2B() = 0; virtual void H2C() = 0; virtual void H2D() = 0;
    virtual void H2E() = 0; virtual void H2F() = 0;
    virtual u8* GetCfgData180() = 0; // +0x180
};

struct ShaderSlot128Flags_R8
{
    u8 m_Pad00[0x5C];
    u32 m_nFlags5C;               // +0x5C
    u8 m_Pad60[0x20];
};
static_assert(sizeof(ShaderSlot128Flags_R8) == 0x80, "ShaderSlot128Flags_R8");

struct ShaderSlotBaseObj_R8
{
    u8 m_Pad00[0x12CFA0];
    ShaderSlot128Flags_R8 m_aSlots[64];
};

struct ShaderAsyncSlot64_R8
{
    u8 m_nState00;
    u8 m_Pad01[0x3F];
};
static_assert(sizeof(ShaderAsyncSlot64_R8) == 0x40, "ShaderAsyncSlot64_R8");

struct ShaderRefInc16_R8
{
    volatile long m_nCount00;
    u8 m_Pad04[0x0C];
};
static_assert(sizeof(ShaderRefInc16_R8) == 0x10, "ShaderRefInc16_R8");

struct ShaderSlotRecord40_R8
{
    u64 m_nF00;
    u8* m_pOwner08;               // +0x08
    void* m_pSub10;               // +0x10
    u64* m_pBlock18;              // +0x18
    u64 m_nF20;
};
static_assert(sizeof(ShaderSlotRecord40_R8) == 0x28, "ShaderSlotRecord40_R8");

struct ShaderSlotMgr_R8
{
    u8 m_Pad00[0x30];
    ShaderSlotRecord40_R8* m_pSlots30; // +0x30
    u8* m_pUsed38;                     // +0x38
    u64 m_nPad40;
    s32 m_nActive48;                   // +0x48
};

struct ShaderCBuf16_R8
{
    u32 d[4];
};

extern "C"
{
    extern ShaderCvarInt6C_R5* g_pShaderDepthCvar_R8;
    extern IShaderDepthCreate_R8* g_pShaderDepthDev_R8;
    extern u16 g_wShaderTSAATex_R8;
    extern void Shader_InitTextureParam_R8(void* pParams, s32 nSlot, u32 nFlags, bool bFlag);
    extern s32 g_nShaderArenaRefCount_R8;
    extern s32 g_nShaderArenaIdxA_R8;
    extern s32 g_nShaderArenaIdxB_R8;
    extern u8 g_ShaderArenaA_R8[0x68];
    extern u8 g_ShaderArenaB_R8[0x68];
    extern void Shader_InitArenaMem_R8(void* pArena, const char* pszName, u32 nMax, u32 nMin, u32 nUnused, u64 nAlign);
    extern void Shader_MemCpy_R8(void* pDst, const void* pSrc, u64 nSize);
    extern ShaderSlotMgr_R8* g_pShaderSlotMgr_R8;
    extern void Shader_ReleaseSubObj_R8(void* pSub);
    extern IShaderTexRef98_R8* Shader_CreateTexInner_R8(void* a, void* b, void* c, void* d, s32 nOne, s32 e, s32 f);
    extern u8 g_ShaderTexDict_R8[];
    extern void Shader_InsertTexDict_R8(void* pDict, void* pName, IShaderTexRef98_R8** ppTex);
    extern void* g_apShaderSysTable_R8[32];
    extern s32 Shader_Vsnprintf_R8(char* pDst, s64 nCap, const char* pszFmt, va_list ap);
    extern s32 Shader_Strlen_R8(const char* pszStr, s64 nMax);
    extern u8 g_ShaderAsyncCritSec_R8[40];
    extern ShaderAsyncSlot64_R8 g_aShaderAsyncSlots_R8[256];
    extern IShaderTexRef98_R8* Shader_FindTexByNameRef_R8(const char* pszName);
    extern IShaderTexRef98_R8* Shader_FindTexByIdxRef_R8(s32 nIdx);
    extern IShaderHwCfg_R8* g_pShaderHwCfg_R8;
    extern ShaderSlotBaseObj_R8 g_ShaderSlotBase_R8;
    extern u32 g_nShaderSlotHighWater36_R8;
    extern void Shader_SetSlot36Tail_R8(void* pSlot, void* pData);
    extern ShaderRefInc16_R8 g_aShaderRefPool_R8[1024];
    extern u8 g_ShaderCoreRaw_R8[];
}




// ============================================================================
// Wave 4 Batch 9: Shader & Render Context Loops, Clones, and Compact Helpers
// ============================================================================

struct ShaderCallback24_R9
{
    void (*m_pfnCb00)(void* pCtx);
    void* m_pCtx08;
    u16 m_wPad10;
    u16 m_wNext12;
    u32 m_nPad14;
};
static_assert(sizeof(ShaderCallback24_R9) == 0x18, "ShaderCallback24_R9");

struct IShaderResetSlot_R9
{
    virtual void V00() = 0; virtual void V01() = 0;
    virtual void Reset10() = 0; // +0x10
    virtual u32 GetCap18() = 0; // +0x18
};

struct IShaderRelease168_R9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0;
    virtual void Release168(s32 bForce) = 0; // +0x168
};

struct IShaderCtxFlag630_R9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0;
    virtual void OnFlagChanged630() = 0; // +0x630 (slot 0xC6)
};

struct IShaderSubDel_R9
{
    virtual void Delete00(s32 bFree) = 0; // +0x00
};

struct IShaderSubGet_R9
{
    virtual void V00() = 0; virtual void V01() = 0;
    virtual IShaderSubDel_R9* GetObj10() = 0; // +0x10
};

struct IShaderDX11Unmap78_R9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0;
    virtual void Unmap78(void* pRes, u32 nSub) = 0; // +0x78
};

struct ShaderBufSlot32_R9
{
    void* m_pRes00;
    u64 m_nPad08;
    u64 m_nPad10;
    u64 m_nPad18;
};
static_assert(sizeof(ShaderBufSlot32_R9) == 0x20, "ShaderBufSlot32_R9");

struct ShaderQueueEntryA0_R9
{
    void* m_pTarget00;
    u8 m_Pad08[0x98];
};
static_assert(sizeof(ShaderQueueEntryA0_R9) == 0xA0, "ShaderQueueEntryA0_R9");

struct ShaderQueuedStack_R9
{
    u8 m_Pad00[0x58];
    ShaderQueueEntryA0_R9* m_pEntries58;
    u8 m_Pad60[0x10];
    s32 m_nDepth70;
};

struct ShaderPoolItem16_R9
{
    u8 m_Data[0x10];
};
static_assert(sizeof(ShaderPoolItem16_R9) == 0x10, "ShaderPoolItem16_R9");

struct ShaderCmdItem16_R9
{
    void (*m_pfnExec00)(u32 a, u32 b);
    u32 m_nArg08;
    u32 m_nArg0C;
};

struct ShaderParseCtx_R9
{
    u8* m_pInfo00;
    void* m_pSource08;
    void* m_pParam10;
    u8 m_Pad18[0x08];
    s32 m_nErrorCount20;
};

extern "C"
{
    extern void Shader_ResetTexState_R9();
    extern void Shader_InitRing_R9(void* pRing, void* pBuf, s32 nSize);
    extern u8 g_ShaderRingObj_R9[16];
    extern s32 g_nShaderRingHead_R9;
    extern u32 g_nShaderRingHighWater_R9;
    extern u16 g_wShaderCbHead_R9;
    extern ShaderCallback24_R9* g_pShaderCbPool_R9;

    extern u8 g_ShaderArenaA_R9[0x200000];
    extern ShaderPoolItem16_R9 g_ShaderArenaB_R9[0x4000];
    extern u8 g_ShaderArenaFlags_R9[0x4000];
    extern s32 g_nShaderArenaLimitA_R9;
    extern s32 g_nShaderArenaLimitB_R9;
    extern s32 g_nShaderArenaBase_R9;
    extern s32 g_nShaderArenaCap_R9;
    extern void Shader_MemSetZero_R9(void* pDst, s32 nVal, u64 nBytes);

    extern u32 g_nShaderMaxAniso_R9;
    extern u8 g_ShaderCapsRaw_R9[];
    extern void Shader_RebuildSamplers_R9();
    extern IShaderResetSlot_R9* g_apShaderSamplers_R9[32];
    extern void Shader_PostSamplerReset_R9();

    extern s32 g_nShaderTexCount_R9;
    extern IShaderRelease168_R9* g_apShaderTextures_R9[256];

    extern void* Shader_GetErrorToken_R9(void* pSource, void* pParam, s32 nLine);
    extern const char* Shader_FormatError_R9(const char* pszFmt, void* pTok);
    extern u8 g_bShaderLogErrors_R9;
    extern void Shader_LogMsg_R9(s32 nChannel, const char* pszFmt, const char* pszMsg);

    extern u8 g_nShaderListenerCount_R9;
    extern void* g_apShaderListeners_R9[256];

    extern void* g_ShaderRefBaseVt_R9[];
    extern void* g_ShaderRefDerivedVt_R9[];
    extern void Shader_CopyRef16_R9(void* pSrc, void* pDst);

    extern void Shader_FlushStageA_R9(s32 nZero);
    extern void Shader_FlushStageB_R9();
    extern void Shader_ClearRenderTable_R9();
    extern u8* g_pShaderStateA_R9;
    extern u8* g_pShaderStateB_R9;

    extern void* Shader_AllocBucket_R9(void* pPool, u32 nBucket);
    extern void Shader_VirtualFree_R9(void* pAddr, u64 nSize, u32 nType);
    extern void* Shader_GetAlignedPool_R9(u32 nKey);
    extern void* Shader_GetUnalignedPool_R9(u32 nKey);
    extern void* Shader_LockPoolEntry_R9(void* pPool);
    extern void Shader_InitStringBuf_R9(void* pBuf, void* pSrc, s32 nCap, u8 bFlag);
    extern void Shader_FreeStringBuf_R9(void* pBuf);
    extern void* Shader_CreateDynBuf_R9(s32 a, s32 b, void* c, s32 d, u16 wFlags);
    extern u32 g_nShaderDirtyMask_R9;
    extern s32 g_anShaderStackDepth_R9[16];
    extern IShaderDX11Unmap78_R9* g_pShaderImmCtx_R9;
    extern ShaderBufSlot32_R9 g_aShaderBufSlots_R9[2048];
    extern void Shader_PopMatrixStack_R9(s32 nStack);
    extern u32 g_nShaderMemCur_R9;
    extern u32 g_nShaderMemPrev_R9;
    extern volatile s64 g_nShaderMemDelta_R9;
    extern u8* g_pShaderDeviceState_R9;
    extern u16 g_wShaderStateDirty_R9;
    extern u16 g_wShaderStateFlags_R9;
    extern u8 g_bShaderTexReady_R9;
    extern void Shader_BindTextureSlot_R9(s32 nUnit, u16 wHandle);
    extern u32 g_nShaderRingWriteIdx_R9;
    extern void* g_apShaderRingSlots_R9[2];
}

// @decomp va=0x1403d2ba0 symbol=CMatRenderContextBase_SetBoolFlag154_R9 status=matched name=CMatRenderContextBase::vfunc_154 subsys=rendering
extern "C" DECOMP_NOINLINE bool CMatRenderContextBase_SetBoolFlag154_R9(u8* pThis, bool bVal)
{
    u8 nFlags = *(u8*)(pThis + 0xF8);
    if (bVal != ((nFlags & 1u) != 0))
    {
        *(u8*)(pThis + 0xF8) = (nFlags & 0xFEu) | (u8)bVal;
        ((IShaderCtxFlag630_R9*)pThis)->OnFlagChanged630();
        return !bVal;
    }
    return bVal;
}

// @decomp va=0x1404421d0 symbol=Shader_AcquirePoolEntry_R9 status=matched name=Shader_AcquirePoolEntry_R9 subsys=rendering
extern "C" DECOMP_NOINLINE void* Shader_AcquirePoolEntry_R9(u32 nKey)
{
    void* (*pfn)(u32) = (nKey & 3u) ? Shader_GetUnalignedPool_R9 : Shader_GetAlignedPool_R9;
    void* pPool = pfn(nKey);
    if (!pPool)
        return 0;
    return Shader_LockPoolEntry_R9(pPool);
}


// ============================================================================
// Wave 4 Batch 10: Mathlib Straight-Line Quaternion/Matrix & Compact Render Helpers
// ============================================================================

struct ShaderQuat4_R10
{
    f32 x, y, z, w;
};

struct ShaderMat3x4_R10
{
    f32 m[3][4];
};

struct IShaderDepthDec_R10
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void OnPop660() = 0; // +0x660 (slot 0xCC)
};

struct ShaderConMemberA_R10
{
    u64 m_nPad00;
    u8* m_pObj08;
    u8 m_Pad10[0x10];
    void (*m_pfn20)(u8* pObj);
    s32 m_nAdj28;
};

struct ShaderConMemberB_R10
{
    u8 m_Pad00[0x10];
    u8* m_pObj10;
    void (*m_pfn18)(u8* pObj);
    s32 m_nAdj20;
};

struct ShaderZeroBlock24_R10
{
    __m128 m_vZero00;
    u64 m_nZero10;
};

extern "C"
{
    extern ShaderZeroBlock24_R10 g_ShaderZeroBlock24_R10;
}

// ============================================================================
// Wave 4 Batch 11: Large Straight-Line br=0 Rendering & Mathlib Routines
// ============================================================================

struct ShaderRenderLightSlot128_R11
{
    u8 m_Pad00[0x10];
    f32 m_flDirX10;
    f32 m_flDirY14;
    f32 m_flDirZ18;
    f32 m_flPad1C;
    f32 m_flPosA20[3];
    f32 m_flPad2C;
    f32 m_flPosB30[3];
    u8 m_Pad3C[0x44];
};
static_assert(sizeof(ShaderRenderLightSlot128_R11) == 0x80, "ShaderRenderLightSlot128_R11");

struct ShaderLightBank_R11
{
    u8 m_Pad00[0x12CFC0];
    ShaderRenderLightSlot128_R11 m_aSlots[64];
};

struct ShaderRenderState160_R11
{
    u8 m_Data[0x8C];
    s32 m_nParam8C;
    s32 m_nParam90;
    s32 m_nParam94;
    s32 m_nParam98;
    u32 m_nPad9C;
};
static_assert(sizeof(ShaderRenderState160_R11) == 0xA0, "ShaderRenderState160_R11");

struct ShaderStateStack_R11
{
    u8 m_Pad00[0x58];
    ShaderRenderState160_R11* m_pStack58;
    u8 m_Pad60[0x10];
    s32 m_nDepth70;
};

struct ShaderBufPair16_R11
{
    void* m_pBuf00;
    void* m_pSrv08;
};
static_assert(sizeof(ShaderBufPair16_R11) == 0x10, "ShaderBufPair16_R11");

struct ShaderDX11BufDesc24_R11
{
    u32 m_nByteWidth00;
    u32 m_nUsage04;
    u64 m_nBindFlags08;
    u64 m_nMiscFlags10;
};

struct ShaderDX11SubRes16_R11
{
    void* m_pSysMem00;
    u32 m_nPitch08;
    u32 m_nSlicePitch0C;
};

struct ShaderDX11SrvDesc16_R11
{
    u32 m_nFormat00;
    u64 m_nDimAndFirst04;
    u32 m_nNumElems0C;
};

struct IShaderDX11Device_R11
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual s32 CreateBuffer18(const ShaderDX11BufDesc24_R11* pDesc, const ShaderDX11SubRes16_R11* pInit, void** ppBuf) = 0; // +0x18
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual s32 CreateSRV38(void* pRes, const ShaderDX11SrvDesc16_R11* pDesc, void** ppSrv) = 0; // +0x38
};

struct IShaderModMap_R11
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0;
    virtual s32 Map70(void* pRes, u32 nSub, u32 nType, u32 nFlags, void* pMapped) = 0; // +0x70
    virtual void Unmap78(void* pRes, u32 nSub) = 0; // +0x78
};

struct IShaderTexQuery158_R11
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0;
    virtual u16 GetTexHandle158(s32 nIdx) = 0; // +0x158
};

struct ShaderModData_R11
{
    u8 m_Pad00[0x18];
    s32 m_nTexIdx18;
    u32 m_nPad1C;
    u8 m_Pad20[0x08];
    IShaderTexQuery158_R11* m_pTexMgr28;
    f32 m_flVals30[6];
};

struct ShaderModState_R11
{
    u8 m_Pad00[0x10];
    void* m_pConstBuf10;
    u8 m_Pad18[0x60];
    u16 m_wTexHandle78;
};

struct ShaderModMapped_R11
{
    u8* m_pData00;
    u32 m_nRowPitch08;
    u32 m_nDepthPitch0C;
};

struct ShaderFloatPair_R11
{
    f32 a, b;
};

extern "C"
{
    __declspec(dllimport) void __stdcall Shader_EnterCritSec_R11(void* pCs);
    __declspec(dllimport) void __stdcall Shader_LeaveCritSec_R11(void* pCs);

    extern void Shader_DrawMeshCore_R11(void* a, s32 b, s32 c, s32 d, s32 e, u8 f, f32 g, f32 h, f32 i, f32 j, s32 k, s32 l, void* m, s32 n, s32 o, f32 p, s32 q);
    extern void Shader_PushState160_R11(void* pStack, ShaderRenderState160_R11* pState);
    extern ShaderLightBank_R11 g_ShaderLightBank_R11;
    extern u32 g_nShaderLightHighWater_R11;
    extern u8 g_ShaderBufCritSec_R11[40];
    extern u8 g_ShaderBufPool_R11[16];
    extern s32 Shader_AllocBufSlot_R11(void* pPool);
    extern ShaderBufPair16_R11 g_aShaderBufPairs_R11[32];
    extern IShaderDX11Device_R11* g_pShaderDX11Dev_R11;
    extern IShaderModMap_R11* g_pShaderModImmCtx_R11;
}



// ============================================================================
// Wave 4 Batch 12: Clean br=0 Rendering & MaterialSystem Routines
// ============================================================================

#include <string.h>

struct IShaderDynTexSrc_R12
{
    virtual void V00() = 0; virtual void V01() = 0;
    virtual void Init10(s32 w, s32 h, s32 d, s32 fmt, u32 flags, s32 mips, s32 extra) = 0; // +0x10
    virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0;
    virtual void V0F() = 0;
    virtual s32 GetWidth80() = 0;                             // +0x80
    virtual s32 GetHeight88() = 0;                            // +0x88
    virtual s32 GetDepth90() = 0;                             // +0x90
    virtual void V13() = 0; virtual void V14() = 0; virtual void V15() = 0;
    virtual s32 GetFormatB0() = 0;                            // +0xB0
    virtual void V17() = 0;
    virtual s32 GetFlagsC0() = 0;                             // +0xC0
    virtual s32 GetMipsC8() = 0;                              // +0xC8
};

struct IShaderRegenerator_R12
{
    virtual void V00() = 0;
    virtual void Regenerate08(void* pTex, void* pSrc, void* pUnused) = 0; // +0x08
};

struct IShaderResView_R12
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void GetDesc40(void* pDesc) = 0;                  // +0x40
};

struct IShaderResolveCtx_R12
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0;
    virtual void ResolveSubres1C8(void* pDst, u32 nDstSub, void* pSrc, u32 nSrcSub, u32 nFmt) = 0; // +0x1C8
};

struct IShaderPushRT_R12
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void EndQueryE0(void* pQuery) = 0;                // +0xE0
};

struct ShaderTexEntry58_R12
{
    u8 m_Pad00[0x10];
    void* m_pResource10;          // +0x10
    IShaderResView_R12* m_pSRV18; // +0x18
    u8 m_Pad20[0x38];
};
static_assert(sizeof(ShaderTexEntry58_R12) == 0x58, "ShaderTexEntry58_R12");

struct ShaderSlotEntry40_R12
{
    u64 m_q00;
    u8* m_pOwner08;               // +0x08
    void* m_pRes10;               // +0x10
    u64* m_pBlock18;              // +0x18
    u64 m_q20;
};
static_assert(sizeof(ShaderSlotEntry40_R12) == 0x28, "ShaderSlotEntry40_R12");

struct ShaderSlotMgr_R12
{
    u8 m_Pad00[0x30];
    ShaderSlotEntry40_R12* m_pSlots30; // +0x30
    u8* m_pInUse38;                    // +0x38
    u8 m_Pad40[0x08];
    s32 m_nActive48;                   // +0x48
};

struct ShaderConstBufEntry32_R12
{
    void* m_pBuf00;
    u8 m_Pad08[0x18];
};
static_assert(sizeof(ShaderConstBufEntry32_R12) == 0x20, "ShaderConstBufEntry32_R12");

struct ShaderRingStats_R12
{
    u32 m_anFree00[11];           // +0x00..+0x28
    u32 m_anUsed2C[23][23];       // +0x2C
};

struct ShaderRTStackBlock_R12
{
    u8 m_Pad00[0x118];
    void* m_apQueries118[128];    // +0x118
    void* m_apTargets518[128];    // +0x518
    s32 m_anCounts918[8];         // +0x918
};

struct ShaderMeshDesc24_R12
{
    u64 m_q00;
    u32 m_nStride08;
    u32 m_nPad0C;
    u32 m_nOffset10;
    u32 m_nCount14;
};

struct ShaderMapSubres_R12
{
    u8* m_pData00;
    u32 m_nRowPitch08;
    u32 m_nDepthPitch0C;
};

extern "C"
{
    extern void Shader_AllocDynTexRes_R12(u8* pTex, s32 w, s32 h, s32 d, s32 fmt, s32 zero, s32 mips, s32 flags);
    extern IShaderRegenerator_R12* g_pShaderRegen_R12;
    extern void Shader_FinalizeDynTex_R12(u8* pTex, IShaderDynTexSrc_R12* pSrc);

    extern u16 g_wTSAABaseTex_R12;
    extern u16 g_wTSAAExtraTex_R12;
    extern IShaderTexQuery158_R11* Shader_FindTexByName_R12(const char* pszName);
    extern IShaderTexQuery158_R11* Shader_FindTexByIdx_R12(s32 nIdx);

    extern IShaderModMap_R11* g_pShaderImmCtx_R12;
    extern void* g_pShaderAlignCB_R12;

    extern s16 g_wShaderTexBaseId_R12;
    extern ShaderTexEntry58_R12** g_ppShaderTexPages_R12;
    extern IShaderResolveCtx_R12* g_pShaderResolveCtx_R12;

    extern void* g_ShaderDynBufVt_R12[];

    extern f32 g_flViewBasisX0_R12;
    extern f32 g_flViewBasisX1_R12;
    extern f32 g_flViewBasisX2_R12;
    extern f32 g_flViewBasisY0_R12;
    extern f32 g_flViewBasisY1_R12;
    extern f32 g_flViewBasisY2_R12;
    extern f32 g_flViewBasisZ0_R12;
    extern f32 g_flViewBasisZ1_R12;
    extern f32 g_flViewBasisZ2_R12;
    extern f32 g_flViewBasisW0_R12;

    extern ShaderConstBufEntry32_R12 g_aShaderConstBufs_R12[2048];

    extern ShaderSlotMgr_R12* g_pShaderSlotMgr_R12;
    extern void Shader_FreeSlotRes_R12(void* pRes);

    extern void Shader_AllocQueueMem_R12(u8* pQueue, u32 nBytes);

    extern s32 g_nShaderRingFrame_R12;
    extern s32 g_nShaderRingStride_R12;
    extern s32 g_nShaderRingBucket_R12;
    extern void* g_pShaderRingBuf_R12;
    extern u32 g_nShaderRingTotal_R12;
    extern s32 g_nShaderRingLock_R12;
    extern ShaderRingStats_R12 g_ShaderRingStats_R12;

    extern IShaderPushRT_R12* g_pShaderRTImmCtx_R12;
    extern ShaderRTStackBlock_R12 g_ShaderRTStack_R12;
    extern u32 g_nShaderRTFrame_R12;
}

// @decomp va=0x1403ff2b0 symbol=Shader_UpdateAlignedConsts_R12 status=matched name=Shader_UpdateAlignedConsts_R12 subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_UpdateAlignedConsts_R12(u32 nW, u32 nH, f32 flA, f32 flB)
{
    {
        ShaderMapSubres_R12 mapped;
        g_pShaderImmCtx_R12->Map70(g_pShaderAlignCB_R12, 0, 4, 0, &mapped);
        u8* pDst = mapped.m_pData00;
        *(u32*)(pDst + 0x00) = (nW + 1u) & 0xFFFFFFFEu;
        *(f32*)(pDst + 0x08) = flA;
        *(u32*)(pDst + 0x04) = (nH + 1u) & 0xFFFFFFFEu;
        *(f32*)(pDst + 0x0C) = flB;
    }
    g_pShaderImmCtx_R12->Unmap78(g_pShaderAlignCB_R12, 0);
}

// @decomp va=0x1403f3790 symbol=Shader_ReleaseRenderSlot_R12 status=matched name=Shader_ReleaseRenderSlot_R12 subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_ReleaseRenderSlot_R12(u16 wSlot)
{
    ShaderSlotMgr_R12* pMgr = g_pShaderSlotMgr_R12;
    u64 nIdx = (u64)wSlot;
    ShaderSlotEntry40_R12* pSlot = &pMgr->m_pSlots30[nIdx];
    --*(s32*)(pSlot->m_pOwner08 + 0x208);
    Shader_FreeSlotRes_R12(pSlot->m_pRes10);
    u64* pBlk = pSlot->m_pBlock18;
    pBlk[0] = 0;
    pBlk[1] = 0;
    pBlk[2] = 0;
    pBlk[3] = 0;
    memset(pSlot, 0, 8);
    memset((u8*)pSlot + 8, 0, 8);
    memset((u8*)pSlot + 16, 0, 8);
    memset((u8*)pSlot + 24, 0, 8);
    memset((u8*)pSlot + 32, 0, 8);
    --pMgr->m_nActive48;
    g_pShaderSlotMgr_R12->m_pInUse38[nIdx] = 0;
}



// ============================================================================
// Wave 4 Batch 13: Clean Rendering, Matrix Stack & Shader Utility Routines
// ============================================================================

struct ShaderMatStackBank_R13
{
    u8 m_Pad00[0x578];
    s32 m_anTop578[6];            // +0x578
    __m128 m_aMats590[6][16][4];  // +0x590 (each matrix = 0x40, 16 per mode = 0x400)
};

struct ShaderTexEntryFull58_R13
{
    u8 m_Pad00[0x10];
    void* m_pResource10;          // +0x10
    u8 m_Pad18[0x20];
    void* m_pRTV38;               // +0x38
    u8 m_Pad40[0x18];
};
static_assert(sizeof(ShaderTexEntryFull58_R13) == 0x58, "ShaderTexEntryFull58_R13");

struct IShaderDevOps_R13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0;
    virtual s32 Map70(void* pRes, u32 nSub, u32 nType, u32 nFlags, void* pMapped) = 0; // +0x70
    virtual void Unmap78(void* pRes, u32 nSub) = 0;                                    // +0x78
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0;
    virtual void CopyResource178(void* pDst, void* pSrc) = 0;                          // +0x178
    virtual void UpdateSubres180(void* pRes, u32 nSub, void* pBox, const void* pData, u32 nRowPitch, u32 nDepthPitch) = 0; // +0x180
    virtual void V31() = 0;
    virtual void ClearRTV190(void* pRTV, const f32* pColor) = 0;                       // +0x190
};

struct IShaderCOMRelease_R13
{
    virtual void V00() = 0; virtual void V01() = 0;
    virtual u32 Release10() = 0; // +0x10
};

struct IShaderTexQueryDim_R13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0;
    virtual s32 GetHeight28() = 0; // +0x28
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual s32 GetTotalSize90() = 0; // +0x90
};

struct ShaderFacetInit_R13
{
    const char* m_pszName00;
    u8 m_bFlag08;
};

struct ShaderLightSlot128_R13
{
    u32 m_nVal00;
    u8 m_Pad04[0x7C];
};
static_assert(sizeof(ShaderLightSlot128_R13) == 0x80, "ShaderLightSlot128_R13");

extern "C"
{
    extern IShaderDevOps_R13* g_pShaderDevOps_R13;
    extern s16 g_wShaderTexBase_R13;
    extern ShaderTexEntryFull58_R13** g_ppShaderTexFull_R13;

    extern __m128 g_vMatIdentRow0_R13;
    extern __m128 g_vMatIdentRow1_R13;
    extern __m128 g_vMatIdentRow2_R13;
    extern __m128 g_vMatIdentRow3_R13;
    extern u32 g_nMatDirtyFlags_R13;
    extern ShaderMatStackBank_R13 g_MatStackBank_R13;
    extern s32 g_nMatStack3Top_R13;
    extern void Shader_MatMul4x4_R13(__m128* pOut, const __m128* pIn, const __m128* pPrev);

    extern s32 g_nShaderPoolRefCount_R13;
    extern u8 g_ShaderPoolA_R13[64];
    extern u8 g_ShaderPoolB_R13[64];
    extern u32 g_nShaderPoolCurA_R13;
    extern u32 g_nShaderPoolCurB_R13;
    extern void Shader_InitMemPool_R13(void* pPool, const char* pszName, u32 nSize, u32 nAlign, u64 nFlags);

    extern IShaderCOMRelease_R13* Shader_CreateStagingTex_R13(void* a1, void* a2, s32 a3, s32 a4, u8 b5);
    extern void Shader_ConvertTexRows_R13(void* pDst, u32 nFmt, void* pSrc, s32 nSrcPitch, s32 w, s32 h, u32 nDstPitch, s32 nExtra);

    extern s32 Shader_CalcTexMem_R13(s32 w, s32 h, s32 d, s32 nMip, s32 nFmt, u64 nZero);
    extern void* g_pShaderDrawCtx_R13;
    extern void* g_pShaderDrawState_R13;
    extern void Shader_DrawIndexedPrim_R13(void* pCtx, void* pVB, u32 nStride, void* pUnused, u32 nStart, u32 nArg5, u32 nArg6, void* pState, u32 nFirst, u32 nCount, void* pIB, void* a11, u32 a12);

    extern u32 g_nViewBasisDirty_R13;
    extern Vector g_vecViewBasisX_R13;
    extern Vector g_vecViewBasisY_R13;
    extern Vector g_vecViewBasisZ_R13;
    extern f32 g_flViewBasisW_R13;

    extern __m128 g_vShaderClearColor_R13;
    extern void Shader_CopyTexByHandle_R13(u16 wDst, u16 wSrc);

    extern void* g_ShaderFacetBaseVt_R13[];
    extern void* g_ShaderFacetA_Vt_R13[];
    extern void* g_ShaderFacetB_Vt_R13[];
    extern void* g_ShaderFacetC_Vt_R13[];
    extern void Shader_CvtFacetInit_R13(const void* pSrc, void* pDst);

    extern u32 g_nShaderLightMax_R13;
    extern ShaderLightSlot128_R13 g_aShaderLightSlots_R13[256];
    extern u32 g_nShaderLightTick_R13;
    extern u32 g_nShaderLightActive_R13;

    extern IShaderTexQueryDim_R13* Shader_FindTexDimByIdx_R13(s32 nIdx);
    extern void Shader_LoadTexParam_R13(void* pParams, s32 nParam, u32 nFlags, u8 bDefault);

    extern void Shader_ResetPassA_R13(s32 nZero);
    extern void Shader_ResetPassB_R13();
    extern void Shader_ResetPassC_R13();
    extern u8* g_pShaderResetPtrA_R13;
    extern u8* g_pShaderResetPtrB_R13;

    extern void Shader_InitSysTmp_R13(void* pBuf, void* pArg, u32 nSize, u8 bFlag);
    extern void Shader_FreeSysTmp_R13(void* pBuf);
    extern s32 Shader_AllocCB_R13(u32 a1, u32 a2, void* a3, u32 a4, u16 wFlags);
}

