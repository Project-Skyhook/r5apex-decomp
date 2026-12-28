// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// Direct3D 11 shader pipeline, buffer binding, matrix & math utilities
// ============================================================================

struct D3D11MappedSubresource
{
    void* m_pData;
    u32 m_nRowPitch;
    u32 m_nDepthPitch;
};

struct ID3D11ContextShader
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
    virtual void VSSetConstantBuffers(u32 nStartSlot, u32 nNumBuffers, void* const* ppBuffers) = 0; // +0x38 (slot 7)
    virtual void PSSetShaderResources(u32 nStartSlot, u32 nNumViews, void* const* ppSRVs) = 0; // +0x40 (slot 8)
    virtual void PSSetShader(void* pPS, void* const* ppCI, u32 nNumCI) = 0;                    // +0x48 (slot 9)
    virtual void PSSetSamplers(u32 nStartSlot, u32 nNumSamplers, void* const* ppSamplers) = 0; // +0x50 (slot 10)
    virtual void VSSetShader(void* pVS, void* const* ppCI, u32 nNumCI) = 0;                    // +0x58 (slot 11)
    virtual void S0C() = 0; virtual void S0D() = 0;
    virtual void Map(void* pResource, u32 nSubresource, u32 nMapType, u32 nMapFlags, D3D11MappedSubresource* pMapped) = 0; // +0x70 (slot 14)
    virtual void Unmap(void* pResource, u32 nSubresource) = 0;                                  // +0x78 (slot 15)
    virtual void PSSetConstantBuffers(u32 nStartSlot, u32 nNumBuffers, void* const* ppBuffers) = 0; // +0x80 (slot 16)
    virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
    virtual void S15() = 0; virtual void S16() = 0;
    virtual void GSSetShader(void* pGS, void* const* ppCI, u32 nNumCI) = 0;                    // +0xB8 (slot 23)
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void EndQuery(void* pQuery) = 0;                                                    // +0xE0 (slot 28)
    virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void S30() = 0; virtual void S31() = 0;
    virtual void ClearRenderTargetView(void* pRTV, const f32* pColor) = 0;                      // +0x190 (slot 50)
    virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0;
    virtual void S37() = 0; virtual void S38() = 0; virtual void S39() = 0; virtual void S3A() = 0;
    virtual void S3B() = 0; virtual void S3C() = 0; virtual void S3D() = 0; virtual void S3E() = 0;
    virtual void S3F() = 0; virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0;
    virtual void S43() = 0;
    virtual void OMSetRenderTargets(u32 nNumViews, void* const* ppRTVs, void* pDSV) = 0;        // +0x220 (slot 68)
    virtual void CSSetShader(void* pCS, void* const* ppCI, u32 nNumCI) = 0;                     // +0x228 (slot 69)
    virtual void S46() = 0;
    virtual void CSSetConstantBuffers(u32 nStartSlot, u32 nNumBuffers, void* const* ppBuffers) = 0; // +0x238 (slot 71)
};

struct IShaderObjVTable
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
    virtual void InitShaderInstance(void* pState, void* pArg2) = 0;  // +0x38 (slot 7)
};

struct IShaderTextureVTable
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0;
    virtual const f32* FindMetaData(u32 nKey, u32 nZero) = 0;        // +0x50 (slot 10)
    virtual void S0B() = 0; virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0;
    virtual void S0F() = 0; virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
    virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0;
    virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0;
    virtual void S1B() = 0; virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0;
    virtual void S1F() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
    virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
    virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0;
    virtual void S2B() = 0; virtual void S2C() = 0;
    virtual void ReleaseFlagged(s32 nFlag) = 0;                      // +0x168 (slot 45)
};

struct IShaderMaterialObj
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0;
    virtual void* GetShader() = 0;                                   // +0x58 (slot 11)
};

struct IShaderRenderCtxObj
{
    void** m_pVTable;                // +0x00
    u8 m_Pad08[0x10];
    void* m_pBoundMaterial;          // +0x18
    u8 m_Pad20[0x100];
    void* m_pCurMaterial;            // +0x120
    u16 m_nCurMatMode;               // +0x128
    u8 m_Pad12A[0x06];
    void* m_pSavedMaterial;          // +0x130
    u16 m_nSavedMatMode;             // +0x138
};

struct IShaderHwConfig
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0;
    virtual bool SupportsFeature128() = 0;                           // +0x128 (slot 37)
    virtual void S26() = 0; virtual void S27() = 0;
    virtual s32 GetMonitorIndex(u32 nId) = 0;                        // +0x140 (slot 40)
    virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0; virtual void S2C() = 0;
    virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual struct ShaderAdapterInfo* GetAdapterInfo() = 0;          // +0x180 (slot 48)
};

struct ShaderHwConfigStub
{
    void** m_pVTable;
};
struct ShaderAdapterInfo
{
    u8 m_Pad0[0x20];
    u32 m_nMonitorId20;              // +0x20
    u8 m_Pad24[0x08];
    u8 m_bFeatureFlag2C;             // +0x2C
};

struct ShaderInitDesc
{
    u8 m_Pad0[0x38];
    u64 m_nVertexFormat;             // +0x38
    const char* m_pPixelShader;      // +0x40
    const char* m_pVertexShader;     // +0x48
    u8 m_Pad50[0x18];
    const char* m_pComputeShader;    // +0x68
    u32 m_nMode70;                   // +0x70
    u32 m_nFlags74;                  // +0x74
    u8 m_Pad78[0x0C];
    u32 m_nComputeMode;              // +0x84
};

struct ShaderInitState
{
    u32 m_nField00;                  // +0x00
    u32 m_nField04;                  // +0x04
    u64 m_nStateFlags;               // +0x08
    void* m_pConstBuf10;             // +0x10
};

struct ShaderMaterialFlagsBlock
{
    u32 m_nFlags00;                  // +0x00
    u8 m_Pad04[0x4C];
    union
    {
        u32 m_nComputeParam;         // +0x50
        void* m_pExtra50;            // +0x50
    };
};

struct ShaderMaterialInfo
{
    ShaderMaterialFlagsBlock* m_pFlags; // +0x00
    ShaderMaterialFlagsBlock* m_pBlock8; // +0x08
    u8 m_nVertexFormatIdx;           // +0x0C -> note: overlaps m_pBlock8 if same struct; see BlackShaderMat
};

struct BlackShaderMat
{
    u8 m_Pad0[0x0C];
    u8 m_nFormatIdx;                 // +0x0C
};

struct ShaderInitStackCtx
{
    void* m_pArg0;
    void* m_pArg1;
    u32 m_nArg2;
    u32 m_nArg3;
};

struct ShaderMeshVBDesc
{
    void* m_pVB;                     // +0x00
    u32 m_nStride;                   // +0x08
    u32 m_nPad0C;
    u32 m_nOffset;                   // +0x10
};

struct ShaderMeshIBDesc
{
    u32 m_nFirstIndex;               // +0x00
    u32 m_nIndexCount;               // +0x04
    u16 m_nPrimitiveType;            // +0x08
};

struct ShaderMeshIBFull
{
    u64 m_nPad0;                     // +0x00
    void* m_pIB;                     // +0x08
    u16 m_nPrimitiveType;            // +0x10
};

struct ShaderMeshVBFull
{
    void* m_pVB;                     // +0x00
    u32 m_nPad08;
    u16 m_nStride;                   // +0x0C
    u16 m_nPad0E;
    u32 m_nBaseVertex;               // +0x10
    u32 m_nPad14;
    void* m_pStream;                 // +0x18
    u8 m_bFlag20;                    // +0x20
};

struct ShaderQueryRing
{
    void* m_pQueries[4];             // +0x00
    u32 m_nPad20;
    u32 m_nLastFrame;                // +0x24
    s32 m_nRingIndex;                // +0x28
    u8 m_bIssued[4];                 // +0x2C
    void* m_pPrev;                   // +0x30
    void* m_pNext;                   // +0x38
};

struct ShaderComputeObj
{
    u8 m_Pad0[0x10];
    void** m_ppShader;               // +0x10
};

struct ShaderComputeState
{
    u8 m_Pad0[0x28];
    void* m_pBoundCS;                // +0x28
};

struct ShaderComputeCBEntry
{
    u32 m_nSlot;                     // +0x00
    u32 m_nPad04;
    void* m_pBuffer;                 // +0x08
};

struct ShaderCTextureObj
{
    u8 m_Pad0[0x14];
    u32 m_nFlags;                    // +0x14
    u8 m_Pad18[0x0C];
    u32 m_nFormat;                   // +0x24
    u16 m_nWidth;                    // +0x28
    u16 m_nHeight;                   // +0x2A
    u8 m_Pad2C[0x04];
    u16 m_nMappingW;                 // +0x30
    u16 m_nMappingH;                 // +0x32
    u16 m_nMappingD;                 // +0x34
    u16 m_nPad36;
    u16 m_nDepth;                    // +0x38
};

struct ShaderPakAssetDesc
{
    u8 m_Pad0[0x20];
    void (*m_pfnCustomLoad)(void* pDst, void* pSrc, u64 nArg, void* pExtra); // +0x20
    u8 m_Pad28[0x0C];
    u32 m_nDefaultSize;              // +0x34
};

struct ShaderPakCallbackNode
{
    void* m_pUserData;               // +0x00
    void (*m_pfnCallback)(void* pDst, void* pSrc, u64 nArg, void* pUserData); // +0x08
    ShaderPakCallbackNode* m_pNext;  // +0x10
};

struct ShaderPakEntry
{
    u8 m_Pad0[0x10];
    void* m_pTargetMem;              // +0x10
    ShaderPakCallbackNode* m_pCallbacks; // +0x18
};

struct ShaderStreamTransferCtx
{
    u8 m_Pad0[0x2A0];
    u64 m_nBytesTransferred;         // +0x2A0
    u64 m_nPad2A8;
    u8* m_pSrcPtr;                   // +0x2B0
    u8 m_Pad2B8[0x298];
    u64 m_nSrcAvail;                 // +0x550
    u8* m_pDstPtr;                   // +0x558
    u64 m_nDstAvail;                 // +0x560
};

struct ShaderQueuedIBCtx
{
    u8 m_Pad0[0x178];
    u8* m_pRingBase;                 // +0x178
    u32 m_nRingSize;                 // +0x180
    u32 m_nPad184;
    u32 m_nRingHead;                 // +0x188
    u8 m_Pad18C[0x38];
    u32 m_nLastFirst;                // +0x1C4
    u32 m_nLastCount;                // +0x1C8
    u32 m_nCommittedFirst;           // +0x1CC
};

struct ShaderQueuedIBReq
{
    u32 m_nFirst;                    // +0x00
    u32 m_nCount;                    // +0x04
};

struct ShaderTexPageEntry88
{
    u8 m_Pad0[0x38];
    void* m_pRTV;                    // +0x38
    u8 m_Pad40[0x08];
    u8 m_nFlag48;                    // +0x48
    u8 m_Pad49[0x05];
    u16 m_nFilterMode4E;             // +0x4E
    u8 m_Pad50[0x08];
}; // 0x58

struct ShaderTexPageBlock
{
    ShaderTexPageEntry88 m_Entries[128];
};

struct ShaderMatSystemObj
{
    u8 m_Pad0[0x9F5];
    u8 m_bFlag9F5;                   // +0x9F5
};

struct ShaderSlotItem
{
    u8 m_Pad0[0x38];
    u16 m_nTag38;                    // +0x38
    u8 m_Pad3A[0x0A];
    s32 m_nVal44;                    // +0x44
};

struct ShaderSlotList
{
    u8 m_Pad0[0x58];
    ShaderSlotItem** m_ppItems;      // +0x58
    u16 m_nCount;                    // +0x60
};

struct ShaderRsonToken
{
    u32 m_nOffset;                   // +0x00
    u8 m_Pad04[0x0A];
    u16 m_nKind;                     // +0x0E
};

struct ShaderRsonParser
{
    ShaderRsonToken* m_pToken;       // +0x00
    const char* m_pFileName;         // +0x08
    const char* m_pBuffer;           // +0x10
    u64 m_nPad18;                    // +0x18
    s32 m_nErrorCount;               // +0x20
};

struct ShaderFrameTimer
{
    f64 m_dWindow;                   // +0x00
    f64 m_dStartTime;                // +0x08
    f64 m_dMinSample;                // +0x10
    u8 m_bHasResult;                 // +0x18
    u8 m_Pad19[7];
    f64 m_dLastMin;                  // +0x20
};

struct ShaderConVarInt
{
    u8 m_Pad0[0x6C];
    s32 m_nIntVal;                   // +0x6C
};

struct ShaderBlackFmtEntry
{
    u32 m_nMask;                     // +0x00
    u32 m_nPad04;
};

struct ShaderMatrix4x4Align
{
    __m128 m_Rows[4];
};

struct ShaderMatrix3x4Unaligned
{
    f32 m[3][4];
};

struct ShaderMatrixGlobalBlock
{
    u8 m_Pad0[0x578];
    s32 m_Depths[6];                 // +0x578
    ShaderMatrix4x4Align m_Stacks[6][16]; // +0x590
};

static_assert(offsetof(ShaderMatrixGlobalBlock, m_Depths) == 0x578, "off");
static_assert(offsetof(ShaderMatrixGlobalBlock, m_Stacks) == 0x590, "off");

extern "C"
{
    extern ID3D11ContextShader* g_pShaderD3D11Ctx;
    extern void* g_pShaderGlobalVB;
    extern void* g_pShaderGlobalIB;
    extern u32 g_nShaderFrameCounter;
    extern u16 g_nShaderDefaultTex6[6];
    extern u32 g_nShaderTexReleaseCounter;
    extern ShaderComputeState* g_pShaderComputeState;

    extern u8 g_nShaderBoundFlag8A;
    extern void* g_pShaderBoundVS;
    extern void* g_pShaderBoundPS;
    extern void* g_pShaderBoundGS;
    extern void* g_pShaderBoundCS2;
    extern u64 g_nShaderBoundState78;

    extern u32 g_nShaderDirtySRVCount;
    extern u32 g_nShaderPrevSRVCount;
    extern void* g_pShaderSRVSlots[16];
    extern void* g_pShaderSamplerSlots[16];

    extern s16 g_nShaderTexBaseHandle;
    extern ShaderTexPageBlock** g_ppShaderTexPages;
    extern void* g_pShaderErrorMaterial;
    extern u8 g_bShaderMatLoaded;
    extern u32 g_nShaderMatDirtyMask;
    extern s32 g_nShaderMatStackDepth[6];
    extern ShaderMatrix4x4Align g_ShaderMatStacks[6][16];
    extern ShaderMatrixGlobalBlock g_ShaderMatGlobal;
    extern s32 g_nShaderQueueMode;
    extern s32 g_nShaderFlushFlag;
    extern u32 g_nShaderDeviceFlags;
    extern IShaderHwConfig* g_pShaderDeviceInfo;
    extern ShaderHwConfigStub g_ShaderHwConfig;
    extern s32 g_nShaderActiveMonitor;
    extern u32 g_nShaderFogDirtyFlags;
    extern Vector g_vecShaderFogA;
    extern Vector g_vecShaderFogB;
    extern Vector g_vecShaderFogC;
    extern f32 g_flShaderFogExtra;
    extern u32 g_nShaderBoundRTCount;
    extern ShaderBlackFmtEntry g_ShaderBlackFmtTable[64];
    extern u8 g_ShaderPakCallbackCS[64];
    extern f32 g_flShaderClearColor[4];
    extern void* g_pShaderLightCBObj;
    extern void* g_pShaderLightCB;
    extern u8 g_bShaderRsonPrintWarnings;
    extern s32 g_nShaderFrameIdx;
    extern void* g_pShaderFrameSRVsA[32][2];
    extern void* g_pShaderFrameSRVsB[32][3];
    extern ShaderConVarInt* g_pShaderSkyCvar;
    extern IShaderMaterialObj* g_pShaderCurrentMat;
    extern s32 g_nShaderPendingTexCount;
    extern IShaderTextureVTable* g_pShaderPendingTexs[256];
    extern u32 g_nShaderLightMaskCache;

    extern void (*g_pfnShaderEnterCS)(void* pCS);
    extern void (*g_pfnShaderLeaveCS)(void* pCS);
    extern void (*g_pfnShaderQPC)(s64* pOut);
    extern void (*g_pfnShaderQPF)(s64* pOut);

    extern void Shader_DispatchDraw(void* a, void* b, u32 c, u32 d, u32 e, u32 f, u8 g, void* h, u32 i, u32 j, u32 k, void* l, u32 m, u64 n);
    extern void Shader_ReleaseTexHandle(u32 nHandle, bool bImmediate);
    extern void Shader_CreateTexBatch(u16* pOut, u32 nCount, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, void* a10, u32 a11, void* a12, u32 a13);
    extern void* Shader_MemCpy(void* pDst, const void* pSrc, u64 nSize);
    extern void* Shader_MemSet(void* pDst, s32 nVal, u64 nSize);
    extern void Shader_GetDesiredRTSize(ShaderCTextureObj* pTex, s32* pW, s32* pH);
    extern void Shader_FreeTextureResources(ShaderCTextureObj* pTex);
    extern void Shader_AllocTextureResources(ShaderCTextureObj* pTex, s32 w, s32 h, s32 nOne, u32 nZero, u32 nFmt, u32 nFlags, u32 nDepth);
    extern void* Shader_LockDynIB(u32 nCount);
    extern void Shader_UnlockDynIB(u32 nCount);
    extern void Shader_CopyRingBytes(void* pDst, const void* pSrc, u32 nBytes);
    extern void* Shader_FindTexByName(const char* pName);
    extern void* Shader_LoadTexByName(const char* pName, void* pUnused1, void* pUnused2, u32 nFlags, u64 nZero);
    extern void Shader_NotifyMatBound(void* pMat, u16 nMode);
    extern void Shader_FlushQueuedCommands();
    extern void Shader_InvalidateTextures();
    extern void Shader_ResetMaterials(bool bFlag, void* pArg);
    extern ShaderPakEntry* Shader_FindPakEntry(u64 nGuid);
    extern void Shader_UpdateLightCB(void* pObj, void* pUnused, const void* pData);
    extern void Shader_BindLightTex(u16 nTexHandle);
    extern const char* Shader_FormatErrorLoc(const char* pFmt, const char* pFile, u32 nLine, u32 nCol);
    extern const char* Shader_RsonReportLoc(const char* pFile, const char* pBuf, u32 nOff);
    extern const char* Shader_FormatTempStr(const char* pFmt, const char* pLoc);
    extern void Shader_Warning(s32 nChannel, const char* pFmt, const char* pMsg);
    extern f64 Shader_PlatFloatTime();
    extern s32 Shader_CalcTexMemSize(s32 w, s32 h, s32 d, s32 nMips, s32 nFmt, u64 nZero);
    extern void Shader_SetParamDefaultSimple(void* pMat, s32 nParam);
    extern f32 Shader_FModF(f32 x, f32 y);
}

// ============================================================================
// Confirmed exact D3D11 shader & pipeline implementations
// ============================================================================

// @decomp va=0x14041e540 symbol=DoFBlurFilterCompute_vfunc_10 status=cleaned name=DoFBlurFilterCompute::CShader::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE s32 DoFBlurFilterCompute_vfunc_10(void* /*pThis*/, ShaderMaterialInfo* pMat, ShaderInitState* pState, ShaderInitDesc* pDesc)
{
    pDesc->m_nVertexFormat = 0ull;
    pState->m_nStateFlags = 0ull;
    u32 nMode = pMat->m_pFlags->m_nComputeParam;
    pDesc->m_pComputeShader = "dof_blurfilter_cs50";
    pDesc->m_nComputeMode = nMode;
    return 1;
}

// @decomp va=0x1403dfbf0 symbol=CShaderSystem_vfunc_8 status=cleaned name=CShaderSystem::vfunc_8 subsys=rendering
extern "C" DECOMP_NOINLINE void CShaderSystem_vfunc_8(void* /*pThis*/, IShaderObjVTable* pShader, void* pArg0, void* pArg1, u32 nArg2, void* pArg3, u32 /*nUnused*/, u32 nArg4)
{
    ShaderInitStackCtx ctx;
    ctx.m_pArg0 = pArg0;
    ctx.m_pArg1 = pArg1;
    ctx.m_nArg2 = nArg2;
    ctx.m_nArg3 = nArg4;
    pShader->InitShaderInstance(&ctx, pArg3);
}

// @decomp va=0x14040fea0 symbol=ShaderAPI_DrawMeshIndexed status=cleaned name=sub_14040fea0 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_DrawMeshIndexed(const ShaderMeshVBDesc* pVB, const ShaderMeshIBDesc* pIB, void* pExtra, s32 nInstParam)
{
    u32 nCount = static_cast<u32>(nInstParam + 1 + (nInstParam >> 1));
    Shader_DispatchDraw(
        g_pShaderGlobalVB,
        pVB->m_pVB,
        pVB->m_nStride,
        nCount,
        pVB->m_nOffset,
        0xFFFFFFFFu,
        0u,
        g_pShaderGlobalIB,
        pIB->m_nFirstIndex,
        pIB->m_nIndexCount,
        pIB->m_nPrimitiveType,
        pExtra,
        nCount,
        0ull);
}

// @decomp va=0x1403d0880 symbol=CMatRenderContext_vfunc_91 status=cleaned name=CMatRenderContext::vfunc_91 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_91(void* /*pThis*/, const ShaderMeshVBDesc* pVB, const ShaderMeshIBFull* pIB, u32 nFirstIdx, u32 nIdxCount, void* pExtra)
{
    Shader_DispatchDraw(
        g_pShaderGlobalVB,
        pVB->m_pVB,
        pVB->m_nStride,
        nFirstIdx,
        pVB->m_nOffset,
        0xFFFFFFFFu,
        0u,
        pIB->m_pIB,
        nFirstIdx,
        nIdxCount,
        pIB->m_nPrimitiveType,
        pExtra,
        4u,
        0ull);
}

// @decomp va=0x14040ff90 symbol=ShaderAPI_DrawMeshIndexedEx status=cleaned name=sub_14040ff90 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_DrawMeshIndexedEx(const ShaderMeshVBFull* pVB, u32 nVtxOffset, const ShaderMeshIBFull* pIB, u32 nFirstIdx, u32 nIdxCount, void* pExtra)
{
    Shader_DispatchDraw(
        pVB->m_pStream,
        pVB->m_pVB,
        pVB->m_nStride,
        nFirstIdx,
        nVtxOffset,
        pVB->m_nBaseVertex,
        pVB->m_bFlag20,
        pIB->m_pIB,
        nFirstIdx,
        nIdxCount,
        pIB->m_nPrimitiveType,
        pExtra,
        4u,
        0ull);
}

// @decomp va=0x1403d1c70 symbol=CMatRenderContext_vfunc_117 status=cleaned name=CMatRenderContext::vfunc_117 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_117(void* /*pThis*/, ShaderQueryRing* pRing)
{
    if (!pRing)
        return;
    if (pRing->m_pPrev == pRing && pRing->m_pNext != pRing)
        return;
    s32 nIdx = pRing->m_nRingIndex;
    void* pQuery = pRing->m_pQueries[nIdx];
    if (pQuery)
    {
        g_pShaderD3D11Ctx->EndQuery(pQuery);
        pRing->m_bIssued[nIdx] = 1;
        pRing->m_nLastFrame = g_nShaderFrameCounter;
        pRing->m_nRingIndex = (nIdx + 1) % 4;
    }
}

// @decomp va=0x1403fbb20 symbol=ShaderAPI_Release6DefaultTextures status=cleaned name=sub_1403fbb20 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_Release6DefaultTextures()
{
    ++g_nShaderTexReleaseCounter;
    Shader_ReleaseTexHandle(g_nShaderDefaultTex6[0], true);
    ++g_nShaderTexReleaseCounter;
    Shader_ReleaseTexHandle(g_nShaderDefaultTex6[1], true);
    ++g_nShaderTexReleaseCounter;
    Shader_ReleaseTexHandle(g_nShaderDefaultTex6[2], true);
    ++g_nShaderTexReleaseCounter;
    Shader_ReleaseTexHandle(g_nShaderDefaultTex6[3], true);
    ++g_nShaderTexReleaseCounter;
    Shader_ReleaseTexHandle(g_nShaderDefaultTex6[4], true);
    ++g_nShaderTexReleaseCounter;
    Shader_ReleaseTexHandle(g_nShaderDefaultTex6[5], true);
}

// @decomp va=0x140411730 symbol=ShaderAPI_CreateSingleTexture status=cleaned name=sub_140411730 subsys=rendering
extern "C" DECOMP_NOINLINE u16 ShaderAPI_CreateSingleTexture(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, void* a8, u32 a9, void* a10, u32 a11)
{
    u16 nHandle;
    Shader_CreateTexBatch(&nHandle, 1u, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
    return nHandle;
}

// @decomp va=0x1403ec130 symbol=ShaderAPI_BindComputeShaderAndCBs status=cleaned name=sub_1403ec130 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_BindComputeShaderAndCBs(const ShaderComputeObj* pCS, u32 /*nUnused*/, const ShaderComputeCBEntry* pCBs, s32 nNumCBs)
{
    void* pD3DCS = *pCS->m_ppShader;
    g_pShaderD3D11Ctx->CSSetShader(pD3DCS, nullptr, 0u);
    g_pShaderComputeState->m_pBoundCS = pD3DCS;
    for (s32 i = 0; i < nNumCBs; ++i)
    {
        g_pShaderD3D11Ctx->CSSetConstantBuffers(pCBs[i].m_nSlot, 1u, &pCBs[i].m_pBuffer);
    }
}

// @decomp va=0x1404219d0 symbol=Shader_GetTexColorModParams status=cleaned name=sub_1404219d0 subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_GetTexColorModParams(IShaderTextureVTable* pTex, f32* pScale, f32* pBias)
{
    if (pTex)
    {
        const f32* pMeta = pTex->FindMetaData(0x434D4Eu, 0u);
        if (pMeta)
        {
            pScale[0] = pMeta[0];
            pScale[1] = pMeta[1];
            pScale[2] = pMeta[2];
            pBias[0] = pMeta[3];
            pBias[1] = pMeta[4];
            pBias[2] = pMeta[5];
            return;
        }
    }
    pScale[0] = 2.0f;
    pScale[1] = 2.0f;
    pScale[2] = 2.0f;
    pBias[0] = -1.0f;
    pBias[1] = -1.0f;
    pBias[2] = -1.0f;
}

// @decomp va=0x140418be0 symbol=ShaderAPI_UnbindAllShaders status=cleaned name=sub_140418be0 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_UnbindAllShaders()
{
    g_pShaderD3D11Ctx->VSSetShader(nullptr, nullptr, 0u);
    g_pShaderD3D11Ctx->PSSetShader(nullptr, nullptr, 0u);
    g_pShaderD3D11Ctx->CSSetShader(nullptr, nullptr, 0u);
    g_pShaderD3D11Ctx->GSSetShader(nullptr, nullptr, 0u);
    g_nShaderBoundFlag8A = 0xFFu;
    g_pShaderBoundVS = nullptr;
    g_pShaderBoundPS = nullptr;
    g_pShaderBoundGS = nullptr;
    g_pShaderBoundCS2 = nullptr;
    g_nShaderBoundState78 = ~0ull;
}

// @decomp va=0x1403d67a0 symbol=CTexture_vfunc_38 status=cleaned name=CTexture::vfunc_38 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_38(ShaderCTextureObj* pThis)
{
    if ((pThis->m_nFlags & 0x8000u) == 0)
        return;
    s32 nW, nH;
    Shader_GetDesiredRTSize(pThis, &nW, &nH);
    if (nW == pThis->m_nWidth && nH == pThis->m_nHeight)
        return;
    u32 nFlags = pThis->m_nFlags;
    u32 nFmt = pThis->m_nFormat;
    u32 nDepth = pThis->m_nDepth;
    Shader_FreeTextureResources(pThis);
    Shader_AllocTextureResources(pThis, nW, nH, 1, 0u, nFmt, nFlags, nDepth);
}

// @decomp va=0x14043d0b0 symbol=Pak_LoadAssetAndRunCallbacks status=cleaned name=sub_14043d0b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Pak_LoadAssetAndRunCallbacks(ShaderPakAssetDesc* pDesc, void* pExtra, ShaderPakEntry* pEntry, void* pSrc, u64 nArg)
{
    void* pDst = pEntry->m_pTargetMem;
    if (pDesc->m_pfnCustomLoad)
    {
        pDesc->m_pfnCustomLoad(pDst, pSrc, nArg, pExtra);
    }
    else
    {
        u32 nSize = pDesc->m_nDefaultSize;
        if (pSrc)
            Shader_MemCpy(pDst, pSrc, nSize);
        else
            Shader_MemSet(pDst, 0, nSize);
    }
    ShaderPakCallbackNode* pNode = pEntry->m_pCallbacks;
    while (pNode)
    {
        ShaderPakCallbackNode* pNext = pNode->m_pNext;
        if (pNode->m_pfnCallback)
        {
            pNode->m_pfnCallback(pDst, pSrc, nArg, pNode->m_pUserData);
        }
        pNode = pNext;
    }
}

// @decomp va=0x14043e4c0 symbol=StreamTransfer_CopyChunk status=cleaned name=sub_14043e4c0 subsys=rendering
extern "C" DECOMP_NOINLINE bool StreamTransfer_CopyChunk(ShaderStreamTransferCtx* pThis, u64* pReqBytes)
{
    u64 nReq = *pReqBytes;
    u64 nDstAvail = pThis->m_nDstAvail;
    u64 nSrcAvail = pThis->m_nSrcAvail;
    u64 nMin = (nDstAvail < nReq) ? nDstAvail : nReq;
    nSrcAvail = nMin < nSrcAvail ? nMin : nSrcAvail;
    Shader_MemCpy(pThis->m_pDstPtr, pThis->m_pSrcPtr, nSrcAvail);
    pThis->m_pSrcPtr += nSrcAvail;
    nReq -= nSrcAvail;
    pThis->m_nBytesTransferred += nSrcAvail;
    pThis->m_nSrcAvail -= nSrcAvail;
    pThis->m_pDstPtr += nSrcAvail;
    pThis->m_nDstAvail -= nSrcAvail;
    *pReqBytes = nReq;
    return pThis->m_nDstAvail == 0;
}

// @decomp va=0x1403f5aa0 symbol=ShaderAPI_FlushPSResources status=cleaned name=sub_1403f5aa0 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_FlushPSResources()
{
    u32 nCount = g_nShaderDirtySRVCount;
    if (g_nShaderPrevSRVCount > nCount)
        nCount = g_nShaderPrevSRVCount;
    if (nCount == 0)
        return;
    g_pShaderD3D11Ctx->PSSetShaderResources(0u, nCount, g_pShaderSRVSlots);
    g_pShaderD3D11Ctx->PSSetSamplers(0u, nCount, g_pShaderSamplerSlots);
    Shader_MemSet(g_pShaderSRVSlots, 0, static_cast<u64>(g_nShaderDirtySRVCount) * 8ull);
    Shader_MemSet(g_pShaderSamplerSlots, 0, static_cast<u64>(g_nShaderDirtySRVCount) * 8ull);
    g_nShaderPrevSRVCount = g_nShaderDirtySRVCount;
    g_nShaderDirtySRVCount = 0u;
}

// @decomp va=0x1403cd670 symbol=QueuedCtx_FlushDynamicIB status=cleaned name=sub_1403cd670 subsys=rendering
extern "C" DECOMP_NOINLINE void QueuedCtx_FlushDynamicIB(ShaderQueuedIBCtx* pCtx, const ShaderQueuedIBReq* pReq)
{
    u32 nCount = pReq->m_nCount;
    u32 nFirst = pReq->m_nFirst;
    pCtx->m_nLastFirst = nFirst;
    u32 nNewHead = ((nFirst + nCount) * 2u) & (pCtx->m_nRingSize - 1u);
    pCtx->m_nLastCount = pReq->m_nCount;
    void* pDst = Shader_LockDynIB(pReq->m_nCount);
    if (pDst)
    {
        Shader_CopyRingBytes(pDst, pCtx->m_pRingBase + (nFirst * 2u), nCount * 2u);
        Shader_UnlockDynIB(pReq->m_nCount);
        pCtx->m_nCommittedFirst = pReq->m_nFirst;
    }
    else
    {
        pCtx->m_nCommittedFirst = 0xFFFFFFFFu;
    }
    pCtx->m_nRingHead = nNewHead;
}

// ============================================================================
// Additional clean D3D11 shader, texture, and math implementations
// ============================================================================

// @decomp va=0x140430000 symbol=Math_NormalizeAngles status=cleaned name=sub_140430000 subsys=rendering
extern "C" DECOMP_NOINLINE void Math_NormalizeAngles(Vector* pAng)
{
    f32 x = Shader_FModF(pAng->x, 360.0f);
    if (x > 180.0f)
        x += -360.0f;
    else if (x < -180.0f)
        x += 360.0f;
    pAng->x = x;

    f32 y = Shader_FModF(pAng->y, 360.0f);
    if (y > 180.0f)
        y += -360.0f;
    else if (y < -180.0f)
        y += 360.0f;
    pAng->y = y;

    f32 z = Shader_FModF(pAng->z, 360.0f);
    if (z > 180.0f)
        z += -360.0f;
    else if (z < -180.0f)
        z += 360.0f;
    pAng->z = z;
}

// @decomp va=0x1403c7ae0 symbol=Mat_UpdateFrameTimeWindow status=cleaned name=sub_1403c7ae0 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat_UpdateFrameTimeWindow(ShaderFrameTimer* pTimer, f64 dSample)
{
    if (pTimer->m_dMinSample > dSample)
        pTimer->m_dMinSample = dSample;
    f64 dDeadline = pTimer->m_dWindow + pTimer->m_dStartTime;
    if (Shader_PlatFloatTime() > dDeadline)
    {
        pTimer->m_dLastMin = pTimer->m_dMinSample;
        pTimer->m_bHasResult = 1;
        pTimer->m_dStartTime = Shader_PlatFloatTime();
        pTimer->m_dMinSample = 3.4028234663852886e+38;
    }
}
