// @decomp-flags /fp:precise
// MaterialSystem rendering, shader state, D3D11 resource, mathlib, and utility helpers.
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <stdarg.h>
#include <string.h>

// ============================================================================
// Interfaces & data structures
// ============================================================================

struct ShaderMeshVBDescM2
{
    void* m_pVB;                 // +0x00
    u32 m_nStride;               // +0x08
    u32 m_nPad0C;
    u32 m_nOffset;               // +0x10
    u32 m_nCount;                // +0x14
};

struct ShaderStateBlockD0M2
{
    u64 m_q00[8];                // +0x00..+0x3F
    u64 m_q40[2];                // +0x40..+0x4F
    u8 m_Pad50[0x68];            // +0x50..+0xB7
    u32 m_nValB8;                // +0xB8
    u8 m_PadBC[0x0C];            // +0xBC..+0xC7
    u16 m_wValC8;                // +0xC8
    u8 m_PadCA[0x06];            // +0xCA..+0xCF
};
static_assert(sizeof(ShaderStateBlockD0M2) == 0xD0, "ShaderStateBlockD0M2 size");

struct ShaderStateBlockD8M2
{
    u8 m_Data[0xD0];             // +0x00..+0xCF
    void* m_pConstBufD0;         // +0xD0
};
static_assert(sizeof(ShaderStateBlockD8M2) == 0xD8, "ShaderStateBlockD8M2 size");

struct ShaderTexSlot88M2
{
    u8 m_Pad00[0x10];
    void* m_pRes10;              // +0x10
    void* m_pSRV18;              // +0x18
    void* m_pUAV20;              // +0x20
    u8 m_Pad28[0x10];
    void* m_pRTV38;              // +0x38
    u8 m_Pad40[0x08];
    u8 m_nFlag48;                // +0x48
    u8 m_Pad49[0x05];
    u16 m_wState4E;              // +0x4E
    u8 m_Pad50[0x08];
};
static_assert(sizeof(ShaderTexSlot88M2) == 0x58, "ShaderTexSlot88M2 size");

struct ShaderSlotEntry24M2
{
    u32 m_nId00;                 // +0x00
    u8 m_Pad04[0x0C];
    u32 m_nTag10;                // +0x10
    volatile u8 m_nFlag14;       // +0x14
    u8 m_Pad15[0x03];
};
static_assert(sizeof(ShaderSlotEntry24M2) == 0x18, "ShaderSlotEntry24M2 size");

struct ShaderPassStateOutM2
{
    u32 m_nBlend[8];             // +0x00..+0x1F
    u32 m_nFlags20;              // +0x20
    u16 m_wState24;              // +0x24
    u16 m_wState26;              // +0x26
    u8 m_Pad28[0x10];
    u64 m_nComboFlags38;         // +0x38
    const char* m_pPSName40;     // +0x40
    const char* m_pVSName48;     // +0x48
    const char* m_pGSName50;     // +0x50
    u8 m_Pad58[0x18];
    u32 m_nFlags70;              // +0x70
    u32 m_nFlags74;              // +0x74
};

struct RenderDataRingM2
{
    u8* m_pWritePtr;             // +0x00
    u8* m_pLimitPtr;             // +0x08
    u8 m_Pad10[0x08];
    u8* m_pBasePtr;              // +0x18
    u8 m_Pad20[0x11];
    u8 m_bLocked31;              // +0x31
    u8 m_Pad32[0x0E];
    s64 m_nHighWater40;          // +0x40
    u8 m_Pad48[0x18];
    u64 m_nMinSize60;            // +0x60
};
static_assert(sizeof(RenderDataRingM2) == 0x68, "RenderDataRingM2 size");

struct Matrix3x4M2
{
    f32 m[3][4];
};

struct Matrix4x4M2
{
    f32 m[4][4];
};

struct Quat4M2
{
    f32 x, y, z, w;
};

struct Vec2M2
{
    f32 x, y;
};

struct LightBatchEntry128M2
{
    u8 m_Pad00[0x30];
    Vector m_vPos30;             // +0x30 (relative to +0x12CFA0 -> +0x12CFD0)
    u32 m_nPad3C;
    Vector m_vAxisA40;           // +0x40 (+0x12CFE0)
    u32 m_nPad4C;
    Vector m_vAxisB50;           // +0x50 (+0x12CFF0)
    u32 m_nFlags5C;              // +0x5C
    u8 m_Pad60[0x20];
};
static_assert(sizeof(LightBatchEntry128M2) == 0x80, "LightBatchEntry128M2 size");

struct LightBatchTableM2
{
    u8 m_Pad00[0x12CFA0];
    LightBatchEntry128M2 m_Entries[0x4000];
};

struct D3D11MappedM2
{
    void* pData;
    u32 RowPitch;
    u32 DepthPitch;
};

struct ID3D11ContextM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void PSSetShaderResources(u32 StartSlot, u32 NumViews, void* const* ppSRVs) = 0; // +0x40
    virtual void PSSetShader(void* pPS, void* const* ppClass, u32 NumClass) = 0;             // +0x48
    virtual void V0A() = 0;
    virtual void VSSetShader(void* pVS, void* const* ppClass, u32 NumClass) = 0;             // +0x58
    virtual void V0C() = 0; virtual void V0D() = 0;
    virtual s32 Map(void* pRes, u32 Sub, u32 MapType, u32 MapFlags, D3D11MappedM2* pMapped) = 0; // +0x70
    virtual void Unmap(void* pRes, u32 Sub) = 0;                                             // +0x78
    virtual void V10() = 0;
    virtual void IASetInputLayout(void* pLayout) = 0;                                        // +0x88
    virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0;
    virtual void VSSetShaderResources(u32 StartSlot, u32 NumViews, void* const* ppSRVs) = 0; // +0xC8
    virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void End(void* pAsync) = 0;                                                      // +0xE0
    virtual s32 GetData(void* pAsync, void* pData, u32 DataSize, u32 GetDataFlags) = 0;      // +0xE8
    virtual void V1E() = 0;
    virtual void GSSetShaderResources(u32 StartSlot, u32 NumViews, void* const* ppSRVs) = 0; // +0xF8
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0;
    virtual void RSSetState(void* pState) = 0;                                               // +0x158
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0;
    virtual void CopyResource(void* pDst, void* pSrc) = 0;                                   // +0x178
    virtual void V30() = 0; virtual void V31() = 0;
    virtual void ClearRenderTargetView(void* pRTV, const f32* pColor) = 0;                   // +0x190
    virtual void V33() = 0; virtual void V34() = 0;
    virtual void ClearDepthStencilView(void* pDSV, u32 Flags, f32 Depth, u8 Stencil) = 0;    // +0x1A8
    virtual void V36() = 0;
    virtual void V37() = 0; virtual void V38() = 0;
    virtual void ResolveSubresource(void* pDst, u32 DstSub, void* pSrc, u32 SrcSub, u32 Fmt) = 0; // +0x1C8
    virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0;
    virtual void CSSetShaderResources(u32 StartSlot, u32 NumViews, void* const* ppSRVs) = 0; // +0x218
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
    virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void ClearState() = 0;        // +0x370
    virtual void Flush() = 0;             // +0x378
};

struct IDXGISwapChainM2
{
    virtual void V00() = 0; virtual void V01() = 0;
    virtual u32 Release() = 0;                                                       // +0x10
    virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual s32 SetFullscreenState(s32 bFullscreen, void* pTarget) = 0;              // +0x50
    virtual s32 GetFullscreenState(s32* pbFullscreen, void** ppTarget) = 0;          // +0x58
    virtual s32 GetDesc(void* pDesc) = 0;                                            // +0x60
};

struct ICOMUnknownM2
{
    virtual void V00() = 0; virtual void V01() = 0;
    virtual u32 Release() = 0;                                                       // +0x10
};

struct ITextureDimsM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0;
    virtual s32 GetHeight() = 0;                                                     // +0x28
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual s32 GetWidth() = 0;                                                      // +0x90
    virtual void V13() = 0; virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0;
    virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0;
    virtual void V1B() = 0; virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0;
    virtual void V1F() = 0; virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0;
    virtual void V23() = 0; virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0;
    virtual void V27() = 0; virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0;
    virtual s16 GetHandle(s32 nFrame) = 0;                                           // +0x158
    virtual void V2C() = 0;
    virtual void ReleaseTex(s32 nFlag) = 0;                                          // +0x168
};

struct IHWConfigM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual u32 GetMaxAniso() = 0;                                                   // +0x18
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0;
    virtual bool SupportsFeature() = 0;                                              // +0x128
    virtual void V26() = 0; virtual void V27() = 0; virtual void V28() = 0; virtual void V29() = 0;
    virtual void V2A() = 0; virtual void V2B() = 0; virtual void V2C() = 0; virtual void V2D() = 0;
    virtual void V2E() = 0; virtual void V2F() = 0;
    virtual u8* GetCapsObj() = 0;                                                    // +0x180
};

struct IConVarBaseM2
{
    virtual void V00() = 0;
    virtual bool IsCommand() = 0;                                                    // +0x08
    virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0;
    virtual const char* GetName() = 0;                                               // +0x30
};

struct IConVarNotifyM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual void SetValueFrom(void* pVar) = 0;                                       // +0x18
};

struct ICVarSysM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0;
    virtual void RegisterConCommand(IConVarBaseM2* pCmd) = 0;                        // +0x48
    virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void* FindVar(const char* pName) = 0;                                    // +0x60
};

struct IMatRenderCtxBaseM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual void* GetRenderTargetKey() = 0;                                          // +0x58
};

struct IMatRenderCtxV19M2
{
    virtual void V00() = 0;
    // slot 191 = 0x5F8 / 8
    virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0;
    virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0;
    virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0;
    virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0;
    virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0;
    virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0;
    virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0; virtual void V1C() = 0;
    virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0; virtual void V20() = 0;
    virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0; virtual void V24() = 0;
    virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0; virtual void V28() = 0;
    virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0; virtual void V2C() = 0;
    virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0; virtual void V30() = 0;
    virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0;
    virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0;
    virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0;
    virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0; virtual void V40() = 0;
    virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0; virtual void V44() = 0;
    virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0; virtual void V48() = 0;
    virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0; virtual void V4C() = 0;
    virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0; virtual void V50() = 0;
    virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0; virtual void V54() = 0;
    virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0;
    virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0;
    virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0; virtual void V60() = 0;
    virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0;
    virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0;
    virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0;
    virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0;
    virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0;
    virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0; virtual void V78() = 0;
    virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0;
    virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0; virtual void V80() = 0;
    virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0; virtual void V84() = 0;
    virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0; virtual void V88() = 0;
    virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0; virtual void V8C() = 0;
    virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0; virtual void V90() = 0;
    virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0; virtual void V94() = 0;
    virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0; virtual void V98() = 0;
    virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0; virtual void V9C() = 0;
    virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0; virtual void VA0() = 0;
    virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0; virtual void VA4() = 0;
    virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0; virtual void VA8() = 0;
    virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0; virtual void VAC() = 0;
    virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0; virtual void VB0() = 0;
    virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0; virtual void VB4() = 0;
    virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0; virtual void VB8() = 0;
    virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0; virtual void VBC() = 0;
    virtual void VBD() = 0; virtual void VBE() = 0;
    virtual IMatRenderCtxBaseM2* GetBaseTex() = 0;                                   // +0x5F8
};

struct BufResourceSlot32M2
{
    ICOMUnknownM2* m_pBuf;       // +0x00
    ICOMUnknownM2* m_pSRV;       // +0x08
    ICOMUnknownM2* m_pUAV;       // +0x10
    u64 m_Pad18;
};
static_assert(sizeof(BufResourceSlot32M2) == 0x20, "BufResourceSlot32M2 size");

struct UtlVecU32M2
{
    u32* m_pMem;                 // +0x00
    s64 m_nAlloc;                // +0x08
    s64 m_nGrow;                 // +0x10
    s32 m_nSize;                 // +0x18
    u32 m_nPad1C;
    u32* m_pElements;            // +0x20
};

struct FixedPoolAllocM2
{
    u8 m_Pad00[0x10];
    u8 m_Pool10[0x0C];           // +0x10
    u32 m_nCap1C;                // +0x1C
    u8* m_pData20;               // +0x20
};

struct RefStrHeaderM2
{
    struct IRefStrMgrM2* m_pMgr; // +0x00
    volatile long m_nRefCount;   // +0x08
};

struct IRefStrMgrM2
{
    virtual void V00() = 0;
    virtual void FreeBlock(RefStrHeaderM2* pHdr) = 0;                                // +0x08
};

struct RefStrNodePoolM2
{
    u64 m_Pad00;
    void (*m_pfnFree)(RefStrNodePoolM2*, void*);                                     // +0x08
};

struct HashLinkNodeM2
{
    u8 m_Pad00[0x10];
    HashLinkNodeM2* m_pNext10;   // +0x10
};

struct HashBucketM2
{
    u8 m_Pad00[0x18];
    HashLinkNodeM2* m_pHead18;   // +0x18
};

struct DownsampleParamsM2
{
    u8 m_Pad00[0x28];
    ITextureDimsM2* m_pTex28;    // +0x28
    u8 m_Pad30[0x18];
    s32 m_nFlag48;               // +0x48
};

struct DownsampleOutM2
{
    u64 m_q00;                   // +0x00
    u64 m_q08;                   // +0x08
    u8 m_Pad10[0x68];
    s16 m_hTex78;                // +0x78
};

struct MatrixStackStateM2
{
    u8 m_Pad00[0x568];
    u32 m_nDirtyMask568;         // +0x568
    u8 m_Pad56C[0x0C];
    s32 m_nStackTop578[6];       // +0x578
    alignas(16) Matrix4x4M2 m_Stacks590[6][16]; // +0x590 (each mode has 16 x 64B = 0x400B; mode 3 is at +0x1190)
};

struct Matrix3x4ArrM2
{
    f32 m[3][4];
};
static_assert(sizeof(Matrix3x4ArrM2) == 0x30, "Matrix3x4ArrM2 size");

struct PerFrameCBDataM2
{
    u8 m_Data[0xD0];
};

struct D3D11DepthStencilDescM2
{
    u32 DepthEnable;             // +0x00
    u32 DepthWriteMask;          // +0x04
    u32 DepthFunc;               // +0x08
    u32 StencilEnable;           // +0x0C
    u8  StencilReadMask;         // +0x10
    u8  StencilWriteMask;        // +0x11
    u16 Pad12;
    u32 FrontFail;               // +0x14
    u32 FrontDepthFail;          // +0x18
    u32 FrontPass;               // +0x1C
    u32 FrontFunc;               // +0x20
    u32 BackFail;                // +0x24
    u32 BackDepthFail;           // +0x28
    u32 BackPass;                // +0x2C
    u32 BackFunc;                // +0x30
};
static_assert(sizeof(D3D11DepthStencilDescM2) == 0x34, "D3D11DepthStencilDescM2 size");

struct ID3D11DeviceM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual s32 CreateBuffer(const void* pDesc, const void* pInit, void** ppBuf) = 0; // +0x18
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual s32 CreateShaderResourceView(void* pRes, const void* pDesc, void** ppSRV) = 0;  // +0x38
    virtual s32 CreateUnorderedAccessView(void* pRes, const void* pDesc, void** ppUAV) = 0; // +0x40
    virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0;
    virtual s32 CreateDepthStencilState(const D3D11DepthStencilDescM2* pDesc, void** ppState) = 0; // +0xA8
};

struct MatRTStackEntry160M2
{
    void* m_pRT00;               // +0x00
    void* m_pRT08;               // +0x08
    void* m_pRT10;               // +0x10
    void* m_pRT18;               // +0x18
    void* m_pRT20;               // +0x20
    void* m_pRT28;               // +0x28
    void* m_pRT30;               // +0x30
    void* m_pRT38;               // +0x38
    void* m_pSlots40[8];         // +0x40..+0x7F
    u16   m_w80;                 // +0x80
    u16   m_wPad82;
    u32   m_nRect84[4];          // +0x84..+0x93
    u32   m_n94;                 // +0x94
    u64   m_q98;                 // +0x98
};
static_assert(sizeof(MatRTStackEntry160M2) == 0xA0, "MatRTStackEntry160M2 size");

struct MatRenderCtxBaseM2
{
    u8 m_Pad00[0x58];
    MatRTStackEntry160M2* m_pStack58; // +0x58
    u8 m_Pad60[0x10];
    s32 m_nStackDepth70;              // +0x70
};

struct MatSysCfgEntryM2
{
    u8 m_Pad00[0x200];
    u32 m_nVal200;               // +0x200
    u8 m_Pad204[0x20];
};
static_assert(sizeof(MatSysCfgEntryM2) == 0x224, "MatSysCfgEntryM2 size");

struct BuddyAllocM2
{
    u8 m_Pad00[0x14];
    u32 m_nMaxOrder14;           // +0x14
    s32 m_nBaseOrder18;          // +0x18
};

struct RenderDataRing68M2
{
    u8* m_pCur00;                // +0x00
    u8 m_Pad08[0x10];
    u8* m_pBase18;               // +0x18
    u8 m_Pad20[0x48];
};
static_assert(sizeof(RenderDataRing68M2) == 0x68, "RenderDataRing68M2 size");

struct ScratchAllocM2
{
    u8 m_Pad00[0x10];
    void* m_pSub10;              // +0x10
    void (*m_pfnFree18)(void* pSub, void* pPtr); // +0x18
};

struct ScratchNodeHdrM2
{
    u32 m_nOffset00;             // +0x00
    u32 m_nPad04;
    ScratchNodeHdrM2* m_pPrev08; // +0x08
    ScratchNodeHdrM2* m_pNext10; // +0x10
};

struct RFixedArrayM2
{
    u32 m_nHead00;               // +0x00
    u32 m_nTail04;               // +0x04
    u32 m_nStride08;             // +0x08
    u32 m_nCapacity0C;           // +0x0C
    u8* m_pData10;               // +0x10
    u32 m_nCount18;              // +0x18
};

struct TexGroupEntryM2
{
    u8 m_Pad00[0x38];
    u16 m_wHandle38;             // +0x38
    u8 m_Pad3A[0x0A];
    s32 m_nState44;              // +0x44
};

struct TexGroupM2
{
    u8 m_Pad00[0x58];
    TexGroupEntryM2** m_ppEntries58; // +0x58
    u16 m_nCount60;                  // +0x60
};

struct Win32MsgM2
{
    void* hwnd;
    u32 message;
    u32 pad0C;
    u64 wParam;
    s64 lParam;
    u32 time;
    s32 ptX;
    s32 ptY;
    u32 pad2C;
};

struct CmdQueueM2
{
    void* m_p00;
    u8*   m_pBuf08;              // +0x08
    u32   m_n10;
    u32   m_nReadPos14;          // +0x14
};

struct IMaterialSysFindTexM2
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
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0;
    virtual ITextureDimsM2* FindTextureByName(const char* pName, bool bFlag) = 0; // +0x378
};

struct IHWConfigVisM2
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
    virtual bool SupportsVisPS50() = 0; // +0x168
};

struct ShaderBindOutM2
{
    u64 m_q00;
    u64 m_q08;
    void* m_pCB10;               // +0x10
    u8 m_Pad18[0x60];
    s16 m_hTex78[4];             // +0x78..+0x7F
};

struct ShaderBindTSAAOutM2
{
    u8 m_Pad00[0x78];
    struct TSAATexBlockM2* m_pBlock78; // +0x78
};

struct TSAATexBlockM2
{
    u16 m_hTex[6];               // +0x00..+0x0B
    u32 m_nParam0C;              // +0x0C
    u32 m_nParam10;              // +0x10
};

struct CTextureDescM2
{
    u8 m_Pad00[0x14];
    u32 m_nFlags14;              // +0x14
    u8 m_Pad18[0x0C];
    u32 m_nFormat24;             // +0x24
    u8 m_Pad28[0x08];
    u16 m_nWidth30;              // +0x30
    u16 m_nHeight32;             // +0x32
    u16 m_nDepth34;              // +0x34
    u16 m_nPad36;
    u16 m_nSlices38;             // +0x38
};

struct IDXGIAdapterM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual s32 EnumOutputs(u32 Output, void** ppOutput) = 0; // +0x38
};

struct ID3D11BufferM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0;
    virtual void GetDesc(void* pDesc) = 0;                    // +0x50
};

struct ID3D11SRVM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void GetDesc(void* pDesc) = 0;                    // +0x40
};

struct ITextureRefM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void IncrementReferenceCount(s32 nDelta) = 0;     // +0x70
    virtual void DecrementReferenceCount(s32 nDelta) = 0;     // +0x78
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0;
    virtual void Download() = 0;                              // +0x98
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0;
    virtual s16 GetHandle(s32 nFrame) = 0;                    // +0x158
};

struct IKeyValuesSysM2
{
    virtual void V00() = 0;
    virtual void* AllocKeyValuesMemory(s32 nSize) = 0;        // +0x08
    virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0;
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual s32 GetSymbolForString(s32* pOutSym, const char* pName, bool bCreate) = 0; // +0x50
};

struct IMaterialVisM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void IncrementReferenceCount() = 0;               // +0x60
    virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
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
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0;
    virtual void Refresh() = 0;                               // +0x298
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0;
    virtual u16 FindVarFast(const char* pName, void* pA, void* pB) = 0; // +0x318
};

struct IMatSysCreateMatM2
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
    virtual void V64() = 0;
    virtual IMaterialVisM2* CreateMaterial(const char* pName, void* pUnused, void* pKV) = 0; // +0x328
};

struct FenceNode64M2
{
    u64 m_q00;
    u64 m_q08;
    u64 m_q10;
    u64 m_q18;
    u64 m_q20;
    u64 m_q28;
    FenceNode64M2* m_pPrev30;    // +0x30
    FenceNode64M2* m_pNext38;    // +0x38
};

struct StreamSlot64M2
{
    u8 m_State00;
    u8 m_Pad01[0x3F];
};
static_assert(sizeof(StreamSlot64M2) == 0x40, "StreamSlot64M2 size");

struct DynMeshStateM2
{
    s32 m_nRemaining00[11];      // +0x00..+0x2B
    u32 m_nTotals2C[100];        // +0x2C
};

struct RasterCacheM2
{
    u8 m_Pad00[0xD48C0];
    u16 m_Keys[64];              // +0xD48C0
    void* m_States[64];          // +0xD4940
    u16 m_Hash[256];             // +0xD4B40
};

struct InputLayoutCacheM2
{
    void* m_pVSData00[256];      // +0x0000
    void* m_pVSSize800[256];     // +0x0800
    s16   m_wHeadA00[256];       // +0x1400 (0xA00 * 2)
    s16   m_wNextB00[1024];      // +0x1600 (0xB00 * 2)
    u64   m_nFormat1E00[1024];   // +0x1E00
    void* m_pLayout3E00[1024];   // +0x3E00
};

struct StreamBufReaderM2
{
    u8 m_Pad00[0x2B0];
    u8* m_pReadPtr2B0;           // +0x2B0
    u8 m_Pad2B8[0x290];
    u64 m_nSkipRem548;           // +0x548
    u64 m_nOutRem550;            // +0x550
    u8* m_pOutPtr558;            // +0x558
    u64 m_nChunkRem560;          // +0x560
};

struct RSONLexerM2
{
    const char* m_pCur00;        // +0x00
    const char* m_pTokStart08;   // +0x08
};

struct RSONTokenM2
{
    u32 m_nType00;               // +0x00
    u32 m_nPad04;
    char m_szText08[0xF8];       // +0x08
};

struct ShaderDrawBatchInM2
{
    void* m_p00;                 // +0x00
    u32   m_n08;                 // +0x08
    u16   m_w0C;                 // +0x0C
    u16   m_w0E;
    void* m_p10;                 // +0x10
    u32   m_n18;                 // +0x18
    u32   m_n1C;                 // +0x1C
    u32   m_n20;                 // +0x20
    u32   m_n24;                 // +0x24
    u32   m_n28;                 // +0x28
    u32   m_n2C;                 // +0x2C
    u32   m_n30;                 // +0x30
};

struct ShaderDrawState216M2
{
    u8 m_Pad00[0x58];
    u8 m_Data58[0x64];           // +0x58..+0xBB
    u32 m_nBC;                   // +0xBC
    u32 m_nC0;                   // +0xC0
    u8 m_PadC4[0x0C];
};
static_assert(sizeof(ShaderDrawState216M2) == 0xD0, "ShaderDrawState216M2 size");

struct D3D11BufDescM2
{
    u32 ByteWidth;               // +0x00
    u32 Usage;                   // +0x04
    u32 BindFlags;               // +0x08
    u32 CPUAccessFlags;          // +0x0C
    u32 MiscFlags;               // +0x10
    u32 StructureByteStride;     // +0x14
};

struct D3D11SubresDataM2
{
    const void* pSysMem;         // +0x00
    u32 SysMemPitch;             // +0x08
    u32 SysMemSlicePitch;        // +0x0C
};

struct D3D11SRVDescM2
{
    u32 Format;                  // +0x00
    u32 ViewDimension;           // +0x04
    u32 FirstElement;            // +0x08
    u32 NumElements;             // +0x0C
    u32 Flags;                   // +0x10
    u32 Pad14;
};

struct D3D11UAVDescM2
{
    u32 Format;                  // +0x00
    u32 ViewDimension;           // +0x04
    u32 FirstElement;            // +0x08
    u32 NumElements;             // +0x0C
    u32 Flags;                   // +0x10
};

struct D3D11TexSRVDescM2
{
    u32 Format;                  // +0x00
    u32 Pad04[5];
};

struct MatListenerListM2
{
    u8 m_Pad00[0x998];
    void** m_pItems998;          // +0x998
    u8 m_Pad9A0[0x10];
    s32 m_nCount9B0;             // +0x9B0
};

struct ParticleLightStateM2
{
    u8 m_Pad00[0x10];
    Vector m_v10;                // +0x10
    u32 m_Pad1C;
    Vector m_v20;                // +0x20
    u32 m_Pad2C;
    Vector m_v30;                // +0x30
};

struct QueuedMeshCtxM2
{
    u8 m_Pad00[0x178];
    u8 m_Alloc178[0x0C];         // +0x178
    u32 m_nPos184;               // +0x184
    u8 m_Pad188[0x20];
    u64 m_q1A8;                  // +0x1A8
    u32 m_n1B0;                  // +0x1B0
};

struct QueuedMeshOutM2
{
    u32 m_nOffset00;             // +0x00
    u32 m_nSize04;               // +0x04
    u16 m_wStride08;             // +0x08
    u16 m_wPad0A;
};

struct MatRefractParamM2
{
    u8 m_Pad00[0x72];
    u16 m_wType72;               // +0x72
    u16 m_wOff74;                // +0x74
    u8  m_nKind76;               // +0x76
};

struct MatRefractInstM2
{
    MatRefractParamM2* m_pDesc00; // +0x00
    u8* m_pData08;                // +0x08
};

extern "C"
{
    extern void* g_pMatObjVtable_M2;
    extern void* g_pMatObjVtableDerived_M2;
    extern void* g_pMatObjVtableDerived2_M2;
    extern void* g_pVTableTexInt_M2;
    extern void* g_pVTableFacetBase_M2;
    extern void* g_pVTablePolyhedron_M2;
    extern void* g_pGlobalVB_M2;
    extern ID3D11ContextM2* g_pD3D11Context_M2;
    extern IDXGISwapChainM2* g_pSwapChain_M2;
    extern ShaderStateBlockD0M2 g_CurrentRTState_M2;
    extern ShaderTexSlot88M2** g_ppTexSlotPages_M2;
    extern s16 g_nTexHandleBase_M2;
    extern u16 g_wSpecialTexBase_M2;
    extern Vector g_CamVec0_M2;
    extern Vector g_CamVec1_M2;
    extern Vector g_CamVec2_M2;
    extern f32 g_flCamScale_M2;
    extern u8* g_pGlobalStateD8Ptr_M2;
    extern void* g_pShutdownNullA_M2;
    extern alignas(16) u8 g_ShutdownZero16_M2[16];
    extern void* g_pShutdownNullB_M2;
    extern u32 g_nShaderRenderFlags_M2;
    extern u32 g_nShaderDirtyBits_M2;
    extern u32 g_nShaderClipPlanes_M2;
    extern u32 g_nCurrentSlotId_M2;
    extern ShaderSlotEntry24M2 g_SlotEntries_M2[4];
    extern volatile u32 g_nSlotGlobalTag_M2;
    extern s32 g_nRenderDataIdxB_M2;
    extern RenderDataRingM2 g_RenderDataRings_M2[2];

    // Batch 4 globals
    extern alignas(16) u32 g_LogMask_M2[4];
    extern f32 g_flClearColorR_M2;
    extern f32 g_flClearColorG_M2;
    extern f32 g_flClearColorB_M2;
    extern f32 g_flClearColorA_M2;
    extern LightBatchTableM2 g_LightBatchTable_M2;
    extern u32 g_nLightBatchMax_M2;
    extern f64 g_dLastCurTime_M2;
    extern f32 g_flDeltaTime_M2;
    extern f32 g_flCurTimeOut_M2;
    extern f32 g_flPrevTimeOut_M2;
    extern u32 g_nFrameCountCur_M2;
    extern u32 g_nFrameCountOut_M2;
    extern u32 g_nCurTimeDirtyFlags_M2;
    extern BufResourceSlot32M2 g_BufResSlots_M2[2048];
    extern u8 g_BufResCS_M2[40];
    extern u8 g_BufResPool_M2[32];
    extern u32 g_nCurrentAniso_M2;
    extern u32 g_nCurrentFilterMode_M2;
    extern u8 g_HWConfigBuf_M2[8];
    extern ICOMUnknownM2* g_pSamplerStates_M2[32];
    extern u8 g_HashListCS_M2[40];
    extern IHWConfigM2* g_pMatContextCaps_M2;
    extern void* g_pFallbackTex_M2;
    extern s32 g_nTrackedTexCount_M2;
    extern ITextureDimsM2* g_pTrackedTexArr_M2[256];
    extern u8* g_pSkyCVar_M2;
    extern ICVarSysM2* g_pCVarSys_M2;
    extern IMatRenderCtxBaseM2* g_pGlobalActiveRT_M2;

    extern void (*g_pfnQPC_M2)(s64*);
    extern void (*g_pfnQPF_M2)(s64*);
    extern void (*g_pfnEnterCritSec_M2)(void*);
    extern void (*g_pfnLeaveCritSec_M2)(void*);

    // External functions
    extern void Shader_CopyObj_M2(void* pSrc, void* pDst);
    extern void OperatorDeleteSized_M2(void* pMem, u64 nSize);
    extern void DispatchDrawCall_M2(void* pStream, void* pVB, u32 nStride, u32 nR9, u32 nVtxOff, u32 nBaseVtx, u8 bFlag, void* pIB, u32 nFirstIdx, u32 nIdxCount, u32 nPrimType, void* pExtra, u32 nInst, u64 nZero);
    extern void Shader_BindConstBuf_M2(void* pTarget, void* pBuf);
    extern void Shader_ApplyRTState_M2(const ShaderStateBlockD0M2* pState);
    extern void Shader_ClearSwapTargets_M2();
    extern void Shader_DestroyDeviceSubA_M2();
    extern void Shader_DestroyDeviceSubB_M2();
    extern void RenderData_TrimRing_M2(RenderDataRingM2* pRing, u8* pTarget);

    // Batch 4 external functions
    extern void AngleMatrix_M2(const Vector* pAngles, Matrix3x4M2* pMat);
    extern void QuatToMatrix_M2(const Quat4M2* pQuat, Matrix3x4M2* pMat);
    extern void MatrixAngles_M2(const Matrix3x4M2* pMat, Vector* pAngles);
    extern void HermiteVec_M2(const Vector* p0, const Vector* p1, const Vector* t0, const Vector* t1, f32 flT, Vector* pOut);
    extern f32 CalcLineParam_M2(const Vector* pPt, const Vector* pA, const Vector* pB, Vector* pDir);
    extern f32 FastAtan2Pair_M2(const __m128* pPair);
    extern void QuaternionAlign_M2(const Quat4M2* pP, const Quat4M2* pQ, Quat4M2* pOut);
    extern f32 fmodf_M2(f32 x, f32 y);
    extern ITextureDimsM2* TexMgr_FindById_M2(s32 nId);
    extern ITextureDimsM2* TexMgr_FindByName_M2(const char* pName);
    extern void* TexMgr_LoadTex_M2(const char* pName, void* pGroup, void* pExtra, u32 nFlags, u64 nZero);
    extern void FixedPool_FreeSlot_M2(void* pPool, u32 nHandle);
    extern void UtlVec_Grow_M2(UtlVecU32M2* pVec, s32 nNum);
    extern u32 RFixedArray_FindSlot_M2(void* pPool);
    extern void Std_DtorObj_M2(void* pObj);
    extern void Shader_ResetSamplersA_M2();

    // Batch 5 globals & externs
    extern u32 g_nFrameTimeRingIdx_M2;
    extern f64 g_dFrameTimeRing_M2[512];
    extern f64 g_dLastFrameTime_M2;
    extern MatrixStackStateM2 g_MatStack_M2;
    extern Vector g_CamSetVec0_M2;
    extern Vector g_CamSetVec1_M2;
    extern Vector g_CamSetVec2_M2;
    extern f32 g_flCamSetW_M2;
    extern u32 g_nCamSetDirty_M2;
    extern MatSysCfgEntryM2 g_MatSysCfgArr_M2[16];
    extern Matrix3x4ArrM2 g_PrevModelMatTable_M2[2][10240];
    extern u64 g_nFrameTick_M2;
    extern u32 g_nPerFrameCBFlags_M2;
    extern void* g_pPerFrameCB_M2;
    extern PerFrameCBDataM2 g_PerFrameCBData_M2;
    extern u8* g_pDepthTestCVar_M2;
    extern ID3D11DeviceM2* g_pD3D11Device_M2;
    extern u16 g_wRenderFlags65_M2;
    extern u8* g_pShaderState24_M2;
    extern void* g_pMainWindowHwnd_M2;
    extern s32 (*g_pfnIsIconic_M2)(void* hwnd);
    extern s32 (*g_pfnShowWindow_M2)(void* hwnd, s32 nCmdShow);
    extern RenderDataRing68M2 g_RenderDataRing68_M2[2];
    extern u8 g_GlobalHeapFreeObj_M2[8];
    extern void (*g_pfnGlobalHeapFree_M2)(void* pHeap, void* pMem);
    extern s32 g_nLightFreeHead_M2;
    extern s32 g_nLightAllocCount_M2;
    extern s32 g_nLightHighWater_M2;
    extern s32 g_nLightExtraMax_M2;
    extern s32 (*g_pfnPeekMessageA_M2)(Win32MsgM2* pMsg, void* hWnd, u32 wMin, u32 wMax, u32 wRemove);
    extern s32 (*g_pfnTranslateMessage_M2)(const Win32MsgM2* pMsg);
    extern s64 (*g_pfnDispatchMessageA_M2)(const Win32MsgM2* pMsg);
    extern void* (*g_pfnGetFocus_M2)();
    extern s32 (*g_pfnTranslateAcceleratorA_M2)(void* hWnd, void* hAccTable, Win32MsgM2* pMsg);
    extern s32 g_bWindowQuitFlag_M2;
    extern u8 g_bWindowLoopActive_M2;
    extern void* g_hAccelTable_M2;
    extern s16 g_nLogLumSpecialIdx_M2;
    extern IMaterialSysFindTexM2* g_pMatSysFindTex_M2;
    extern u16 g_wTSAAExtraTex_M2;
    extern u8 g_HWConfigVisObj_M2[8];
    extern void* g_pActivePS_M2;

    extern void BufRes_Create_M2(u32 a, u32 b, void* c, void* d, u16 e);
    extern void MatrixMul4x4_Ext_M2(Matrix4x4M2* out, const Matrix4x4M2* a, const Matrix4x4M2* b);
    extern void MatRTStack_Push_M2(void* pStack, const MatRTStackEntry160M2* pEntry);
    extern void ShaderAPI_PopMatrix_Ext_M2(s32 nMode);
    extern void* BuddyAlloc_AllocOrder_M2(BuddyAllocM2* pAlloc, u32 nOrder);
    extern void RSON_Printf_M2(void* pBuf, const char* pFmt, ...);
    extern void Shader_SetVisMode_M2(s32 bEnabled);
    extern bool Shader_ApplyVisCombo_M2(s32 nA, s32 nB, s32 nC);
    extern u32 ImageLoader_GetMemRequired_M2(u32 w, u32 h, u32 d, u32 bMip, u32 fmt, u64 zero);

    // Batch 6 globals & externs
    extern u8 g_StreamSlotCS_M2[40];
    extern StreamSlot64M2 g_StreamSlots_M2[256];
    extern u8 g_FenceSRWLock_M2[8];
    extern FenceNode64M2* g_pFenceHead_M2;
    extern FenceNode64M2* g_pFenceTail_M2;
    extern u64 g_nFenceCount_M2;
    extern void (*g_pfnAcquireSRW_M2)(void*);
    extern void (*g_pfnReleaseSRW_M2)(void*);
    extern u8* g_pParticleClearCVar_M2;
    extern u64 g_ParticleClearBuf_M2[8];
    extern Vector g_ParticleVecA_M2;
    extern Vector g_ParticleVecB_M2;
    extern Vector g_ParticleVecC_M2;
    extern u16 g_wVisQueryEnabled_M2;
    extern IMaterialVisM2* g_pVisQueryMat_M2;
    extern u16 g_wVisQueryVar_M2;
    extern u8 g_KeyValuesSysObj_M2[8];
    extern IMatSysCreateMatM2* g_pMatSysCreateMat_M2;
    extern IDXGIAdapterM2* g_pDXGIAdapter_M2;
    extern u8 g_bFullscreenActive_M2;
    extern f32 g_flGammaVal_M2;
    extern u16 g_wCurRasterKey_M2;
    extern RasterCacheM2 g_RasterCache_M2;
    extern DynMeshStateM2 g_DynMeshState_M2;
    extern s32 g_nDynMeshRingIdx_M2;
    extern u32 g_nDynMeshStride_M2;
    extern s32 g_nDynMeshType_M2;
    extern void* g_pDynMeshBuf_M2;
    extern u32 g_nDynMeshOffset_M2;
    extern u32 g_nDynMeshLocked_M2;
    extern u8 g_bCurVSLayoutSlot_M2;
    extern u64 g_nCurInputFmt_M2;
    extern InputLayoutCacheM2 g_InputLayoutCache_M2;
    extern s32 g_nInputLayoutCount_M2;
    extern void* g_pCurInputLayout_M2;
    extern u64 g_CRC64Table_M2[8][256];
    extern char g_szExeDir_M2[1024];
    extern u32 (*g_pfnGetModuleFileNameA_M2)(void* hMod, char* lpBuf, u32 nSize);
    extern ITextureRefM2* g_pEnvMapTex_M2;
    extern u16 g_wEnvMapHandle_M2;
    extern u8 g_bRefractNoCubemap_M2;

    extern s32 V_vsnprintf_1024_M2(char* pDst, u64 nSize, const char* pFmt, va_list args);
    extern FenceNode64M2* FencePool_GetFree_M2();
    extern void FencePool_UnlinkFree_M2(void* pUnused, FenceNode64M2* pNode);
    extern void ShaderDevice_ApplyGamma_M2(f32 flGamma);
    extern const char* RSON_FormatTmp_M2(const char* pFmt, const char* pName, u32 nLine, u32 nCol);
    extern ITextureRefM2* TexMgr_CreateRT_M2(const char* pName, u32 w, u32 h, u32 fmt, u32 flags, u32 nArg6, u32 nArg7, u32 nArg8, u32 nArg9);
    extern ICOMUnknownM2* ShaderDevice_CreateRasterState_M2(u16 wKey);
    extern s32 V_stricmp_M2(const char* a, const char* b);
    extern void V_strncpy_M2(char* dst, const char* src, u64 n);
    extern void V_StripExtension_M2(const char* src, char* dst, u64 n);
    extern void V_strlwr_M2(char* s);
    extern void QueuedMesh_Reserve_M2(void* pAlloc, u32 nBytes);
    extern ShaderDrawState216M2* Shader_BuildDrawState_M2(ShaderDrawState216M2* pOut, void* p00, u32 n08, u16 w0C, u32 n20, u32 n24, u32 n28, u32 n2C, u32 n30, void* pArg2);
    extern void Shader_SubmitDrawState_M2(ShaderDrawState216M2* pState);
    extern void* ShaderDevice_CreateInputLayout_M2(u64 nFmt, void* pVSData, void* pVSSize);
    extern void Platform_FixupExeDir_M2();
    extern ITextureRefM2* TexMgr_FindRefByName_M2(const char* pName);
    extern ITextureRefM2* TexMgr_LoadCube_M2(const char* pName, void* pGroup, void* pExtra, u32 nFlags, u64 nZero);
    extern const char* MatParam_GetStringFallback_M2(void* pParam, void* pField);
    extern void Shader_ResetSamplersB_M2(...);
    extern HashBucketM2* HashTable_FindBucket_M2(u64 nKey);
    extern void Shader_ClearParam_M2(void* pMat, s32 nParam);
    extern s32 V_vsnprintf_M2(char* pDst, u64 nSize, const char* pFmt, void* pArgs);
    extern u64 UTF8_Truncate_M2(char* pStr, u64 nLen);
}

// ============================================================================
// Confirmed exact matches (20 functions, 2,061 bytes)
// ============================================================================

// @decomp va=0x1404015d0 symbol=ShaderObj_CopyCtor_M2 status=cleaned name=ShaderObj_CopyCtor subsys=rendering
extern "C" DECOMP_NOINLINE void* ShaderObj_CopyCtor_M2(u8* pThis, u8* pSrc)
{
    *(void**)pThis = &g_pMatObjVtable_M2;
    u64* pFields = (u64*)(pThis + 8);
    pFields[0] = 0;
    pFields[1] = 0;
    Shader_CopyObj_M2(pSrc + 8, pFields);
    return pThis;
}

// @decomp va=0x140401890 symbol=ShaderObjDerived_CopyCtor_M2 status=cleaned name=ShaderObjDerived_CopyCtor subsys=rendering
extern "C" DECOMP_NOINLINE void* ShaderObjDerived_CopyCtor_M2(u8* pThis, u8* pSrc)
{
    *(void**)pThis = &g_pMatObjVtable_M2;
    u64* pFields = (u64*)(pThis + 8);
    pFields[0] = 0;
    pFields[1] = 0;
    Shader_CopyObj_M2(pSrc + 8, pFields);
    *(void**)pThis = &g_pMatObjVtableDerived_M2;
    return pThis;
}

// @decomp va=0x1404035c0 symbol=ShaderObjDerived2_CopyCtor_M2 status=cleaned name=ShaderObjDerived2_CopyCtor subsys=rendering
extern "C" DECOMP_NOINLINE void* ShaderObjDerived2_CopyCtor_M2(u8* pThis, u8* pSrc)
{
    *(void**)pThis = &g_pMatObjVtable_M2;
    u64* pFields = (u64*)(pThis + 8);
    pFields[0] = 0;
    pFields[1] = 0;
    Shader_CopyObj_M2(pSrc + 8, pFields);
    *(void**)pThis = &g_pMatObjVtableDerived2_M2;
    return pThis;
}










// @decomp va=0x1403d2160 symbol=CMatRenderContext_GetCamVecs_M2 status=cleaned name=CMatRenderContext::vfunc_184 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_GetCamVecs_M2(void* pThis, f32* __restrict pV0, f32* __restrict pV1, f32* __restrict pV2, f32* __restrict pScale)
{
    (void)pThis;
    f32 x0 = g_CamVec0_M2.x;
    f32 y0 = g_CamVec0_M2.y;
    pV0[0] = x0;
    f32 z0 = g_CamVec0_M2.z;
    pV0[1] = y0;
    f32 x1 = g_CamVec1_M2.x;
    pV0[2] = z0;
    f32 y1 = g_CamVec1_M2.y;
    pV1[0] = x1;
    f32 z1 = g_CamVec1_M2.z;
    pV1[1] = y1;
    f32 x2 = g_CamVec2_M2.x;
    pV1[2] = z1;
    f32 y2 = g_CamVec2_M2.y;
    pV2[0] = x2;
    f32 z2 = g_CamVec2_M2.z;
    pV2[1] = y2;
    f32 flScale = g_flCamScale_M2;
    pV2[2] = z2;
    *pScale = flScale;
}

// @decomp va=0x1403f8a80 symbol=Shader_CopyAndBindStateD8_M2 status=cleaned name=Shader_CopyAndBindStateD8 subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_CopyAndBindStateD8_M2(ShaderStateBlockD8M2* pDst, const ShaderStateBlockD8M2* pSrc)
{
    *pDst = *pSrc;
    Shader_BindConstBuf_M2(pDst, pDst->m_pConstBufD0);
    Shader_BindConstBuf_M2((u8*)pDst + 0x50, pDst->m_pConstBufD0);
    *(void**)(g_pGlobalStateD8Ptr_M2 + 0x60) = pDst;
}

// @decomp va=0x140413d40 symbol=Shader_ClearRenderTargets_M2 status=cleaned name=Shader_ClearRenderTargets subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_ClearRenderTargets_M2(bool bClearDepth)
{
    ShaderStateBlockD0M2 state = g_CurrentRTState_M2;
    state.m_q00[0] = 0;
    state.m_q00[1] = 0;
    state.m_q00[2] = 0;
    state.m_q00[3] = 0;
    state.m_q00[4] = 0;
    state.m_q00[5] = 0;
    state.m_q00[6] = 0;
    state.m_q00[7] = 0;
    state.m_nValB8 = 0;
    if (bClearDepth)
    {
        state.m_wValC8 = 0;
        state.m_q40[0] = 0;
        state.m_q40[1] = 0;
    }
    Shader_ApplyRTState_M2(&state);
}

// @decomp va=0x140402410 symbol=ShaderDevice_Shutdown_M2 status=cleaned name=ShaderDevice_Shutdown subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderDevice_Shutdown_M2()
{
    if (g_pSwapChain_M2)
        g_pSwapChain_M2->SetFullscreenState(0, 0);
    g_pD3D11Context_M2->ClearState();
    g_pD3D11Context_M2->Flush();
    Shader_ClearSwapTargets_M2();
    s16 hTex = (s16)(g_wSpecialTexBase_M2 + 0x20);
    u32 nRel = (u32)((s32)hTex - (s32)g_nTexHandleBase_M2);
    u32 idx = nRel & 0x7F;
    u64 nPage;
    _addcarry_u64(0, nRel >> 7, 0, &nPage);
    u64 offset;
    _addcarry_u64(0, idx * sizeof(ShaderTexSlot88M2), 0, &offset);

    u64 addr;
    _addcarry_u64(0, (u64)g_ppTexSlotPages_M2[nPage], 0, &addr);
    auto* page = (ShaderTexSlot88M2*)addr;
    ShaderTexSlot88M2* pSlot = reinterpret_cast<ShaderTexSlot88M2*>(offset + reinterpret_cast<u8*>(page));
    pSlot->m_pRTV38 = 0;
    pSlot->m_pSRV18 = 0;
    pSlot->m_pUAV20 = 0;
    Shader_DestroyDeviceSubA_M2();
    Shader_DestroyDeviceSubB_M2();
    if (g_pSwapChain_M2)
    {
        g_pSwapChain_M2->Release();
        g_pSwapChain_M2 = 0;
    }
    g_pShutdownNullA_M2 = 0;
    _mm_store_si128((__m128i*)g_ShutdownZero16_M2, _mm_setzero_si128());
    g_pShutdownNullB_M2 = 0;
}

// @decomp va=0x1403d4650 symbol=CMatRenderContext_SetClipMask_M2 status=cleaned name=CMatRenderContext::vfunc_22 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_SetClipMask_M2(void* pThis, u32 nMask)
{
    (void)pThis;
    g_nShaderRenderFlags_M2 = (g_nShaderRenderFlags_M2 & ~8u) | (nMask ? 8u : 0u);
    u32 nPacked = 0;
    u32 nRem = nMask;
    while (nRem)
    {
        u32 nBit = __popcnt((nRem - 1) & ~nRem);
        nPacked = (nPacked << 8) | nBit | 0x80u;
        nRem += (0xFFFFFFFFu << nBit);
    }
    if (g_nShaderClipPlanes_M2 != nPacked)
    {
        g_nShaderDirtyBits_M2 |= 8u;
        g_nShaderClipPlanes_M2 = nPacked;
    }
}

// @decomp va=0x1403ea1a0 symbol=SlotTable_ReleaseCurrent_M2 status=cleaned name=SlotTable_ReleaseCurrent subsys=rendering
extern "C" DECOMP_NOINLINE void SlotTable_ReleaseCurrent_M2(void* pUnused, bool bReset)
{
    (void)pUnused;
    u32 nTarget = g_nCurrentSlotId_M2;
    ShaderSlotEntry24M2* pFound = 0;
    for (u32 i = 0; i != 4; ++i)
    {
        if (g_SlotEntries_M2[i].m_nId00 == nTarget)
        {
            pFound = &g_SlotEntries_M2[i];
            break;
        }
    }
    if (bReset)
        pFound->m_nId00 = 0xFFFFFFFFu;
    u32 nTag = g_nSlotGlobalTag_M2;
    pFound->m_nFlag14 = 0;
    pFound->m_nTag10 = nTag;
}

// @decomp va=0x140400c70 symbol=Shader_SanitizeBlendState_M2 status=cleaned name=Shader_SanitizeBlendState subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_SanitizeBlendState_M2(ShaderPassStateOutM2* pState)
{
    for (int i = 0; i < 8; ++i)
    {
        u32 v = pState->m_nBlend[i];
        if (!(v & 2))
            pState->m_nBlend[i] = (v & 0xF0138007u) | 0x138004u;
    }
    pState->m_wState26 |= (~(pState->m_wState26 >> 1)) & 2;
    if (pState->m_wState24 & 0x10)
        pState->m_nFlags20 &= ~8u;
}

// @decomp va=0x1403ca330 symbol=CMaterialSystem_ResetAllRings_M2 status=cleaned name=CMaterialSystem::vfunc_134 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_ResetAllRings_M2()
{
    g_nRenderDataIdxB_M2 = 0;
    u8* pBase0 = g_RenderDataRings_M2[0].m_pBasePtr;
    if (pBase0 && pBase0 < g_RenderDataRings_M2[0].m_pLimitPtr && pBase0 <= g_RenderDataRings_M2[0].m_pWritePtr)
    {
        g_RenderDataRings_M2[0].m_pWritePtr = pBase0;
        if (!g_RenderDataRings_M2[0].m_bLocked31)
        {
            u8* pEnd = pBase0 + g_RenderDataRings_M2[0].m_nMinSize60;
            RenderData_TrimRing_M2(&g_RenderDataRings_M2[0], (pBase0 > pEnd) ? pBase0 : pEnd);
        }
    }
    u8* pBase1 = g_RenderDataRings_M2[1].m_pBasePtr;
    if (pBase1 && pBase1 < g_RenderDataRings_M2[1].m_pLimitPtr && pBase1 <= g_RenderDataRings_M2[1].m_pWritePtr)
    {
        g_RenderDataRings_M2[1].m_pWritePtr = pBase1;
        if (!g_RenderDataRings_M2[1].m_bLocked31)
        {
            u8* pEnd = pBase1 + g_RenderDataRings_M2[1].m_nMinSize60;
            RenderData_TrimRing_M2(&g_RenderDataRings_M2[1], (pBase1 > pEnd) ? pBase1 : pEnd);
        }
    }
}

// @decomp va=0x14043c220 symbol=FixedPool_AllocElem_M2 status=cleaned name=FixedPool_AllocElem subsys=rendering
extern "C" DECOMP_NOINLINE u8* FixedPool_AllocElem_M2(FixedPoolAllocM2* pPool, u64 nStride)
{
    u32 nSlot = RFixedArray_FindSlot_M2(pPool->m_Pool10);
    unsigned long nBit;
    u32 nShift = (_BitScanReverse(&nBit, pPool->m_nCap1C - 1) ? (nBit + 1) : 0) + 1;
    u64 nIdx = nSlot & ((1u << nShift) - 1);
    return pPool->m_pData20 + nIdx * nStride;
}

// @decomp va=0x1404239c0 symbol=Sky_InitParams_M2 status=cleaned name=Sky::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void Sky_InitParams_M2(void* pThis, u8* pMat, u8* pFlags)
{
    (void)pThis;
    u8* pInfo = *(u8**)(pMat + 8);
    *(u32*)pInfo |= 0x20000u;
    s32 nParam = (*(void**)(pInfo + 0x50) && *(s32*)(g_pSkyCVar_M2 + 0x6C) != 0) ? 8 : 9;
    Shader_ClearParam_M2(pMat, nParam);
    if (pFlags[6])
    {
        Shader_ClearParam_M2(pMat, 6);
        pFlags[6] = 0;
    }
}

// @decomp va=0x1404370a0 symbol=UTF8_Vsnprintf_M2 status=cleaned name=UTF8_Vsnprintf subsys=rendering
extern "C" DECOMP_NOINLINE u64 UTF8_Vsnprintf_M2(char* pDst, u64 nSize, const char* pFmt, void* pArgs)
{
    if (!nSize)
        return 0;
    s32 nLen = V_vsnprintf_M2(pDst, nSize, pFmt, pArgs);
    if (nLen >= 0 && (u64)(s64)nLen < nSize)
        return (u64)(s64)nLen;
    u64 nLast = nSize - 1;
    pDst[nLast] = 0;
    return UTF8_Truncate_M2(pDst, nLast);
}

// @decomp va=0x14040d700 symbol=ShaderAPI_UploadPerFrameCB_M2 status=cleaned name=ShaderAPI_UploadPerFrameCB subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_UploadPerFrameCB_M2()
{
    u32 nFlags = g_nPerFrameCBFlags_M2;
    if (!(nFlags & 8u))
        return;
    g_nPerFrameCBFlags_M2 = nFlags - 8u;
    {
        D3D11MappedM2 mapped;
        g_pD3D11Context_M2->Map(g_pPerFrameCB_M2, 0, 4, 0, &mapped);
        *(PerFrameCBDataM2*)mapped.pData = g_PerFrameCBData_M2;
    }
    g_pD3D11Context_M2->Unmap(g_pPerFrameCB_M2, 0);
}

// @decomp va=0x14041c5b0 symbol=Black_BindState_M2 status=cleaned name=Black::CShader::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void Black_BindState_M2(void* pThis, void* pParams, ShaderBindOutM2* __restrict pOut)
{
    (void)pThis; (void)pParams;
    {
        D3D11MappedM2 mapped;
        g_pD3D11Context_M2->Map(pOut->m_pCB10, 0, 4, 0, &mapped);
        _mm_storeu_ps((f32*)mapped.pData, _mm_setzero_ps());
    }
    g_pD3D11Context_M2->Unmap(pOut->m_pCB10, 0);
}

// @decomp va=0x1404437f0 symbol=RSON_ReadUnquotedStr_M2 status=cleaned name=RSON_ReadUnquotedStr subsys=rendering
extern "C" DECOMP_NOINLINE bool RSON_ReadUnquotedStr_M2(RSONLexerM2* pLex, RSONTokenM2* pTok, const char* pCur)
{
    while ((u8)*pCur > 0x20)
        ++pCur;
    pLex->m_pCur00 = pCur;
    u32 nLen = (u32)(pCur - pLex->m_pTokStart08);
    if (nLen < 0xF8)
    {
        pTok->m_nType00 = 4;
        memcpy(pTok->m_szText08, pLex->m_pTokStart08, nLen);
        pTok->m_szText08[nLen] = 0;
        return true;
    }
    pTok->m_nType00 = 0;
    memcpy(pTok->m_szText08, "String too long to fit in a token", 34);
    return false;
}

// ============================================================================
// Batch 7: Structures, externs & 48 clean rendering candidates
// ============================================================================

struct ID3D11DeviceQueryM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual s32 CreateQuery(const u64* pDesc, void** ppQuery) = 0; // +0xC0
};

struct IAspectTargetM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void SetWidescreen(const char* pName, bool bWide) = 0; // +0x40
};

struct IColorModSrcM2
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
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0;
    virtual f32 GetAlpha() = 0; // +0x2B8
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
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0;
    virtual void GetColorMod(f32* pOut) = 0; // +0x478
};

struct IShaderCapsB8M2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0;
    virtual s32 SupportsHDR() = 0; // +0xB8
};

struct ShaderComboMetaM2
{
    u8* m_pInfo00;               // +0x00
    u8 m_Pad08[4];
    u8 m_nVtxFmt0C;              // +0x0C
};

struct ShaderPassFlagsOutM2
{
    u32 m_nVal00;                // +0x00
    u32 m_nVal04;                // +0x04
    u64 m_q08;                   // +0x08
};

#pragma pack(push, 1)
struct TexCtorObjM2
{
    void* m_pVtable00;           // +0x00
    u16 m_w08;                   // +0x08
    u8 m_Pad0A[0x0A];
    u64 m_q14;                   // +0x14
    volatile long m_nRef1C;      // +0x1C
    volatile long m_nRef20;      // +0x20
    u32 m_n24;                   // +0x24
    u32 m_n28;                   // +0x28
    u16 m_w2C;                   // +0x2C
    u16 m_wPad2E;
    u32 m_n30;                   // +0x30
    u32 m_n34;                   // +0x34
    u32 m_n38;                   // +0x38
    u16 m_w3C;                   // +0x3C
    u64 m_q3E;                   // +0x3E
    u16 m_wPad46;
    u64 m_q48;                   // +0x48
    u64 m_q50;                   // +0x50
    u64 m_q58;                   // +0x58
    u64 m_q60;                   // +0x60
    u64 m_q68;                   // +0x68
    u64 m_q70;                   // +0x70
    u64 m_q78;                   // +0x78
    u64 m_q80;                   // +0x80
    u32 m_n88;                   // +0x88
};
#pragma pack(pop)

struct TexHandleListM2
{
    s32 m_nCount00;              // +0x00
    u32 m_Pad04[3];
    s16* m_pHandles10;           // +0x10
    u64 m_Pad18;
    void* m_pExtra20;            // +0x20
};

struct RHashEntry32M2
{
    u64 m_nKey00;                // +0x00
    u64 m_Pad08[3];
};
static_assert(sizeof(RHashEntry32M2) == 0x20, "RHashEntry32M2 size");

struct TexListNode24M2
{
    void (*m_pfnCb00)(void*);    // +0x00
    void* m_pUser08;             // +0x08
    u16 m_wPrev10;               // +0x10
    u16 m_wNext12;               // +0x12
    u32 m_Pad14;
};
static_assert(sizeof(TexListNode24M2) == 0x18, "TexListNode24M2 size");

struct CallbackLinkListM2
{
    TexListNode24M2* m_pMem00;   // +0x00
    s32 m_nAlloc08;              // +0x08
    u16 m_wHead0C;               // +0x0C
    u16 m_wTail0E;               // +0x0E
    u16 m_wFirstFree10;          // +0x10
    u16 m_wElemCount12;          // +0x12
    u16 m_wNumAlloc14;           // +0x14
    u16 m_wPad16;
};

struct Pair16M2
{
    u64 m_nKey;
    u64 m_nVal;
};

struct StrEntry32M2
{
    const char* m_pStr00;        // +0x00
    u64 m_Pad08[2];
    u64 m_nLen18;                // +0x18
};
static_assert(sizeof(StrEntry32M2) == 0x20, "StrEntry32M2 size");

struct StrVecM2
{
    StrEntry32M2* m_pData00;     // +0x00
    u64 m_Pad08[2];
    s32 m_nCount18;              // +0x18
};

struct RSONErrCtxM2
{
    const char* m_pCur00;        // +0x00
    u8 m_Pad08[0x38];
    u32 m_nFlags40;              // +0x40
    u8 m_Pad44[0x1C];
    u32 m_nErrCount60;           // +0x60
    u32 m_nHasErr64;             // +0x64
};

struct RSONParserM2
{
    u64 m_Pad00[2];
    RSONErrCtxM2* m_pCtx10;      // +0x10
};

struct RSONWarnCtxM2
{
    const char* m_pName00;       // +0x00
    const char* m_pBuf08;        // +0x08
    u64 m_Pad10;
    s32 m_nIdx18;                // +0x18
    s32 m_nCount1C;              // +0x1C
};

struct RSONPrintNodeM2
{
    const char* m_pKey00;        // +0x00
    u8 m_Val08[0x10];            // +0x08
    RSONPrintNodeM2* m_pNext18;  // +0x18
};

struct QueryTrackerM2
{
    u8 m_Pad00[0x118];
    void* m_pQueries118[2][64];  // +0x118 (2*64*8 = 0x400 -> +0x518)
    void* m_pUserData518[2][64]; // +0x518 (2*64*8 = 0x400 -> +0x918)
    u32 m_nCount918[2];          // +0x918
};

struct OcclQueryNodeM2
{
    void* m_pQuery00[4];         // +0x00..+0x1F
    u32 m_nResult20;             // +0x20
    u32 m_nPad24;
    s32 m_nCurIdx28;             // +0x28
    u8 m_bPending2C[4];          // +0x2C..+0x2F
    OcclQueryNodeM2* m_pPrev30;  // +0x30
    OcclQueryNodeM2* m_pNext38;  // +0x38
};

struct ParamTableEntry6M2
{
    u16 m_wSym00;                // +0x00
    u16 m_w02;                   // +0x02
    u8  m_nType04;               // +0x04
    u8  m_n05;
};
static_assert(sizeof(ParamTableEntry6M2) == 6, "ParamTableEntry6M2 size");

struct ParamTableM2
{
    ParamTableEntry6M2* m_pEntries00; // +0x00
    u8 m_Pad08[0x10];
    u16 m_wCount18;                   // +0x18
};

struct ShaderStateResM2
{
    u8 m_Pad00[9];
    u8 m_nCount09;               // +0x09
    u8 m_bFlag0A;                // +0x0A
    u8 m_bFlag0B;                // +0x0B
    u8 m_bFlag0C;                // +0x0C
    u8 m_Pad0D[2];
    u8 m_bFlag0F;                // +0x0F
    u8* m_pArr10;                // +0x10 (stride 0x10)
};

struct DebugDrawEntry112M2
{
    u8 m_Data00[0x10];           // +0x00
    __m128 m_Mat10[4];           // +0x10..+0x4F
    void* m_p50;                 // +0x50
    Vector m_v58;                // +0x58..+0x63
    u32 m_n64;                   // +0x64
    u8 m_Pad68[8];
};
static_assert(sizeof(DebugDrawEntry112M2) == 0x70, "DebugDrawEntry112M2 size");

struct DebugDrawMgrM2
{
    u8 m_Pad00[0x240];
    DebugDrawEntry112M2 m_Entries[1024]; // +0x240
    u8 m_Pad1C240[0x7F8];
    u32 m_nCount1CA38;           // +0x1CA38
};

struct WinRectM2
{
    s32 left, top, right, bottom;
};

struct StreamSlot64ExtM2
{
    u8 m_Pad00[0x0C];
    u32 m_nFileHandle0C;         // +0x0C
    u8 m_Pad10[0x2E];
    u8 m_bOpen3E;                // +0x3E
    u8 m_State3F;                // +0x3F
};
static_assert(sizeof(StreamSlot64ExtM2) == 0x40, "StreamSlot64ExtM2 size");

struct StreamSlotsContainerM2
{
    u8 m_Pad00[0x4000];
    StreamSlot64ExtM2 m_Slots[256]; // +0x4000
};

struct LightSlot704M2
{
    void* m_pKey00;              // +0x00
    u8 m_Pad08[0x2B8];
};
static_assert(sizeof(LightSlot704M2) == 0x2C0, "LightSlot704M2 size");

extern "C"
{
    extern u8 g_bTexBindEnabled_M2;
    extern u64 g_VertexFmtTable_M2[256];
    extern void* g_pVTableCTexture_M2;
    extern u32* g_pHashBucketVals_M2;
    extern u32 g_nHashMask_M2;
    extern s32* g_pHashIndexArr_M2;
    extern RHashEntry32M2 g_HashEntries_M2[4096];
    extern u32 g_nMatRegCount_M2;
    extern u32 g_nMatRegCap_M2;
    extern u32 g_nMatRegMask_M2;
    extern s32* g_pMatRegHash_M2;
    extern u32* g_pMatRegKeys_M2;
    extern u32 g_nMatRegFreeHead_M2;
    extern u32 g_nMatRegHighWater_M2;
    extern u32 g_nMatRegLastSlot_M2;
    extern u32 g_nMatRegLastIdx_M2;
    extern u64 g_nActiveLightMask_M2;
    extern LightSlot704M2 g_LightSlots_M2[64];
    extern void* g_RenderTargets2_M2[2];
    extern void* g_pRenderTargets2Pad_M2[2];
    extern void* g_pRenderTargetCur_M2;
    extern u8 g_ShaderCapsB8Obj_M2[8];
    extern void* g_pFallbackShader_M2;
    extern CallbackLinkListM2 g_CbLinkList_M2;
    extern u32 g_nLightLimitCur_M2;
    extern u32 g_nLightLimitMax_M2;
    extern u32 g_nClearFlags_M2;
    extern u32 g_nTexPurgeCounter_M2;
    extern u32 g_nMatSysThreadedMode_M2;
    extern u32 g_nMatSysFlushFlag_M2;
    extern ID3D11DeviceQueryM2* g_pD3D11DeviceQ_M2;
    extern u8 g_bRSONWarnEnabled_M2;
    extern QueryTrackerM2 g_QueryTracker_M2;
    extern u32 g_nCurQueryRing_M2;
    extern void* g_pShaderListTable_M2[32];
    extern StreamSlotsContainerM2 g_StreamSlotsCont_M2;
    extern u8 g_StreamFreeCS_M2[40];
    extern u8 g_StreamFreePool_M2[32];
    extern u32 g_nParamMissCount_M2;
    extern u8 g_ParamCompatMatrix_M2[12][10];
    extern u32 g_nRasterStateCount_M2;
    extern void* g_pActiveRTV_M2;
    extern void* g_pActiveDSV_M2;
    extern void* g_pBackBufferRTV_M2;
    extern u8* g_pShaderStateFlags_M2;
    extern f32 g_ClearColorVec_M2[4];
    extern u8* g_pDebugDrawCVar_M2;
    extern DebugDrawMgrM2* g_pDebugDrawMgr_M2;
    extern void* g_pSwapWindowHwnd_M2;
    extern u8 g_bForceFullscreen_M2;
    extern u32 g_nOverrideW_M2;
    extern u32 g_nOverrideH_M2;
    extern u32 g_nBackBufW_M2;
    extern u32 g_nBackBufH_M2;
    extern u8 g_AspectTargetObj_M2[8];
    extern s32 (*g_pfnGetClientRect_M2)(void* hWnd, WinRectM2* pRect);
    extern IColorModSrcM2* g_pColorModSrc_M2;
    extern alignas(16) f32 g_WhiteColor4_M2[4];
    extern s32 g_nRingCurIdx_M2;
    extern u32 g_nRingResetZero_M2;

    extern void Shader_InitTextureParam_M2(void* pParams, s32 nParam, u32 nFlags, bool bFlag, u64 nUnused);
    extern void Tex_BindSlot_M2(s32 nStage, u16 wHandle);
    extern void VectorVectors_M2(const Vector* pFwd, Vector* pRight, Vector* pUp);
    extern void Dtor_ConCmd_M2(void* pThis);
    extern void Dtor_Obj100_M2(void* pThis);
    extern void Dtor_Obj290_M2(void* pThis);
    extern void Dtor_WStrCvt_M2(void* pThis);
    extern void Edge_SetState_M2(u32 nFlags, u8 nFmt, ShaderPassStateOutM2* pOut);
    extern void Shader_SyncLights_M2();
    extern void Shader_UploadLights_M2(void* pDst, void* pSrc, u32 nCount);
    extern u16 CbList_AllocNode_M2(CallbackLinkListM2* pList);
    extern void ShaderAPI_CopyTex_Ext_M2(u16 hDst, u16 hSrc);
    extern void Tex_ReleaseByHandle_M2(s16 hTex, bool bFlag);
    extern u64* Print_GetOptions_M2();
    extern s32 Print_VsnprintfCommon_M2(u64 nOpts, char* pBuf, u64 nMax, const char* pFmt, void* pLoc, va_list args);
    extern void MatSys_FlushCmdQueue_M2();
    extern void MatSys_PreReset_M2();
    extern void MatSys_PostReset_M2(bool bFlag, void* pArg);
    extern void* OcclQuery_AllocSlot_M2();
    extern const char* RSON_FormatLineCol_M2(const char* pName, const char* pBuf, u32 nLen);
    extern const char* RSON_FormatMsg_M2(const char* pFmt, ...);
    extern void Warning_M2(s32 nLevel, const char* pFmt, ...);
    extern void ShaderSys_Lock_M2(void* pLock, s32 nIdx, u32 nFlags, bool bFlag);
    extern void ShaderSys_Unlock_M2(void* pLock);
    extern void RSON_PrintStr_M2(const char* pFmt, ...);
    extern void RSON_PrintValue_M2(void* pVal, s32 nDepth);
    extern void Stream_WaitSlot_M2(u32 nSlot);
    extern void FS_CloseAsyncFile_M2(u32 hFile);
    extern void RFixedArray_FreeSlot_M2(void* pPool, u32 nSlot);
    extern u16 SymTable_Find_M2(const char* pName);
    extern void* ShaderDevice_CreateRaster_M2(u16 wKey);
    extern s32 V_stricmp_Shader_M2(const char* a, const char* b);
    extern void V_strncpy_Shader_M2(char* dst, const char* src, u64 n);
    extern char* V_strncat_Shader_M2(char* dst, const char* src, u64 n);
    extern void* ShaderSys_FindByName_M2(const char* pName);
    extern void* ShaderSys_LoadByName_M2(const char* pName, s32 nUnused1, s32 nUnused2, u32 nFlags, u64 nZero);
    extern void ColorMod_Submit_M2(const f32* pColor);
    extern void Shader_UploadLightBlock_M2(void* pDst, u32 nCount);
}

// ============================================================================
// Batch 7 confirmed exact matches (5 functions, 550 bytes)
// ============================================================================

// @decomp va=0x14041c350 symbol=Bik_BindState_M2 status=cleaned name=Bik::CShader::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void Bik_BindState_M2(void* pThis, u8* __restrict pParams, ShaderBindOutM2* __restrict pOut)
{
    (void)pThis;
    pOut->m_hTex78[0] = (*(ITextureDimsM2**)(pParams + 0x48))->GetHandle(*(s32*)(pParams + 0x18));
    pOut->m_hTex78[1] = (*(ITextureDimsM2**)(pParams + 0x58))->GetHandle(*(s32*)(pParams + 0x18));
    pOut->m_hTex78[2] = (*(ITextureDimsM2**)(pParams + 0x60))->GetHandle(*(s32*)(pParams + 0x18));
    pOut->m_hTex78[3] = (*(ITextureDimsM2**)(pParams + 0x50))->GetHandle(*(s32*)(pParams + 0x18));
}

// @decomp va=0x14042ffb0 symbol=AngleNormalize_M2 status=cleaned name=AngleNormalize subsys=rendering
extern "C" DECOMP_NOINLINE f32 AngleNormalize_M2(f32 flAngle)
{
    flAngle = fmodf_M2(flAngle, 360.0f);
    if (flAngle > 180.0f)
        flAngle += -360.0f;
    else if (flAngle < -180.0f)
        flAngle += 360.0f;
    return flAngle;
}

// @decomp va=0x1403f8990 symbol=DebugDraw_AddEntry_M2 status=cleaned name=DebugDraw_AddEntry subsys=rendering
extern "C" DECOMP_NOINLINE void DebugDraw_AddEntry_M2(const __m128* pMat, u32 nFlags, const u32* pPos, void* pTag, const void* pExtra, u32 nExtraSize)
{
    if (*(s32*)(g_pDebugDrawCVar_M2 + 0x6C) == 0)
        return;
    const f32* pf = (const f32*)pMat;
    if (pf[8] < 0.005f && pf[10] < 0.005f)
        return;
    DebugDrawMgrM2* pMgr = g_pDebugDrawMgr_M2;
    DebugDrawEntry112M2* pEntry = &pMgr->m_Entries[pMgr->m_nCount1CA38];
    pEntry->m_n64 = nFlags;
    struct alignas(16) Mat64M2 { __m128 r[4]; };
    *(Mat64M2*)pEntry->m_Mat10 = *(const Mat64M2*)pMat;
    *(u32*)&pEntry->m_v58.x = pPos[0];
    *(u32*)&pEntry->m_v58.y = pPos[1];
    *(u32*)&pEntry->m_v58.z = pPos[2];
    pEntry->m_p50 = pTag;
    memcpy(pEntry, pExtra, nExtraSize);
    pMgr->m_nCount1CA38++;
}

// @decomp va=0x1404117c0 symbol=Tex_ReleaseArray_M2 status=cleaned name=Tex_ReleaseArray subsys=rendering
extern "C" DECOMP_NOINLINE void Tex_ReleaseArray_M2(const s16* pHandles, u32 nCount)
{
    g_nTexPurgeCounter_M2++;
    for (u64 i = 0; i < nCount; ++i)
    {
        s16 h = pHandles[i];
        if ((s32)h >= (s32)g_nTexHandleBase_M2 + 0x2A)
            Tex_ReleaseByHandle_M2(h, true);
    }
}

// @decomp va=0x1403d4b80 symbol=CMatRenderContext_EndQuery_M2 status=cleaned name=CMatRenderContext::vfunc_122 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_EndQuery_M2(void* pThis, void* pUserData)
{
    (void)pThis;
    u32 nRing = g_nCurQueryRing_M2;
    u32 nIdx = g_QueryTracker_M2.m_nCount918[nRing];
    g_pD3D11Context_M2->End(g_QueryTracker_M2.m_pQueries118[nRing][nIdx]);
    g_QueryTracker_M2.m_pUserData518[g_nCurQueryRing_M2][nIdx] = pUserData;
    g_QueryTracker_M2.m_nCount918[*(volatile u32*)&g_nCurQueryRing_M2]++;
}

// ============================================================================
// Batch 8: /fp:precise mathlib & rendering sv=0 cluster (33 functions)
// ============================================================================

struct FrameTimeRingM2
{
    f64 m_dRing[512];
    f64 m_dLast;
};

struct RayTraceDataM2
{
    Vector m_vStart00;           // +0x00
    Vector m_vDelta0C;           // +0x0C
    f32    m_flFrac18;           // +0x18
    u32    m_nPad1C[3];          // +0x1C..+0x27
    s32    m_nHitA28;            // +0x28
    s32    m_nHitB2C;            // +0x2C
};

struct WorldMatEntry24M2
{
    u64   m_q00;
    u64   m_q08;
    void* m_pMaterial10;         // +0x10
};
static_assert(sizeof(WorldMatEntry24M2) == 0x18, "WorldMatEntry24M2 size");

struct WorldDataM2
{
    u8 m_Pad00[0x78];
    WorldMatEntry24M2* m_pMats78; // +0x78
};

struct alignas(16) DOFStateInM2
{
    __m128 m_v00;                // +0x00
    f32 m_f10, m_f14, m_f18, m_f1C;
};

struct LightAxisInM2
{
    Vector m_vAxisA;             // +0x00
    u32 m_Pad0C;
    Vector m_vAxisB;             // +0x10
};

static const alignas(16) u64 kAbsDblMask_M2[2] = { 0x7FFFFFFFFFFFFFFFULL, 0x7FFFFFFFFFFFFFFFULL };

extern "C"
{
    extern FrameTimeRingM2 g_FrameTimeRing_M2;
    extern f32 g_flSmoothRateA_M2;
    extern f32 g_flSmoothRateB_M2;
    extern f32 g_flTargetRateA_M2;
    extern f32 g_flTargetRateB_M2;
    extern f32 g_BiasExpTable_M2[42];
    extern alignas(16) f32 g_SIMDMaskW_M2[4];
    extern alignas(16) f32 g_SIMDQuatOne_M2[4];
    extern alignas(16) u32 g_SIMDQuatSign_M2[4];
    extern alignas(16) f32 g_SIMDQuatThree_M2[4];
    extern alignas(16) f32 g_SIMDQuatZero_M2[4];
    extern alignas(16) f32 g_SIMDQuatHalf_M2[4];
    extern WorldDataM2* g_pWorldData_M2;
    extern Vector g_vCrosshairOrigin_M2;
    extern Vector g_vCrosshairDir_M2;
    extern f32 g_flDOFPrevA_M2;
    extern f32 g_flDOFPrevB_M2;
    extern __m128 g_vDOFCur0_M2;
    extern __m128 g_vDOFCur1_M2;
    extern __m128 g_vDOFPrev0_M2;
    extern __m128 g_vDOFPrev1_M2;
    extern u8 g_bDOFOverrideA_M2;
    extern u8 g_bDOFOverrideB_M2;
    extern f32 g_flDOFFarA0_M2;
    extern f32 g_flDOFFarA1_M2;
    extern f32 g_flDOFFarB0_M2;
    extern f32 g_flDOFFarB1_M2;
    extern volatile u32 g_nDOFTimerA_M2;
    extern volatile u32 g_nDOFTimerB_M2;
    extern f32 g_flPerpMinLen_M2;
    extern u32 g_nLightBatchMax33_M2;

    extern f32 powf_M2(f32 x, f32 y);
    extern f32 floorf_M2(f32 x);
    extern void TraceWorldRay_M2(s32 nZero, f32 flZero, f32 flOne, RayTraceDataM2* pTrace);
    extern void MatrixCopyTranspose_M2(const Matrix3x4M2* pIn, Matrix3x4M2* pOut);
}

// B8-15. 0x14042f970 (183B)
// @decomp va=0x14042f970 symbol=CalcLineParam_Impl_M2 status=cleaned name=CalcLineParam_Impl subsys=rendering
extern "C" DECOMP_NOINLINE f32 CalcLineParam_Impl_M2(const Vector* pPt, const Vector* pA, const Vector* pB, Vector* pDir)
{
    f32 dx = pB->x - pA->x;
    pDir->x = dx;
    f32 dy = pB->y - pA->y;
    pDir->y = dy;
    f32 dz = pB->z - pA->z;
    pDir->z = dz;
    f32 flLenSq = dy * dy + dx * dx + dz * dz;
    if (flLenSq < 1e-5f)
        return 0.0f;
    f32 flDotP = dy * pPt->y + dx * pPt->x + dz * pPt->z;
    f32 flDotA = dy * pA->y + dx * pA->x + dz * pA->z;
    return (flDotP - flDotA) / flLenSq;
}

// B8-19. 0x14042fe50 (220B)
// @decomp va=0x14042fe50 symbol=ApproachAngle_M2 status=cleaned name=ApproachAngle subsys=rendering
extern "C" DECOMP_NOINLINE f32 ApproachAngle_M2(f32 target, f32 value, f32 speed)
{
    target = (target / 360.0f - floorf_M2(target / 360.0f)) * 360.0f;
    value = (value / 360.0f - floorf_M2(value / 360.0f)) * 360.0f;
    f32 delta = target - value;
    if (speed < 0.0f)
        speed = -speed;
    if (delta < -180.0f)
        delta += 360.0f;
    else if (delta > 180.0f)
        delta += -360.0f;
    if (delta > speed)
        return value + speed;
    if (delta < -speed)
        return value - speed;
    return target;
}

// ============================================================================
// Batch 9: High-yield sv=0..2 rendering functions (45 candidates)
// ============================================================================

struct ID3D11ContextFullM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void VSSetConstantBuffers(u32 nStart, u32 nNum, void* const* ppBufs) = 0;              // +0x38 (7)
    virtual void PSSetShaderResources(u32 nStart, u32 nNum, void* const* ppSRVs) = 0;              // +0x40 (8)
    virtual void PSSetShader(void* pPS, void* const* ppCls, u32 nCls) = 0;                         // +0x48 (9)
    virtual void PSSetSamplers(u32 nStart, u32 nNum, void* const* ppSamplers) = 0;                 // +0x50 (10)
    virtual void VSSetShader(void* pVS, void* const* ppCls, u32 nCls) = 0;                         // +0x58 (11)
    virtual void V0C() = 0;
    virtual void Draw(u32 nVertCount, u32 nStartVert) = 0;                                         // +0x68 (13)
    virtual s32  Map(void* pRes, u32 nSub, u32 nType, u32 nFlags, D3D11MappedM2* pMap) = 0;        // +0x70 (14)
    virtual void Unmap(void* pRes, u32 nSub) = 0;                                                  // +0x78 (15)
    virtual void PSSetConstantBuffers(u32 nStart, u32 nNum, void* const* ppBufs) = 0;              // +0x80 (16)
    virtual void IASetInputLayout(void* pLayout) = 0;                                              // +0x88 (17)
    virtual void IASetVertexBuffers(u32 nStart, u32 nNum, void* const* ppVBs, const u32* pS, const u32* pO) = 0; // +0x90 (18)
    virtual void IASetIndexBuffer(void* pIB, u32 nFmt, u32 nOff) = 0;                              // +0x98 (19)
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void IASetPrimitiveTopology(u32 nTopo) = 0;                                            // +0xC0 (24)
    virtual void VSSetShaderResources(u32 nStart, u32 nNum, void* const* ppSRVs) = 0;              // +0xC8 (25)
    virtual void VSSetSamplers(u32 nStart, u32 nNum, void* const* ppSamplers) = 0;                 // +0xD0 (26)
    virtual void V1B() = 0; virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0;
    virtual void GSSetShaderResources(u32 nStart, u32 nNum, void* const* ppSRVs) = 0;              // +0xF8 (31)
    virtual void GSSetSamplers(u32 nStart, u32 nNum, void* const* ppSamplers) = 0;                 // +0x100 (32)
    virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0; virtual void V24() = 0;
    virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0; virtual void V28() = 0;
    virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0; virtual void V2C() = 0;
    virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0; virtual void V30() = 0;
    virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0;
    virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0;
    virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0;
    virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0; virtual void V40() = 0;
    virtual void V41() = 0; virtual void V42() = 0;
    virtual void CSSetShaderResources(u32 nStart, u32 nNum, void* const* ppSRVs) = 0;              // +0x218 (67)
    virtual void CSSetUnorderedAccessViews(u32 nStart, u32 nNum, void* const* ppUAVs, const u32* pCnt) = 0; // +0x220 (68)
    virtual void V45() = 0;
    virtual void CSSetConstantBuffers(u32 nStart, u32 nNum, void* const* ppBufs) = 0;              // +0x230 (70)
    virtual void V47() = 0; virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0;
    virtual void V4B() = 0; virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0;
    virtual void V4F() = 0; virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0;
    virtual void V53() = 0; virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0;
    virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0;
    virtual void V5B() = 0; virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0;
    virtual void V5F() = 0; virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0;
    virtual void V63() = 0; virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0;
    virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0;
    virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0;
    virtual void ClearState() = 0;                                                                 // +0x378 (111)
};

struct IRenderCtxFlush610M2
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
    virtual void VC0() = 0; virtual void VC1() = 0;
    virtual void FlushCommands() = 0; // +0x610 (194)
};

struct LinearAllocFnM2
{
    void* (*m_pfnAlloc)(LinearAllocFnM2*, u32, u32);
};

struct LinearArenaChunkM2
{
    LinearArenaChunkM2* m_pNext00; // +0x00
    u32 m_nCapacity08;             // +0x08
    u32 m_nUsed0C;                 // +0x0C
};

struct LinearArenaM2
{
    LinearAllocFnM2* m_pAlloc00;   // +0x00
    u32 m_nChunkSize08;            // +0x08
    u32 m_nPad0C;
    u64 m_qPad10;
    LinearArenaChunkM2* m_pCur18;  // +0x18
};

struct MemBasicInfo48M2
{
    u64 m_q00[4];
    u32 m_nState20; // +0x20
    u32 m_nProtect24; // +0x24
    u64 m_q28;
};
static_assert(sizeof(MemBasicInfo48M2) == 0x30, "MemBasicInfo48M2 size");

struct IndexedBufEntry24M2
{
    void* m_pVB00;
    void* m_pIB08;
    u64   m_q10;
};
static_assert(sizeof(IndexedBufEntry24M2) == 0x18, "IndexedBufEntry24M2 size");

struct IndexedBufTableM2
{
    u8 m_Pad00[0x130];
    IndexedBufEntry24M2 m_Entries[64]; // +0x130
};

struct ScratchBufContainerM2
{
    u8 m_Pad00[0x5791A0];
    void* m_pBufs[32];                 // +0x5791A0
    u8 m_Pad5792A0[0x579218 - 0x5792A0 + 0x100]; // not used directly
};

struct ScratchBindBlockM2
{
    u8 m_Pad00[0x5791A0];
    void* m_pBufs5791A0[15];           // +0x5791A0..+0x579217
    void* m_pSRVs579218[32];           // +0x579218 (0xAF243 * 8)
};

struct TexRefCntObjM2
{
    u8 m_Pad00[0x1C];
    volatile long m_nRefCount1C;       // +0x1C
    volatile long m_nBitMask20;        // +0x20
};

struct MatVarEntry6M2
{
    u16 m_w00;
    u16 m_wOffset02;
    u8  m_nType04;
    u8  m_n05;
};
static_assert(sizeof(MatVarEntry6M2) == 6, "MatVarEntry6M2 size");

struct MatVarOwnerM2
{
    MatVarEntry6M2* m_pEntries00;      // +0x00
    u8* m_pData08[4];                  // +0x08
};

struct ShaderPassParamM2
{
    u32 m_n00;
    u32 m_nVSCombo04;                  // +0x04
    u32 m_nPSCombo08;                  // +0x08
    u32 m_nPad0C;
    void* m_pCB10;                     // +0x10
    u8 m_Pad18[0x60];
    u16 m_hTex78[8];                   // +0x78
};

struct ShaderGroupEntry48M2
{
    u16 m_wVSHandle00;                 // +0x00
    u8  m_Pad02[0x2E];
};
static_assert(sizeof(ShaderGroupEntry48M2) == 0x30, "ShaderGroupEntry48M2 size");

struct ShaderPoolSlot32M2
{
    u16 m_w00;
    u16 m_wLayoutIdx02;                // +0x02
    u32 m_n04;
    void** m_pShaderObj08;             // +0x08
    u8  m_nFlags10;                    // +0x10
    u8  m_Pad11[0x0F];
};
static_assert(sizeof(ShaderPoolSlot32M2) == 0x20, "ShaderPoolSlot32M2 size");

struct ShaderPoolMetaM2
{
    s64 m_nMask : 27;
    s64 m_nShift : 5;
    s64 m_nRest : 32;
};

struct PostFXResourcesM2
{
    void* m_pObj00;                    // +0x00
    ICOMUnknownM2* m_pCom08[7];        // +0x08..+0x38
    u16 m_hTex40[5];                   // +0x40..+0x48
};

struct FrameSRV16M2 { void* p[2]; };
struct FrameSRV24M2 { void* p[3]; };

struct StartupInfo104M2
{
    u32 m_cb;
    u8 m_Pad04[0x64];
};
static_assert(sizeof(StartupInfo104M2) == 0x68, "StartupInfo104M2 size");

struct ProcInfo24M2
{
    void* hProcess;
    void* hThread;
    u32 dwProcessId;
    u32 dwThreadId;
};

struct CMatSysEndFrameObjM2
{
    u8 m_Pad00[0x9F4];
    u8 m_bFlag9F4;                     // +0x9F4
    u8 m_bFlag9F5;                     // +0x9F5
};

extern "C"
{
    extern ID3D11ContextFullM2* g_pD3D11CtxFull_M2;
    extern u32 g_nCmdQueueWrite_M2;
    extern u32 g_nCmdQueueRead_M2;
    extern volatile long long g_nCmdQueueAvail_M2;
    extern u8* g_pThreadSyncCVar_M2;
    extern u8 g_ThreadSyncMutex_M2[40];
    extern u32 g_nThreadSyncId_M2;
    extern void (*g_pfnLockCS_M2)(void*);
    extern void (*g_pfnUnlockCS_M2)(void*);
    extern u64 (*g_pfnVirtualQuery_M2)(const void*, MemBasicInfo48M2*, u64);
    extern u32 g_nCSUAVDirty_M2;
    extern void* g_pLightCBData_M2;
    extern void* g_pLightCBBuf_M2;
    extern void* g_pScratchBufs_M2[16];
    extern u32 g_nCurScratchIdx_M2;
    extern IndexedBufTableM2 g_IndexedBufTable_M2;
    extern u32 g_nCSStateDirty_M2;
    extern u8 g_bSwapMappedNoD3D_M2;
    extern u32 g_nSwapMapHandle_M2;
    extern void* g_pSwapStagingTex_M2;
    extern ICOMUnknownM2* g_pSwapStagingCom_M2;
    extern u32 g_nCurPrimTopo_M2;
    extern Matrix4x4M2 g_Mat4TlsScratch_M2[64];
    extern u8 g_AsyncIOLockA_M2[40];
    extern u8 g_AsyncIOTagA_M2[8];
    extern u32 g_nAsyncIOMainTid_M2;
    extern u8 g_bAsyncIOFlagA_M2;
    extern u32 (*g_pfnGetCurTid_M2)();
    extern u64 g_nAsyncIOPendingB_M2;
    extern u16 g_wAsyncIOReadB_M2;
    extern u16 g_wAsyncIOWriteB_M2;
    extern void* g_NullSRVsPS_M2[16];
    extern void* g_NullSamplersPS_M2[16];
    extern void* g_NullSRVsVS_M2[16];
    extern void* g_NullSamplersVS_M2[16];
    extern void* g_NullSRVsGS_M2[16];
    extern void* g_NullSamplersGS_M2[16];
    extern u32 g_nNullBindDirty_M2;
    extern u32 g_nTexSlotSystemActive_M2;
    extern u32 g_nFrameSRVIdx_M2;
    extern FrameSRV16M2 g_FrameSRVs16_M2[16];
    extern FrameSRV24M2 g_FrameSRVs24_M2[16];
    extern u32 g_nShaderPassFlags_M2;
    extern u32 g_nShaderPSComboGlobal_M2;
    extern void* g_pCurPixelShader_M2;
    extern u32 g_nEndFrameRingIdx_M2;
    extern u32 g_EndFrameRing_M2[64];
    extern u32 g_nEndFrameMetric_M2;
    extern u32 g_nEndFramePending_M2;
    extern u8* g_pEndFrameCVar_M2;
    extern ScratchBindBlockM2 g_ScratchBindBlock_M2;
    extern u32 g_nMapErrNullA_M2;
    extern u32 g_nMapErrFailA_M2;
    extern u32 g_nMapErrNullB_M2;
    extern u32 g_nMapErrFailB_M2;
    extern u8 g_bCrashHelperLaunched_M2;
    extern s32 (*g_pfnCreateProcessA_M2)(const char*, char*, void*, void*, s32, u32, void*, const char*, StartupInfo104M2*, ProcInfo24M2*);
    extern s32 (*g_pfnCloseHandle_M2)(void*);
    extern u16 g_wSwapTexA_M2;
    extern u16 g_wSwapTexB_M2;
    extern u16 g_wSwapTexC_M2;
    extern PostFXResourcesM2* g_pPostFXRes_M2;
    extern ICOMUnknownM2* g_pSwapCom0_M2;
    extern ICOMUnknownM2* g_pSwapCom1_M2;
    extern ICOMUnknownM2* g_pSwapCom2_M2;
    extern ICOMUnknownM2* g_pSwapCom3_M2;
    extern ICOMUnknownM2* g_pSwapCom4_M2;
    extern ICOMUnknownM2* g_pSwapCom5_M2;
    extern void* g_pSwapResetNull_M2;
    extern u16 g_wSwapBackTex_M2;
    extern s32 (*g_pfnQueryPerfCounter_M2)(u64*);
    extern s32 (*g_pfnQueryPerfFreq_M2)(s64*);
    extern s16 g_wShaderGroupIdx_M2;
    extern ShaderGroupEntry48M2 g_ShaderGroups_M2[512];
    extern ShaderPoolMetaM2 g_ShaderPoolMeta_M2;
    extern ShaderPoolSlot32M2** g_ppShaderPoolPages_M2;
    extern void* g_pActiveVS_M2;
    extern u8 g_bActiveVSLayout_M2;
    extern u64 g_nActiveVSInputFmt_M2;
    extern void* g_pDownsampleExtra_M2;
    extern void* g_pDownsampleSlot0_M2;
    extern u32 g_nDownsampleMax_M2;

    extern void ThreadSync_Wait_M2(u32 nId, u32 nZero, u64 nNeg1);
    extern void LightCB_Upload_M2(void* pDst, u64 nUnused, const void* pSrc);
    extern void LightCB_PostBind_M2(u16 wArg);
    extern void DispatchDrawCall14_M2(void* pVB, u64 nFmt, u32 nStride, void* pIB, u32 nZero, u32 nNeg1, u8 bFlag, void* pExtra, u32 nStart, u32 nCount, u32 nTwo, void* pNull, u32 nFour, void* pNull2);
    extern void ShaderAPI_CommitState_M2();
    extern bool AsyncIO_TryAcquire_M2(void* pLock);
    extern bool AsyncIO_AcquireSpin_M2(void* pTag, void* pLock, u64 nNeg1, u32 nZero);
    extern void AsyncIO_AcquireWait_M2(void* pTag, void* pLock, u64 nNeg1, u32 nZero, u64 nZero2, u8 bOne);
    extern void AsyncIO_PumpA_M2();
    extern void AsyncIO_PumpB_M2();
    extern void AsyncIO_Release_M2(void* pLock);
    extern void* Shader_AllocCB_M2(u32 nSize, u32 nZero, u32 nFlags);
    extern void Shader_AttachCB_M2(void* pDst, void* pCB);
    extern void Shader_SelectVS_M2(u32 nCombo);
    extern bool Shader_SelectPS_M2(u32 nZero, u32 nCombo, u32 nZero2);
    extern void Shader_BindTextures_M2(const u16* pHandles, u32 nCount);
    extern void EndFrame_SyncA_M2();
    extern void EndFrame_SyncB_M2();
    extern void EndFrame_SyncC_M2();
    extern void EndFrame_Finish_M2(void* pThis, u32 nZero);
    extern void TexMgr_CopyOrZeroSlot_Ext_M2(u16 wSlot, u16 wSrc);
    extern void Tex_ReleaseSingle_M2(u16 wHandle, bool bFlag);
    extern void PostFX_FreeObj00_M2(void* pObj);
    extern void ShaderDevice_ReleaseSwapTex_Ext_M2();
}

// B9-39. 0x1404414c0 (88B)
// @decomp va=0x1404414c0 symbol=AsyncIO_IsTimedOut_M2 status=cleaned name=AsyncIO_IsTimedOut subsys=rendering
extern "C" DECOMP_NOINLINE bool AsyncIO_IsTimedOut_M2(u64 nStart)
{
    u64 nNow;
    s64 nFreq;
    g_pfnQueryPerfCounter_M2(&nNow);
    g_pfnQueryPerfFreq_M2(&nFreq);
    s64 nDiff = (s64)(nNow - nStart);
    f64 dDiff = (f64)nDiff;
    if (nDiff < 0)
        dDiff += 18446744073709551616.0;
    return dDiff / (f64)nFreq > 0.003000000026077032;
}

// ============================================================================
// Batch 10: Size-optimized (/Os) D3D11, Shader & QueuedRenderContext cluster
// ============================================================================

struct CmdQueueRingM2
{
    u64 m_q00;
    u8* m_pBase08;
    u32 m_nWriteOff10;
};

struct QueuedRenderCtxM2
{
    u8 m_Pad00[0x100];
    void* m_pInnerCtx100;              // +0x100
    u32   m_nPad108;
    u32   m_nState10C;                 // +0x10C
};

struct TexUnloadObjM2
{
    u8  m_Pad00[0x14];
    u32 m_nFlags14;                    // +0x14
    u32 m_nState18;                    // +0x18
    u8  m_Pad1C[0x1C];
    u16 m_wHandle38;                   // +0x38
    u8  m_Pad3A[0x0E];
    void* m_pData48;                   // +0x48
};

struct Vec2I2FM2
{
    u8  m_Pad00[0x190];
    f32 m_f190;                        // +0x190
    f32 m_f194;                        // +0x194
    u8  m_Pad198[0x10];
    u32 m_n1A8;                        // +0x1A8
    u32 m_n1AC;                        // +0x1AC
};

struct QueryObj32M2
{
    u8  m_Pad00[0x20];
    u32 m_nResult20;                   // +0x20
};

struct alignas(16) Vec32M2 { __m128 a, b; };
struct alignas(16) Vec80M2 { __m128 r[5]; };

extern "C"
{
    extern CmdQueueRingM2* (*g_pfnCmdAllocInd_M2)(void*, u32, u32);
    extern void (*g_pfnCmdCommitInd_M2)(u32);
    extern u8 g_CmdTag_M2[8];
    void RenderCommand_1401B3280();
    void RenderCommand_1403FEA80();
    void FinishPendingRenderMapping_140405690();
    void ShutdownResources_140406BA0();
    extern u8 g_QueryGlobalCtx_M2[8];
    extern s32 g_nMatrixStackDepth_M2;
    extern u32 g_MatrixStackVals_M2[64];
    extern s32 g_nTexUnloadMode_M2;

    extern CmdQueueRingM2* CmdQueue_Alloc_M2(void* pTag, u32 nSize, u32 nAlignMask);
    extern void CmdQueue_Commit_M2(u32 nSize);
    extern void CmdQueue_FlushSync_M2();
    extern void* CmdQueue_AllocData_M2(u32 nSize, u32 nAlign);
    extern void* OcclQuery_CreateObj_M2();
}

#pragma optimize("s", on)

// ============================================================================
// Batch 10 confirmed exact matches (11 functions, 1,036 bytes) + 3 quick fixes
// ============================================================================

// B10-5. 0x1403f5ee0 (94B)
// @decomp va=0x1403f5ee0 symbol=Shader_BindLightCB_M2 status=cleaned name=Shader_BindLightCB subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_BindLightCB_M2(const void* pSrc, u64 nUnused1, u64 nUnused2, u64 nUnused3, u16 wArg)
{
    (void)nUnused1; (void)nUnused2; (void)nUnused3;
    LightCB_Upload_M2(g_pLightCBData_M2, nUnused1, pSrc);
    g_pD3D11CtxFull_M2->PSSetConstantBuffers(10, 1, &g_pLightCBBuf_M2);
    g_pD3D11CtxFull_M2->VSSetConstantBuffers(10, 1, &g_pLightCBBuf_M2);
    LightCB_PostBind_M2(wArg);
}

// B10-7. 0x1403fdbf0 (123B)
// @decomp va=0x1403fdbf0 symbol=ShaderAPI_ClearCSState_M2 status=cleaned name=ShaderAPI_ClearCSState subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_ClearCSState_M2()
{
    void* pSRVs[128];
    void* pCBs[16];
    memset(pSRVs, 0, sizeof(pSRVs));
    memset(pCBs, 0, sizeof(pCBs));
    g_pD3D11CtxFull_M2->CSSetShaderResources(0, 128, pSRVs);
    g_pD3D11CtxFull_M2->CSSetConstantBuffers(0, 16, pCBs);
    static_cast<volatile u32&>(g_nCSStateDirty_M2) = 0;
}

// B10-14. 0x1403f8a40 (36B)
// @decomp va=0x1403f8a40 symbol=ShaderObj_InitCB10_M2 status=cleaned name=ShaderObj_InitCB10 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderObj_InitCB10_M2(ShaderStateBlockD8M2* pObj)
{
    pObj->m_pConstBufD0 = Shader_AllocCB_M2(0x10, 0, 2);
}

// B10-15. 0x1403c66d0 (39B)
// @decomp va=0x1403c66d0 symbol=CMaterialSystem_AllocAndAttachCB_M2 status=cleaned name=CMaterialSystem::vfunc_179 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_AllocAndAttachCB_M2(void* pThis, void* pDst, u32 nSize)
{
    (void)pThis;
    Shader_AttachCB_M2(pDst, Shader_AllocCB_M2(nSize, 0, 2));
}

// B10-17. 0x14041d5d0 (124B)
// @decomp va=0x14041d5d0 symbol=DebugDrawEnvmapMask_DrawPass_M2 status=cleaned name=DebugDrawEnvmapMask::CShader::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 DebugDrawEnvmapMask_DrawPass_M2(void* pThis, void* pA, void* pB, ShaderPassParamM2* pParam)
{
    (void)pThis; (void)pA; (void)pB;
    u32 nFlags = g_nShaderPassFlags_M2;
    Shader_SelectVS_M2((((pParam->m_nVSCombo04 + (((nFlags >> 2) & 1) * 8)) * 2) + (nFlags & 1)) * 6);
    if (Shader_SelectPS_M2(0, pParam->m_nPSCombo08 & 1, 0))
    {
        g_pD3D11CtxFull_M2->PSSetShader(g_pCurPixelShader_M2, 0, 0);
    }
    g_pD3D11CtxFull_M2->VSSetConstantBuffers(0, 1, &pParam->m_pCB10);
    return pParam->m_nPSCombo08;
}

// B10-18. 0x14041d960 (136B)
// @decomp va=0x14041d960 symbol=DecalModulate_DrawPass_M2 status=cleaned name=DecalModulate::CShader::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 DecalModulate_DrawPass_M2(void* pThis, void* pA, void* pB, ShaderPassParamM2* pParam)
{
    (void)pThis; (void)pA; (void)pB;
    u32 nFlags = g_nShaderPassFlags_M2;
    Shader_SelectVS_M2(pParam->m_nVSCombo04 + (((nFlags & 1) + (((nFlags >> 2) & 1) * 2)) * 4));
    if (Shader_SelectPS_M2(0, g_nShaderPSComboGlobal_M2, 0))
    {
        g_pD3D11CtxFull_M2->PSSetShader(g_pCurPixelShader_M2, 0, 0);
    }
    g_pD3D11CtxFull_M2->PSSetConstantBuffers(0, 1, &pParam->m_pCB10);
    Shader_BindTextures_M2(pParam->m_hTex78, 1);
    return pParam->m_nPSCombo08;
}

// B10-19. 0x1404217c0 (138B)
// @decomp va=0x1404217c0 symbol=Modulate_DrawPass_M2 status=cleaned name=Modulate::CShader::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Modulate_DrawPass_M2(void* pThis, void* pA, void* pB, ShaderPassParamM2* pParam)
{
    (void)pThis; (void)pA; (void)pB;
    u32 nFlags = g_nShaderPassFlags_M2;
    Shader_SelectVS_M2((((pParam->m_nVSCombo04 + (((nFlags >> 2) & 1) * 8)) * 2) + (nFlags & 1)) * 6);
    if (Shader_SelectPS_M2(0, g_nShaderPSComboGlobal_M2, 0))
    {
        g_pD3D11CtxFull_M2->PSSetShader(g_pCurPixelShader_M2, 0, 0);
    }
    g_pD3D11CtxFull_M2->VSSetConstantBuffers(0, 1, &pParam->m_pCB10);
    Shader_BindTextures_M2(pParam->m_hTex78, 1);
    return pParam->m_nPSCombo08;
}

// B10-20. 0x14041c610 (159B)
// @decomp va=0x14041c610 symbol=Black_DrawPass_M2 status=cleaned name=Black::CShader::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Black_DrawPass_M2(void* pThis, void* pA, void* pB, ShaderPassParamM2* pParam)
{
    (void)pThis; (void)pA; (void)pB;
    u32 nFlags = g_nShaderPassFlags_M2;
    Shader_SelectVS_M2((((pParam->m_nVSCombo04 + (((nFlags >> 2) & 1) * 8)) * 2) + (nFlags & 1)) * 6);
    if (Shader_SelectPS_M2(0, g_nShaderPSComboGlobal_M2, 0))
    {
        g_pD3D11CtxFull_M2->PSSetShader(g_pCurPixelShader_M2, 0, 0);
    }
    g_pD3D11CtxFull_M2->VSSetConstantBuffers(0, 1, &pParam->m_pCB10);
    g_pD3D11CtxFull_M2->PSSetConstantBuffers(0, 1, &pParam->m_pCB10);
    return pParam->m_nPSCombo08;
}

// B10-27. 0x1403f8bc0 (61B)
// @decomp va=0x1403f8bc0 symbol=CmdQueue_EnqueueZeroArgA_M2 status=cleaned name=CmdQueue_EnqueueZeroArgA subsys=rendering
extern "C" DECOMP_NOINLINE void CmdQueue_EnqueueZeroArgA_M2()
{
    CmdQueueRingM2* pRing = g_pfnCmdAllocInd_M2(g_CmdTag_M2, 8, 7);
    *(void**)(pRing->m_pBase08 + pRing->m_nWriteOff10) = reinterpret_cast<void*>(&RenderCommand_1401B3280);
    g_pfnCmdCommitInd_M2(8);
}

// B10-28. 0x1403fec00 (61B)
// @decomp va=0x1403fec00 symbol=CmdQueue_EnqueueZeroArgB_M2 status=cleaned name=CmdQueue_EnqueueZeroArgB subsys=rendering
extern "C" DECOMP_NOINLINE void CmdQueue_EnqueueZeroArgB_M2()
{
    CmdQueueRingM2* pRing = g_pfnCmdAllocInd_M2(g_CmdTag_M2, 8, 7);
    *(void**)(pRing->m_pBase08 + pRing->m_nWriteOff10) = reinterpret_cast<void*>(&RenderCommand_1403FEA80);
    g_pfnCmdCommitInd_M2(8);
}

// B10-29. 0x1403cfe20 (65B)
// @decomp va=0x1403cfe20 symbol=CMatQueuedRenderContext_SyncFlush_M2 status=cleaned name=CMatQueuedRenderContext::vfunc_134 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_SyncFlush_M2()
{
    CmdQueueRingM2* pRing = g_pfnCmdAllocInd_M2(g_CmdTag_M2, 8, 7);
    *(void**)(pRing->m_pBase08 + pRing->m_nWriteOff10) = reinterpret_cast<void*>(&FinishPendingRenderMapping_140405690);
    g_pfnCmdCommitInd_M2(8);
    CmdQueue_FlushSync_M2();
}

#pragma optimize("", on)

// ============================================================================
// Batch 11: CShader vfuncs, small rendering/materialsystem funcs, & /Os cluster
// ============================================================================

struct IShaderTexParamM2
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
    virtual u16  GetHandle(s32 nFrame) = 0; // +0x158 (43)
};

struct IShaderCapsB11M2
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
    virtual bool IsModeEnabled() = 0; // +0x168 (45)
};

struct IMatSysFindTexB11M2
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
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0;
    virtual IShaderTexParamM2* FindTexture(const char* pName, bool bFlag) = 0; // +0x378 (111)
};

struct IRefObjAddRefM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0;
    virtual void AddRef() = 0; // +0x98 (19)
};

struct IFacetInnerM2
{
    virtual void Delete(u32 nFlags) = 0; // +0x00
    virtual void V01() = 0;
    virtual IFacetInnerM2* DecRef() = 0; // +0x10
};

struct ID3D11CopySubM2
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
    virtual void UpdateSubresource(void* pRes, u32 nSub, void* pBox, const void* pSrc, u32 nRowPitch, u32 nDepthPitch) = 0; // +0x180 (48)
};

struct IDXGISwapChainFullM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0;
    virtual s32 SetFullscreenState(s32 bFullscreen, void* pTarget) = 0; // +0x50 (10)
};

struct IDXGIOutputB11M2
{
    virtual void V00() = 0; virtual void V01() = 0;
    virtual u32 Release() = 0;                         // +0x10 (2)
    virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual s32 GetDesc(void* pDesc) = 0;              // +0x38 (7)
};

struct IDXGIAdapterB11M2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual s32 EnumOutputs(u32 nOutput, IDXGIOutputB11M2** ppOut) = 0; // +0x38 (7)
};

struct ICmdLineB11M2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual s32 FindParm(const char* pName) = 0; // +0x58 (11)
};

struct IMatSysConfigB11M2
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
    virtual u8* GetConfig() = 0; // +0x180 (48)
};

struct Pair2FM2
{
    f32 x, y;
};

struct ShaderBind11OutM2
{
    u64   m_q00;
    u64   m_nFlags08;
    void* m_pCB10;
    u8    m_Pad18[0x60];
    u16   m_hTex78[8];
};

struct ShaderBind11PtrOutM2
{
    u64   m_q00;
    u64   m_nFlags08;
    void* m_pCB10;
    u8    m_Pad18[0x60];
    u16*  m_pExtra78;
};

struct TexSlot88M2
{
    u8    m_Pad00[0x10];
    u8    m_Data10[0x08];
    void* m_pSRV18;
    u8    m_Pad20[0x38];
};
static_assert(sizeof(TexSlot88M2) == 0x58, "TexSlot88M2 size");

struct TexSlot80CopyM2
{
    __m128 m_r[5];
};

struct Config60M2
{
    u32 v[15];
};
static_assert(sizeof(Config60M2) == 0x3C, "Config60M2 size");

struct ShaderTempBuf96M2
{
    u8 m_Buf[0x60];
    void Init(void* pArg, u32 nSize, bool bFlag);
    void Term();
};

struct RenderCtxStackEntry160M2
{
    void* m_pVal00;
    u8    m_Pad08[0x98];
};
static_assert(sizeof(RenderCtxStackEntry160M2) == 0xA0, "RenderCtxStackEntry160M2 size");

struct QueuedCtxStackM2
{
    u8 m_Pad00[0x58];
    RenderCtxStackEntry160M2* m_pBase58;
    u8 m_Pad60[0x10];
    s32 m_nDepth70;
};

struct RenderCtxStateD3C50M2
{
    u8  m_Pad00[0xD3C48];
    u16 m_wCacheD3C48;
    u8  m_PadD3C4A[6];
    u8  m_bFlagD3C50;
};

struct CBEntry32M2
{
    void* m_pBuf00;
    u8    m_Pad08[0x18];
};
static_assert(sizeof(CBEntry32M2) == 0x20, "CBEntry32M2 size");

struct MemRange104M2
{
    s64 m_pEnd00;
    u8  m_Pad08[0x10];
    s64 m_pStart18;
    u8  m_Pad20[0x48];
};
static_assert(sizeof(MemRange104M2) == 0x68, "MemRange104M2 size");

struct PoolAllocNodeM2
{
    u32 m_nOffset00;
    u32 m_nFlags04;
    PoolAllocNodeM2* m_pPrev08;
    PoolAllocNodeM2* m_pNext10;
};

struct PoolAllocSmallVtblM2
{
    void* m_pfnAlloc00;
    void (*m_pfnFree08)(void*, void*);
};

struct PoolAllocGlobalVtblM2
{
    void* (*m_pfnAlloc00)(void*, u64, u64);
    void (*m_pfnFree08)(void*, void*);
};

struct PoolAllocOwnerM2
{
    u8 m_Pad00[0x10];
    PoolAllocSmallVtblM2 m_Small10;
    u8 m_Pad20[0x40];
    PoolAllocNodeM2* m_pHead60;
};

struct ShaderClearEntry40M2
{
    u8   m_Pad00[0x18];
    u64* m_pData18;
    u8   m_Pad20[0x08];
};
static_assert(sizeof(ShaderClearEntry40M2) == 0x28, "ShaderClearEntry40M2 size");

struct ShaderClearRootM2
{
    u8 m_Pad00[0x30];
    ShaderClearEntry40M2* m_pArr30;
};

struct DXGIOutputDesc96M2
{
    u8  m_Pad00[0x40];
    s32 m_nLeft40;
    s32 m_nTop44;
    s32 m_nRight48;
    s32 m_nBottom4C;
    u8  m_Pad50[0x10];
};
static_assert(sizeof(DXGIOutputDesc96M2) == 0x60, "DXGIOutputDesc96M2 size");

struct AdapterDimsOutM2
{
    s32 m_nW00;
    s32 m_nH04;
    u64 m_q08;
    u32 m_n10;
};

struct RefractParamEntry6M2
{
    u16 m_w00;
    u16 m_wOff02;
    u8  m_nType04;
    u8  m_n05;
};
static_assert(sizeof(RefractParamEntry6M2) == 6, "RefractParamEntry6M2 size");

struct RefractMatDescM2
{
    RefractParamEntry6M2* m_pEntries00;
    u8* m_pData08;
};

extern "C"
{
    extern u8 g_ShaderCapsB11_M2[8];
    extern IMatSysFindTexB11M2* g_pMatSysFindTexB11_M2;
    extern s16 g_wTexSlotBase_M2;
    extern u16 g_wTexSlotOffset_M2;
    extern u16 g_wTexSlotCheck_M2;
    extern TexSlot88M2** g_ppTexSlotPagesB11_M2;
    extern u32 g_nTexSlotEnabled_M2;
    extern u16 g_wTSAAExtraTex_M2;
    extern u16 g_wRenderStateDirty_M2;
    extern u16 g_wRenderStateBits_M2;
    extern RenderCtxStateD3C50M2* g_pRenderCtxState_M2;
    extern CBEntry32M2 g_CBTable2048_M2[2048];
    extern u32 g_nMatrixStackDirty_M2;
    extern s32 g_nMatrixStackDepths_M2[8];
    extern s32 g_nMemRangeCurIdx_M2;
    extern MemRange104M2 g_MemRanges_M2[16];
    extern u8* g_pPipeStateA_M2;
    extern u8* g_pPipeStateB_M2;
    extern void* g_pDefaultMat_M2;
    extern u8 g_bBindMatCallback_M2;
    extern s32 g_DXGIFmtTable_M2[256];
    extern u8 g_nCbListCountA_M2;
    extern void* g_pCbListArrA_M2[64];
    extern u8 g_nCbListCountB_M2;
    extern void* g_pCbListArrB_M2[64];
    extern u16 g_wAlphaTestDirty_M2;
    extern u16 g_wAlphaTestState_M2;
    extern ID3D11CopySubM2* g_pD3D11CopySub_M2;
    extern PoolAllocGlobalVtblM2 g_PoolGlobalAlloc_M2;
    extern volatile long g_ThreadSlots32_M2[32];
    extern u8 g_bTimePeriodSet_M2;
    extern u32 (*g_pfnTimeBeginPeriod_M2)(u32);
    extern void (*g_pfnSleep_M2)(u32);
    extern u32 g_nPassMaxIdx_M2;
    extern u32 g_nPassCounter_M2;
    extern u32 g_nPassLastIdx_M2;
    extern u8 g_PassTable128_M2[256][128];
    extern ShaderClearRootM2* g_pShaderClearRoot_M2;
    extern IDXGISwapChainFullM2* g_pSwapChainFull_M2;
    extern void* g_pSwapChainHwnd_M2;
    extern s32 (*g_pfnIsIconic_M2)(void*);
    extern void (*g_pfnShowWindowB11_M2)(void*, s32);
    extern IMatSysConfigB11M2* g_pMatSysConfig_M2;
    extern u32 g_nRTWriteSeq_M2;
    extern u32 g_nRTReadSeq_M2;
    extern volatile long g_nRTWaitFlag_M2;
    extern u8 g_CmdHandlerA_M2[8];
    extern u8 g_CmdHandlerB_M2[8];
    extern u32 g_nRTFlagsD028_M2;
    extern u16 g_wRTFallbackTex_M2;
    extern s32 g_nShaderSysActive_M2;
    extern Config60M2 g_DeviceConfig60_M2;
    extern IDXGIAdapterB11M2* g_pDXGIAdapters_M2[16];
    extern u8 g_CmdLineObj_M2[8];
    extern u8 g_bCmdLineReady_M2;
    extern u8 g_bRefractCheckEnabled_M2;

    extern IShaderTexParamM2* Tex_FindByName_M2(const char* pName);
    extern IRefObjAddRefM2* Tex_FindRefByName_M2(const char* pName);
    extern void MatSys_CreateCBImpl_M2(u32 a, u32 b, u64 c, u64 d, u16 wFlag);
    extern void ShaderState_PopStack_Ext_M2(s32 nIdx);
    extern void ShaderSys_TempInit_M2(void* pBuf, void* pArg, u32 nSize, bool bFlag);
    extern void ShaderSys_TempTerm_M2(void* pBuf);
    extern void Pipe_ResetA_M2(u32 nZero);
    extern void Pipe_ResetB_M2();
    extern void Pipe_ResetC_M2();
    extern void MatBind_Notify_M2(void* pMat, u32 nSlot);
    extern void* FixedPool_AllocOrderImpl_M2(void* pPool, u32 nOrder);
    extern bool RT_WaitSpin_M2(void* pFn, u64 nZero, u64 nNeg1, u64 nZero2);
    extern void RT_WaitBlock_M2(void* pFn, u64 nZero, u64 nNeg1, u64 nZero2, u64 nZero3, u8 bOne);
    extern void ShaderAPI_FlushPre_M2(u32 nZero);
    extern void ShaderAPI_FlushPost_M2();
    extern void ShaderDevice_ApplyConfig60_M2(u8 bFlag, const Config60M2* pCfg);
    extern void Refract_FixupParam_M2(void* pMat, s32 nIdx);
    extern const char* Refract_GetStringParam_M2(void* pEntry, void* pData);
}

// ============================================================================
// Batch 11 confirmed exact matches (2 functions, 223 bytes)
// ============================================================================

#pragma optimize("s", on)

// B11-39. 0x1403df920 (65B)
// @decomp va=0x1403df920 symbol=CShaderSystem_FlushAndSync_M2 status=cleaned name=CShaderSystem::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE void CShaderSystem_FlushAndSync_M2()
{
    CmdQueueRingM2* pRing = g_pfnCmdAllocInd_M2(g_CmdTag_M2, 8, 7);
    *(void**)(pRing->m_pBase08 + pRing->m_nWriteOff10) = reinterpret_cast<void*>(&ShutdownResources_140406BA0);
    g_pfnCmdCommitInd_M2(8);
    CmdQueue_FlushSync_M2();
}

// B11-45. 0x140426f20 (158B)
// @decomp va=0x140426f20 symbol=Water_DrawPass_M2 status=cleaned name=Water::CShader::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Water_DrawPass_M2(void* pThis, void* pA, void* pB, ShaderPassParamM2* pParam)
{
    (void)pThis; (void)pA; (void)pB;
    const u16* pTex = *(const u16**)((u8*)pParam + 0x78);
    Shader_SelectVS_M2(pParam->m_nVSCombo04);
    if (Shader_SelectPS_M2(0, g_nShaderPSComboGlobal_M2, 0))
        g_pD3D11CtxFull_M2->PSSetShader(g_pCurPixelShader_M2, 0, 0);
    g_pD3D11CtxFull_M2->VSSetConstantBuffers(0, 1, &pParam->m_pCB10);
    g_pD3D11CtxFull_M2->PSSetConstantBuffers(0, 1, &pParam->m_pCB10);
    Shader_BindTextures_M2(pTex, 14);
    return pParam->m_nPSCombo08;
}

#pragma optimize("", on)

// ============================================================================
// Batch 12: Deleting dtors, RT_ExecCmd (r10/rbx/r9) cluster, & clean twins
// ============================================================================

struct RTExecQueueM2
{
    u64 m_q00;
    u8* m_pBase08;
    u32 m_nPad10;
    u32 m_nReadOff14;
};

struct Vec24M2
{
    u64 a, b, c;
};

struct Vec28M2
{
    u32 v[7];
};

struct RSONTokErrStateM2
{
    u8* m_pTok00;
    const char* m_pName08;
    const char* m_pBuf10;
    u64 m_Pad18;
    u32 m_nErrCount20;
};

struct ITexDimsDivM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0;
    virtual s32  GetDenom() = 0; // +0x28 (5)
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual s32  GetNumer() = 0; // +0x90 (18)
};

struct RefCountedStrHdrM2
{
    void (**m_pVtbl00)(void*, void*); // +0x00 (vfunc +8 = Free)
    volatile long m_nRef08;           // +0x08
    u32 m_nPad0C;
};
static_assert(sizeof(RefCountedStrHdrM2) == 0x10, "RefCountedStrHdrM2 size");

struct IRefFreeAllocM2
{
    void* m_p00;
    void (*m_pfnFree08)(void*, void*);
};

struct ID3D11ClearRTVM2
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
    virtual void V30() = 0; virtual void V31() = 0;
    virtual void ClearRenderTargetView(void* pRTV, const f32* pColor) = 0; // +0x190 (50)
};

struct TexSlot88FullM2
{
    u8    m_Pad00[0x38];
    void* m_pRTV38;
    u8    m_Pad40[0x08];
    u8    m_nFlag48;
    u8    m_Pad49[5];
    u16   m_wFlags4E;
    u8    m_Pad50[8];
};
static_assert(sizeof(TexSlot88FullM2) == 0x58, "TexSlot88FullM2 size");

struct IHWConfigCheckM2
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
    virtual void V24() = 0;
    virtual bool IsSupported128() = 0; // +0x128 (37)
    virtual void V26() = 0; virtual void V27() = 0;
    virtual s32  GetVal140(s32 nArg) = 0; // +0x140 (40)
};

struct UtlVecU32ArrM2
{
    u32* m_pData00;
    s64  m_nCap08;
    u64  m_Pad10;
    s32  m_nCount18;
    u32  m_nPad1C;
    u32* m_pDataCopy20;
};

struct Matrix4x4StackB12M2
{
    __m128 r[4];
};
static_assert(sizeof(Matrix4x4StackB12M2) == 0x40, "Matrix4x4StackB12M2 size");

extern "C"
{
    extern void* g_pVTableFacetSub_M2;
    extern u8 g_StreamStateCS_M2[40];
    extern u8 g_StreamStateArr_M2[256][64];
    extern ID3D11ClearRTVM2* g_pD3D11ClearRTV_M2;
    extern TexSlot88FullM2** g_ppTexSlotFullPages_M2;
    extern alignas(16) f32 g_ClearColorConst_M2[4];
    extern void* g_pErrorShaderTex_M2;
    extern alignas(16) __m128 g_MatIdentityRow3_M2;
    extern Matrix4x4StackB12M2 g_MatrixStacks_M2[8][16];
    extern u8 g_bConfigFlag10_M2;
    extern u8 g_HWConfigObj_M2[8];
    extern s32 g_nConfigResult_M2;
    extern u32 g_nCamDirtyFlags_M2;
    extern Vector g_vCamVec0_M2;
    extern Vector g_vCamVec1_M2;
    extern Vector g_vCamVec2_M2;
    extern f32 g_flCamParam_M2;
    extern s32 g_nMatSysMode99_M2;
    extern u32 g_nMatSysSyncFlag99_M2;

    extern void OpDeleteSized_M2(void* pMem, u64 nSize);
    extern void FacetSub_Dtor_M2(void* pSub);
    extern ITexDimsDivM2* Tex_GetDefaultDims_M2();
    extern ITexDimsDivM2* Tex_FindDimsByName_M2(const char* pName);
    extern s32 V_vsnprintf_Buf_M2(char* pBuf, u64 nMax, const char* pFmt, va_list args);
    extern void Tex_CopyHandlePair_M2(u16 hDst, u16 hSrc);
    extern void* Tex_FindExisting_M2(const char* pName);
    extern void* Tex_CreateOrLoad_M2(const char* pName, u64 a, u64 b, u32 nFlags, u64 nZero);
    extern void UtlVecU32_GrowB12_M2(UtlVecU32ArrM2* pVec, s32 nNum);
    extern void MatSys_PreReset99_M2();
    extern void MatSys_PostReset99_M2(u8 bFlag, void* pArg);
}

// ============================================================================
// Batch 13: Clean sv=0 rendering, materialsystem, shader & mathlib cluster
// ============================================================================

struct MatStackMgrB13M2
{
    u8 m_Pad00[0x574];
    u32 m_nDirtyFlags574;                    // +0x574
    s32 m_nDepth578[6];                      // +0x578 (6*4 = 0x18 -> +0x590)
    Matrix4x4StackB12M2 m_Stacks590[6][16];  // +0x590 (stack 3 = +0x1190)
};

struct ShaderEntry56M2
{
    u8  m_Pad00[0x38];
    u16 m_wId38;
    u8  m_Pad3A[0x0A];
    s32 m_nState44;
};

struct ShaderEntryListM2
{
    u8 m_Pad00[0x58];
    ShaderEntry56M2** m_ppEntries58;
    u16 m_wCount60;
};

struct MemRingState104M2
{
    u8* m_pCur00;
    u8* m_pEnd08;
    u64 m_Pad10;
    u8* m_pBase18;
    u8  m_Pad20[0x11];
    u8  m_bLocked31;
    u8  m_Pad32[0x0E];
    s64 m_nHighWater40;
    u8  m_Pad48[0x18];
    u64 m_nMinSize60;
};
static_assert(sizeof(MemRingState104M2) == 0x68, "MemRingState104M2 size");

struct OcclQueryLinkNodeM2
{
    u8 m_Pad00[0x30];
    OcclQueryLinkNodeM2* m_pPrev30;
    OcclQueryLinkNodeM2* m_pNext38;
};

struct OcclQueryListMgrM2
{
    OcclQueryLinkNodeM2* m_pHead00;
    OcclQueryLinkNodeM2* m_pTail08;
    u64 m_Pad10;
    u64 m_nCount18;
};

struct CTextureInitObjM2
{
    void* m_pVtbl00;                         // +0x00
    u16   m_w08;                             // +0x08
    u8    m_Pad0A[0x0A];
    u64   m_q14;                             // +0x14 (unaligned u64)
    volatile long m_nRef1C;                  // +0x1C
    volatile long m_nRef20;                  // +0x20
    s32   m_n24;                             // +0x24
    u32   m_n28;                             // +0x28
    u16   m_w2C;                             // +0x2C
    u16   m_wPad2E;
    u32   m_n30;                             // +0x30
    u32   m_n34;                             // +0x34
    u32   m_n38;                             // +0x38
    u16   m_w3C;                             // +0x3C
    u64   m_q3E;                             // +0x3E
    u16   m_wPad46;
    u64   m_q48;                             // +0x48
    u64   m_q50;                             // +0x50
    u64   m_q58;                             // +0x58
    u64   m_q60;                             // +0x60
    u64   m_q68;                             // +0x68
    u64   m_q70;                             // +0x70
    u64   m_q78;                             // +0x78
    u64   m_q80;                             // +0x80
    u32   m_n88;                             // +0x88
};

struct CtxBaseStackEntry160M2
{
    void* m_p00;
    u64   m_q08;
    u64   m_q10;
    u64   m_q18;
    u64   m_q20;
    u64   m_q28;
    u64   m_q30;
    u64   m_q38;
    __m128 m_v40;
    u64   m_q50;
    u64   m_q58;
    u64   m_q60;
    u64   m_q68;
    u64   m_q70;
    u64   m_q78;
    void* m_p80;
    u16   m_w88;
    u16   m_wPad8A;
    u32   m_nRect8C[4];
    u32   m_nFlag9C;
};
static_assert(sizeof(CtxBaseStackEntry160M2) == 0xA0, "CtxBaseStackEntry160M2 size");

struct WinMsg48M2
{
    void* hwnd;
    u32   message;
    u32   pad;
    u64   wParam;
    u64   lParam;
    u32   time;
    s32   ptX, ptY;
    u32   lPrivate;
};
static_assert(sizeof(WinMsg48M2) == 0x30, "WinMsg48M2 size");

struct D3D11DepthStencilDescB13M2
{
    u32 DepthEnable;
    u32 DepthWriteMask;
    u32 DepthFunc;
    u32 StencilEnable;
    u8  StencilReadMask;
    u8  StencilWriteMask;
    u16 Pad;
    u32 FrontFail;
    u32 FrontDepthFail;
    u32 FrontPass;
    u32 FrontFunc;
    u32 BackFail;
    u32 BackDepthFail;
    u32 BackPass;
    u32 BackFunc;
};
static_assert(sizeof(D3D11DepthStencilDescB13M2) == 0x34, "D3D11DepthStencilDescB13M2 size");

struct ID3D11DeviceDSM2
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0;
    virtual s32 CreateDepthStencilState(const D3D11DepthStencilDescB13M2* pDesc, void** ppOut) = 0; // +0xA8 (21)
};

struct ID3D11CtxScissorM2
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
    virtual void RSSetScissorRects(u32 nNum, const void* pRects) = 0; // +0x168 (45)
};

struct StencilConfigInM2
{
    u8  m_bEnable00;
    u8  m_Pad01[3];
    u32 m_nFail04;
    u32 m_nZFail08;
    u32 m_nPass0C;
    u32 m_nCmp10;
    u32 m_nRef14;
    u32 m_nTestMask18;
    u32 m_nWriteMask1C;
};

struct ChunkNodeB13M2
{
    ChunkNodeB13M2* m_pNext00;
    s64 m_nCount08;
    u8  m_Data10[64];
};

struct ChunkListB13M2
{
    ChunkNodeB13M2* m_pHead00;
    s64 m_nCurIdx08;
};

struct PassSlot128M2
{
    u8  m_Pad00[0x5C];
    s32 m_nNextFree5C;
    u8  m_Pad60[0x20];
};
static_assert(sizeof(PassSlot128M2) == 0x80, "PassSlot128M2 size");

struct PassTableRootM2
{
    u8 m_Pad00[0x12CFA0];
    PassSlot128M2 m_Slots[16384];
};

struct AdapterInfo548M2
{
    u8  m_Pad00[0x200];
    s32 m_nVal200;
    u8  m_Pad204[0x20];
};
static_assert(sizeof(AdapterInfo548M2) == 0x224, "AdapterInfo548M2 size");

struct IMatSysConfigFullB13M2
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
    virtual const Config60M2* GetConfig() = 0;        // +0x180 (48)
    virtual void ApplyConfig(const Config60M2* pCfg) = 0; // +0x188 (49)
};

extern "C"
{
    extern MatStackMgrB13M2 g_MatStackMgr_M2;
    extern u64 g_ShaderFmtTableB13_M2[256];
    extern u8 g_ShaderBlackName_M2[8];
    extern u8 g_ShaderBlackDesc_M2[8];
    extern u8 g_ShaderEnvmapName_M2[8];
    extern u8 g_ShaderEnvmapDesc_M2[8];
    extern alignas(16) __m128 g_MatIdRow0_M2;
    extern alignas(16) __m128 g_MatIdRow1_M2;
    extern alignas(16) __m128 g_MatIdRow2_M2;
    extern alignas(16) __m128 g_MatIdRow3_M2;
    extern u32 g_nMemRingZero_M2;
    extern s32 g_nMemRingCur_M2;
    extern s32 g_nMemRingRefCnt_M2;
    extern MemRingState104M2 g_MemRingStates_M2[2];
    extern OcclQueryListMgrM2 g_OcclQueryList_M2;
    extern void* g_pVTableCTextureCtor_M2;
    extern char g_PathCanonBuf_M2[4096];
    extern u32* g_pMurmurKeyIdx_M2;
    extern u32 g_nMurmurMask_M2;
    extern s32* g_pMurmurBuckets_M2;
    extern RHashEntry32M2 g_MurmurEntries_M2[4096];
    extern u32 g_nWinQuitFlag_M2;
    extern u8 g_bWinPumpActive_M2;
    extern void* g_hWinDialog_M2;
    extern s32 (*g_pfnPeekMessageAB13_M2)(WinMsg48M2*, void*, u32, u32, u32);
    extern s32 (*g_pfnTranslateMessageB13_M2)(const WinMsg48M2*);
    extern s64 (*g_pfnDispatchMessageAB13_M2)(const WinMsg48M2*);
    extern void* (*g_pfnGetActiveWindow_M2)();
    extern s32 (*g_pfnIsDialogMessageA_M2)(void*, WinMsg48M2*);
    extern u8* g_pDepthDisableCVar_M2;
    extern ID3D11DeviceDSM2* g_pD3D11DeviceDS_M2;
    extern u32 g_nHash32Count_M2;
    extern u32 g_nHash32Cap_M2;
    extern u32 g_nHash32Mask_M2;
    extern s32* g_pHash32Buckets_M2;
    extern u32* g_pHash32Keys_M2;
    extern u32 g_nHash32FreeHead_M2;
    extern u32 g_nHash32HighWater_M2;
    extern u32 g_nHash32LastSlot_M2;
    extern u32 g_nHash32LastIdx_M2;
    extern u64 g_nStencilKey_M2;
    extern u32 g_nStencilDirty_M2;
    extern f32 g_ClearRGBAColor_M2[4];
    extern f64 g_dFrameLastTime_M2;
    extern f32 g_flFrameDeltaTime_M2;
    extern f32 g_flFramePrevParam_M2;
    extern f32 g_flFrameCopyParam_M2;
    extern u32 g_nFrameTickSrc_M2;
    extern u32 g_nFrameTickDst_M2;
    extern f32 g_flFrameCurTime_M2;
    extern ID3D11CtxScissorM2* g_pD3D11CtxScissor_M2;
    extern s32 g_nMatSysListenerCnt_M2;
    extern void** g_ppMatSysListeners_M2;
    extern s32 g_nPassFreeHead_M2;
    extern s32 g_nPassAllocCount_M2;
    extern PassTableRootM2 g_PassTableRoot_M2;
    extern AdapterInfo548M2 g_AdapterInfos_M2[16];
    extern IMatSysConfigFullB13M2* g_pMatSysCfgFull_M2;
    extern u8* g_pPresentModeCVar_M2;
    extern u8 g_bPresentSkipQueue_M2;
    extern u8 g_CmdHandlerPresent_M2[8];

    extern void MemRing_ReleaseTail_M2(MemRingState104M2* pRing, u8* pEnd);
    extern bool OcclQuery_IsPending_M2(void* pA, OcclQueryLinkNodeM2* pNode, OcclQueryListMgrM2* pList);
    extern void MemRing_InitOne_M2(MemRingState104M2* pRing, const char* pName, u32 nSize, u32 nCommit, u64 nPad, u64 nAlign);
    extern void RSON_PrintFmt_M2(void* pCtx, const char* pFmt, ...);
    extern void CtxBase_PushEntry_M2(void* pStack, const CtxBaseStackEntry160M2* pEntry);
}

struct ScissorRect16M2
{
    u32 l, t, r, b;
};
static_assert(sizeof(ScissorRect16M2) == 0x10, "ScissorRect16M2 size");

#pragma pack(push, 4)
struct Config60BitM2
{
    u32 v0, v1, v2, v3;
    u64 m_Pad0 : 42;
    u64 m_nPresentMode : 2;
    u64 m_Pad1 : 20;
    u32 v6, v7, v8, v9, v10, v11, v12, v13, v14;
};
#pragma pack(pop)
static_assert(sizeof(Config60BitM2) == 0x3C, "Config60BitM2 size");

struct IMatSysConfigBitB13M2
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
    virtual const Config60BitM2* GetConfig() = 0;           // +0x180 (48)
    virtual void ApplyConfig(const Config60BitM2* pCfg) = 0; // +0x188 (49)
};

extern "C"
{
    extern IMatSysConfigBitB13M2* g_pMatSysCfgBit_M2;
}

// --- Batch 14 Confirmed Exact Match (1 func, 232B) ---

struct Vec3B14M2
{
    float x, y, z;
};

extern "C"
{
    extern s32 VecMath_HelperB14_M2(const Vec3B14M2* pB, const Vec3B14M2* pC, const Vec3B14M2* pBA, const Vec3B14M2* pCB, float fVal, void* pOut);
}

#pragma optimize("", off)
// 0x14042f3d0 (232B)
// @decomp va=0x14042f3d0 symbol=Math_SplineSegmentHelper_M2 status=cleaned name=Hermite_Spline subsys=rendering
extern "C" DECOMP_NOINLINE s32 Math_SplineSegmentHelper_M2(const Vec3B14M2* pA, const Vec3B14M2* pB, const Vec3B14M2* pC, float fVal, void* pOut)
{
    Vec3B14M2 vBA;
    Vec3B14M2 vCB;
    vBA.x = pB->x - pA->x;
    vBA.y = pB->y - pA->y;
    vBA.z = pB->z - pA->z;
    vCB.x = pC->x - pB->x;
    vCB.y = pC->y - pB->y;
    vCB.z = pC->z - pB->z;
    return VecMath_HelperB14_M2(pB, pC, &vBA, &vCB, fVal, pOut);
}
#pragma optimize("", on)

// --- Batch 16 Confirmed Exact Match (1 func, 133B) ---

extern "C"
{
    extern void* g_apKDComparatorsB16_M2[2];
    extern void KD_NthElementB16_M2(u64* pBegin, u64* pEnd, u64 nCount, void* pCmp);
}

// 0x140414f40 (133B)
// @decomp va=0x140414f40 symbol=KDTree_BuildSplit_M2 status=cleaned name=KDTree_BuildSplit subsys=rendering
extern "C" DECOMP_NOINLINE void KDTree_BuildSplit_M2(u64* pItems, u32 nCount, u32 nAxis)
{
    while (nCount > 1u)
    {
        KD_NthElementB16_M2(pItems, pItems + nCount, nCount, g_apKDComparatorsB16_M2[nAxis]);
        u32 nHalf = nCount >> 1;
        nAxis = 1u - nAxis;
        KDTree_BuildSplit_M2(pItems, nHalf, nAxis);
        nCount -= nHalf;
        pItems += nHalf;
    }
}

