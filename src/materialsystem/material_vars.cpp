#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// Material system, render context, texture, and D3D11 resource helpers
// ============================================================================

struct ITextureQueryVTable
{
    virtual const char* GetName() = 0;                // +0x00 (slot 0)
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual s32 GetActualWidth() = 0;                 // +0x18 (slot 3)
    virtual s32 GetActualHeight() = 0;                // +0x20 (slot 4)
    virtual s32 GetNumAnimationFrames() = 0;          // +0x28 (slot 5)
    virtual void S06() = 0; virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
    virtual void S0A() = 0; virtual void S0B() = 0; virtual void S0C() = 0; virtual void S0D() = 0;
    virtual void S0E() = 0; virtual void S0F() = 0; virtual void S10() = 0; virtual void S11() = 0;
    virtual s32 GetMappingHeight() = 0;               // +0x90 (slot 18)
    virtual void IncrementReferenceCount() = 0;       // +0x98 (slot 19)
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0;
    virtual u16 GetShaderAPITextureHandle(s32 nFrame) = 0; // +0x158 (slot 43)
};

struct ID3D11ContextMatVars
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0;
    virtual void Unmap(void* pResource, u32 nSubresource) = 0; // +0x78 (slot 15)
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void UpdateSubresource(void* pDst, u32 nDstSub, const void* pBox, const void* pSrc, u32 nRowPitch, u32 nDepthPitch) = 0; // +0x180 (slot 48)
};

struct IRefCountedFacet
{
    virtual void* ScalarDtor(u32 nFlags) = 0;         // +0x00
    virtual void S01() = 0;                           // +0x08
    virtual IRefCountedFacet* DecRef() = 0;           // +0x10
};

struct IRefCountedOwner
{
    void* m_pPad0;
    IRefCountedFacet* m_pFacet;                       // +0x08
};

struct IRefCountedBlock
{
    virtual void* ScalarDtor(u32 nFlags) = 0;         // +0x00
    virtual bool ShouldDelete() = 0;                  // +0x08
    volatile s32 m_nRefCount;                         // +0x08 (wait: vtable is 8B, so m_nRefCount is +0x08!)
};

struct CTextureHandleObj
{
    void* m_pVTable;                                  // +0x00
    u16 m_nHandleId;                                  // +0x08
};

struct CMaterialCallbackTable
{
    void* m_pFn0;                                     // +0x00
    void* m_pFn1;                                     // +0x08
    void* m_pFn2;                                     // +0x10
    void* m_pFn3;                                     // +0x18
};

struct CMaterialCallbackTable8
{
    void* m_pFn[8];                                   // +0x00..+0x38
};

struct CMatRenderContextState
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
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0;
    virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0;
    virtual void S38() = 0; virtual void S39() = 0; virtual void S3A() = 0; virtual void S3B() = 0;
    virtual void S3C() = 0; virtual void S3D() = 0; virtual void S3E() = 0; virtual void S3F() = 0;
    virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0;
    virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0;
    virtual void S48() = 0; virtual void S49() = 0; virtual void S4A() = 0; virtual void S4B() = 0;
    virtual void S4C() = 0; virtual void S4D() = 0; virtual void S4E() = 0; virtual void S4F() = 0;
    virtual void S50() = 0; virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0;
    virtual void S54() = 0; virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0;
    virtual void S58() = 0; virtual void S59() = 0; virtual void S5A() = 0; virtual void S5B() = 0;
    virtual void S5C() = 0; virtual void S5D() = 0; virtual void S5E() = 0; virtual void S5F() = 0;
    virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0; virtual void S63() = 0;
    virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0; virtual void S67() = 0;
    virtual void S68() = 0; virtual void S69() = 0; virtual void S6A() = 0; virtual void S6B() = 0;
    virtual void S6C() = 0; virtual void S6D() = 0; virtual void S6E() = 0; virtual void S6F() = 0;
    virtual void S70() = 0; virtual void S71() = 0; virtual void S72() = 0; virtual void S73() = 0;
    virtual void S74() = 0; virtual void S75() = 0; virtual void S76() = 0; virtual void S77() = 0;
    virtual void S78() = 0; virtual void S79() = 0; virtual void S7A() = 0; virtual void S7B() = 0;
    virtual void S7C() = 0; virtual void S7D() = 0; virtual void S7E() = 0; virtual void S7F() = 0;
    virtual void S80() = 0; virtual void S81() = 0; virtual void S82() = 0; virtual void S83() = 0;
    virtual void S84() = 0; virtual void S85() = 0; virtual void S86() = 0; virtual void S87() = 0;
    virtual void S88() = 0; virtual void S89() = 0; virtual void S8A() = 0; virtual void S8B() = 0;
    virtual void S8C() = 0; virtual void S8D() = 0; virtual void S8E() = 0; virtual void S8F() = 0;
    virtual void S90() = 0; virtual void S91() = 0; virtual void S92() = 0; virtual void S93() = 0;
    virtual void S94() = 0; virtual void S95() = 0; virtual void S96() = 0; virtual void S97() = 0;
    virtual void S98() = 0; virtual void S99() = 0; virtual void S9A() = 0; virtual void S9B() = 0;
    virtual void S9C() = 0; virtual void S9D() = 0; virtual void S9E() = 0; virtual void S9F() = 0;
    virtual void SA0() = 0; virtual void SA1() = 0; virtual void SA2() = 0; virtual void SA3() = 0;
    virtual void SA4() = 0; virtual void SA5() = 0; virtual void SA6() = 0; virtual void SA7() = 0;
    virtual void SA8() = 0; virtual void SA9() = 0; virtual void SAA() = 0; virtual void SAB() = 0;
    virtual void SAC() = 0; virtual void SAD() = 0; virtual void SAE() = 0; virtual void SAF() = 0;
    virtual void SB0() = 0; virtual void SB1() = 0; virtual void SB2() = 0; virtual void SB3() = 0;
    virtual void SB4() = 0; virtual void SB5() = 0; virtual void SB6() = 0; virtual void SB7() = 0;
    virtual void SB8() = 0; virtual void SB9() = 0; virtual void SBA() = 0; virtual void SBB() = 0;
    virtual void SBC() = 0; virtual void SBD() = 0; virtual void SBE() = 0; virtual void SBF() = 0;
    virtual void SC0() = 0; virtual void SC1() = 0; virtual void SC2() = 0; virtual void SC3() = 0;
    virtual void SC4() = 0; virtual void SC5() = 0;
    virtual void OnContextFlagsChanged() = 0;         // +0x630 (slot 198 = 0xC6)

    u8 m_Pad08[0x18];
    s32 m_nActivePassMode;                            // +0x20
    u8 m_Pad24[0xD4];
    u8 m_nContextFlags;                               // +0xF8
    u8 m_PadF9[0x27];
    void* m_pBoundEnvMap;                             // +0x120
    u16 m_nBoundEnvMapSlot;                           // +0x128
    u8 m_Pad12A[0x06];
    void* m_pSavedEnvMap;                             // +0x130
    u16 m_nSavedEnvMapSlot;                           // +0x138
};

struct CMaterialSystemObj
{
    u8 m_Pad0[0x998];
    void (**m_ppListeners)();                         // +0x998
    u8 m_Pad9A0[0x10];
    s32 m_nListenerCount;                             // +0x9B0
    u8 m_Pad9B4[0x41];
    u8 m_bForceFlushFlag;                             // +0x9F5
};

struct alignas(16) MatCameraBlock64
{
    u64 m_Data[8];
};

struct MatLightSlot128
{
    u8 m_Pad0[0x64];
    u32 m_nStateVal;                                  // +0x64
    u8 m_Pad68[0x18];
};

struct MatBufferSlot32
{
    void* m_pD3DResource;                             // +0x00
    u8 m_Pad08[0x18];
};

struct MatTexPageEntry88
{
    u8 m_Pad0[0x38];
    u8 m_nFlag38;                                     // +0x38
    u8 m_Pad39[0x05];
    u16 m_nFilterFlags;                               // +0x3E
    u8 m_Pad40[0x18];
};
static_assert(sizeof(MatTexPageEntry88) == 0x58, "sz");

struct MatTexPageBlock
{
    u8 m_Pad0[0x10];
    MatTexPageEntry88 m_Entries[128];                 // +0x10
};

struct MatStreamReader
{
    u8 m_Pad0[0x2A0];
    u64 m_pCursor;                                    // +0x2A0
    u8 m_Pad2A8[0x2B8];
    u64 m_nRemaining;                                 // +0x560
};

struct IMatContextBindVTable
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
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0;
    virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0;
    virtual void S38() = 0; virtual void S39() = 0; virtual void S3A() = 0; virtual void S3B() = 0;
    virtual void S3C() = 0; virtual void S3D() = 0; virtual void S3E() = 0; virtual void S3F() = 0;
    virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0;
    virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0;
    virtual void S48() = 0; virtual void S49() = 0; virtual void S4A() = 0; virtual void S4B() = 0;
    virtual void S4C() = 0; virtual void S4D() = 0; virtual void S4E() = 0; virtual void S4F() = 0;
    virtual void S50() = 0; virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0;
    virtual void S54() = 0; virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0;
    virtual void S58() = 0; virtual void S59() = 0; virtual void S5A() = 0; virtual void S5B() = 0;
    virtual void S5C() = 0; virtual void S5D() = 0; virtual void S5E() = 0; virtual void S5F() = 0;
    virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0; virtual void S63() = 0;
    virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0; virtual void S67() = 0;
    virtual void S68() = 0; virtual void S69() = 0; virtual void S6A() = 0; virtual void S6B() = 0;
    virtual void S6C() = 0; virtual void S6D() = 0; virtual void S6E() = 0; virtual void S6F() = 0;
    virtual void S70() = 0; virtual void S71() = 0; virtual void S72() = 0; virtual void S73() = 0;
    virtual void S74() = 0; virtual void S75() = 0; virtual void S76() = 0; virtual void S77() = 0;
    virtual void S78() = 0; virtual void S79() = 0; virtual void S7A() = 0; virtual void S7B() = 0;
    virtual void S7C() = 0; virtual void S7D() = 0; virtual void S7E() = 0; virtual void S7F() = 0;
    virtual void S80() = 0; virtual void S81() = 0; virtual void S82() = 0; virtual void S83() = 0;
    virtual void S84() = 0; virtual void S85() = 0; virtual void S86() = 0; virtual void S87() = 0;
    virtual void S88() = 0; virtual void S89() = 0; virtual void S8A() = 0; virtual void S8B() = 0;
    virtual void S8C() = 0; virtual void S8D() = 0; virtual void S8E() = 0; virtual void S8F() = 0;
    virtual void S90() = 0; virtual void S91() = 0; virtual void S92() = 0; virtual void S93() = 0;
    virtual void S94() = 0; virtual void S95() = 0; virtual void S96() = 0; virtual void S97() = 0;
    virtual void S98() = 0; virtual void S99() = 0; virtual void S9A() = 0; virtual void S9B() = 0;
    virtual void S9C() = 0; virtual void S9D() = 0; virtual void S9E() = 0; virtual void S9F() = 0;
    virtual void SA0() = 0; virtual void SA1() = 0; virtual void SA2() = 0; virtual void SA3() = 0;
    virtual void* GetCurrentMaterial() = 0;           // +0x520 (slot 164 = 0xA4)
};

struct IMaterialTypeVTable
{
    virtual void S00() = 0;
    virtual u8 GetMaterialType() = 0;                 // +0x08 (slot 1)
};

struct CMatSysWithContext
{
    u8 m_Pad0[0x668];
    IMatContextBindVTable* m_pContextSlot;            // +0x668
};

struct MatHashEntry32
{
    void* m_pKey;                                     // +0x00
    u64 m_nPad08;                                     // +0x08
    void* m_pValue;                                   // +0x10
    u64 m_nPad18;                                     // +0x18
};

struct MatHashTableBlock
{
    u8 m_Pad0[0x1000];
    MatHashEntry32 m_Entries[0x40000];                // +0x1000
};

struct MatStateStackEntry80
{
    u64 m_Data[10];                                   // 80 bytes = 5 x 16B
};

struct CMatStateStackCtx
{
    u8 m_Pad0[0x140];                                 // 4 * 80 = 0x140
    MatStateStackEntry80 m_Stack[4];                  // +0x140..+0x27F
    u32 m_nDepth;                                     // +0x280
};

struct MatHwCapsStruct
{
    u8 m_Pad0[0x2C];
    u8 m_bFeatureFlag;                                // +0x2C
};

struct IMatConfigProvider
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
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual MatHwCapsStruct* GetCaps() = 0;           // +0x180 (slot 48 = 0x30)
};

struct IHardwareConfigDX11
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
    virtual bool SupportsFeature() = 0;               // +0x128 (slot 37 = 0x25)
};

struct IMatSamplerObj
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void Release() = 0;                       // +0x10 (slot 2)
};

struct IMatDeferredTex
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
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0;
    virtual void OnDeferredFlush(s32 nMode) = 0;      // +0x168 (slot 45 = 0x2D)
};

struct IMatAnisoCaps
{
    virtual void S00();
    virtual void S01();
    virtual void S02();
    virtual u32 GetMaxAnisotropy();                   // +0x18 (slot 3)
};

struct IMatD3D11DeviceQuery
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void CreateQuery(const u64* pDesc, void** ppQuery) = 0; // +0xC0 (slot 24 = 0x18)
};

struct MatPakListNode
{
    u64 m_Pad0[2];
    MatPakListNode* m_pNext;                          // +0x10
};

struct MatPakBucket
{
    u8 m_Pad0[0x18];
    MatPakListNode* m_pHead;                          // +0x18
};

struct MatRsonTokenBuf
{
    u8 m_Pad0[0x10];
    char m_szText[64];                                // +0x10
};

struct MatRsonTokenPos
{
    u32 m_nOffset;                                    // +0x00
    u8 m_Pad04[0x0A];
    u16 m_nType;                                      // +0x0E
};

struct MatRsonParser
{
    MatRsonTokenPos* m_pCurToken;                     // +0x00
    const char* m_pszFileName;                        // +0x08
    const char* m_pszInput;                           // +0x10
    u64 m_nPad18;
    s32 m_nErrorCount;                                // +0x20
};

struct MatSubBlockInner
{
    u16 m_nId;                                        // +0x00
    u8 m_Pad02[0x0A];
    s32 m_nState;                                     // +0x0C
};

struct MatSubBlockWrap
{
    u8 m_Pad0[0x38];
    MatSubBlockInner m_Inner;                         // +0x38
};

struct MatSubBlockOwner
{
    u8 m_Pad0[0x58];
    MatSubBlockWrap** m_ppBlocks;                     // +0x58
    u16 m_nBlockCount;                                // +0x60
};

struct MatTextureFlagsObj
{
    u8 m_Pad0[0x14];
    u32 m_nFlags;                                     // +0x14
    u8 m_Pad18[0x30];
    s16* m_pHandles;                                  // +0x48
};

struct MatSlotWait64
{
    u8 m_Pad0[0x3E];
    u8 m_bReady;                                      // +0x3E
    u8 m_nState;                                      // +0x3F
};

struct MatDrawMeshDesc
{
    void* m_pVB;                                      // +0x00
    u32 m_nStride;                                    // +0x08
    u32 m_nPad0C;
    u32 m_nOffset;                                    // +0x10
};

struct MatDrawRangeDesc
{
    u32 m_nFirst;                                     // +0x00
    u32 m_nCount;                                     // +0x04
};

struct MatPakStatBlock
{
    u32 m_nCount;                                     // +0x00
    u32 m_nField04;                                   // +0x04
    u32 m_nField08;                                   // +0x08
    u8 m_Pad0C[0x9D404];
    u32 m_nEntries[0x20000];                          // +0x9D410
};

struct MatClearColor4
{
    f32 r, g, b, a;
};

struct MatCustomAllocTable
{
    void* (*m_pfnAlloc)(void* pSelf, u64 nSize, u32 nAlign);
};

struct MatRenderStateBlock
{
    u8 m_Pad0[0x58];
    void* m_pField58;                                 // +0x58
};

struct MatRenderStateBlock2
{
    u8 m_Pad0[0xF0];
    void* m_pFieldF0;                                 // +0xF0
};

struct MatMeshMetricNode
{
    u8 m_Pad0[0x18];
    u64* m_pCounters;                                 // +0x18
    u8 m_Pad20[0x08];
};

struct MatMeshMetricTable
{
    u8 m_Pad0[0x30];
    MatMeshMetricNode* m_pNodes;                      // +0x30
};

struct MatStreamJobState
{
    u8 m_Pad0[0x10];
    u64 m_nExpectedSize;                              // +0x10
};

struct MatStreamJobWrap
{
    u8 m_Pad0[0x18];
    MatStreamJobState* m_pState;                      // +0x18
};

struct MatTexSortEntry24
{
    u64 m_Pad0;
    ITextureQueryVTable* m_pTexture;                  // +0x08
    u64 m_Pad10;
};

struct MatDynArrayU32
{
    u32* m_pData;                                     // +0x00
    s64 m_nCapacity;                                  // +0x08
    u64 m_nPad10;                                     // +0x10
    s32 m_nCount;                                     // +0x18
    u32 m_nPad1C;
    u32* m_pDebugPtr;                                 // +0x20
};

struct MatUploadDesc
{
    u8 m_Pad0[0x12];
    u16 m_nPitchDiv;                                  // +0x12
    u32 m_nPad14;
    u32 m_nTotalBytes;                                // +0x18
    u8 m_Pad1C[0x144];
    void* m_pD3DTexture;                              // +0x160
};

struct MatSlotState64
{
    u8 m_Pad0[0x3F];
    u8 m_nState;                                      // +0x3F
};

struct MatStdExceptionObj
{
    void* m_pVTable;                                  // +0x00
    u64 m_nData0;                                     // +0x08
    u64 m_nData1;                                     // +0x10
};

struct MatStdExceptionInit
{
    const char* m_pWhat;                              // +0x00
    u8 m_bDoFree;                                     // +0x08
};

struct MatFixedPool
{
    u8 m_Pad0[0x10];
    u8 m_FreeList[0x0C];                              // +0x10
    u32 m_nCapacity;                                  // +0x1C
    u8* m_pBase;                                      // +0x20
};

extern "C"
{
    extern void* g_pTexHandlePool;
    extern u8 g_MatCritSec[64];
    extern u8 g_MatSlotCritSec[64];
    extern MatSlotState64 g_MatSlotStates[];
    extern void (*g_pfnMatEnterCS)(void* pCS);
    extern void (*g_pfnMatLeaveCS)(void* pCS);
    extern u32 g_nMatrixDirtyMask;
    extern s32 g_nMatrixStackDepths[8];
    extern void* g_pVTableITextureInternal;
    extern void* g_pVTableStdFacet;
    extern void* g_pVTablePolyhedron;
    extern void* g_pVTableStdException;
    extern void* g_pVTableStdRuntimeErr;
    extern void* g_pVTableStdRangeErr;
    extern ID3D11ContextMatVars* g_pMatD3D11Context;
    extern MatBufferSlot32 g_MatBufferSlots[0x800];
    extern s16 g_nMatTexHandleBase;
    extern MatTexPageBlock** g_ppMatTexPages;
    extern u32 g_nFrameTimeRingIdx;
    extern f64 g_flFrameTimeRing[512];
    extern f64 g_flLastFrameTime;
    extern u32 g_nMatLightHighWater;
    extern u32 g_nMatLastLightIdx;
    extern MatLightSlot128 g_MatLightSlots[];
    extern u16 g_nMatEnvMapTexHandle;
    extern const u16 g_nMatDefaultTexBase;
    extern void* g_pMatDefaultEnvMap;
    extern u8 g_bMatEnvMapBindActive;
    extern s32 g_nMatActivePassModeGlobal;
    extern MatRenderStateBlock* g_pMatStateBlockA;
    extern MatRenderStateBlock2* g_pMatStateBlockB;
    extern u8 g_MatResetTail[0xB8];
    extern u64 g_nMatResetHead[3];
    extern u32 g_nMatResetHeadTail;
    extern MatMeshMetricTable* g_pMatMeshMetricTable;
    extern const u32 g_nDXGIFormatLUT[];
    extern MatCameraBlock64 g_MatCameraBlock;
    extern u32 g_nMatCameraDirtyBits;
    extern s32 g_nMatThreadMode;
    extern s32 g_nMatQueuedFlushFlag;
    extern s32 g_nMatActiveAsyncCount;
    extern u8 g_nMatListenerACount;
    extern void* g_pMatListenersA[8];
    extern u8 g_nMatListenerBCount;
    extern void* g_pMatListenersB[8];
    extern u16 g_nMatStencilStateA;
    extern u16 g_nMatStencilStateB;
    extern MatTexSortEntry24* g_pMatTexSortTable;
    extern u32 g_nMatTexReleaseCounter;
    extern void** g_ppDefaultMaterialByType;
    extern MatHashTableBlock g_MatPakHashTable;
    extern u32 g_nMatCameraStateDirty;
    extern Vector g_vecMatCameraPos;
    extern Vector g_vecMatCameraFwd;
    extern Vector g_vecMatCameraUp;
    extern f32 g_flMatCameraFov;
    extern MatStateStackEntry80 g_MatCurrentState80;
    extern IMatConfigProvider* g_pMatConfigProvider;
    extern void* g_pMatDrawGlobalA;
    extern void* g_pMatDrawGlobalB;
    extern u32 g_nMatAnisoBool;
    extern u32 g_nMatMaxAniso;
    extern IMatSamplerObj* g_pMatSamplers[32];
    extern IMatAnisoCaps g_MatAnisoCaps;
    extern u8 g_MatPakListCritSec[64];
    extern MatClearColor4 g_MatClearColor;
    extern u8 g_bMatRsonWarnEnabled;
    extern const char g_szMatRsonWarnChannel[];
    extern MatSlotWait64 g_MatSlotWaitArray[];
    extern u8 g_MatSlotCondVar[64];
    extern void (*g_pfnMatSleepCondVar)(void* pCV, void* pCS, u32 nTimeout, u32 nFlags);
    extern void* g_pMatQuadDrawTarget;
    extern s32 g_nMatDeferredTexCount;
    extern IMatDeferredTex* g_pMatDeferredTextures[256];
    extern IMatD3D11DeviceQuery* g_pMatD3D11Device;
    extern MatPakStatBlock* g_pMatPakStatBlock;
    extern MatCustomAllocTable g_MatPakAllocator;

    extern void Mat_TexDtorCore(CTextureHandleObj* pTex);
    extern void Mat_ReleaseTexHandle(s32 nHandle, bool bImmediate);
    extern void Mat_BindContextMaterial(void* pCtx, void* pMat, void* pArg2);
    extern void Mat_ApplyState80(void* pArg);
    extern void Mat_DispatchDraw93(void* pA, void* pVB, u32 nStride, void* pUnused, u32 nOffset, void* pUnused2, void* pUnused3, void* pGlobalB, u32 nFirst, u32 nCount, void* pArg3, void* pUnused4, void* pArg4, u32 nArg5);
    extern void Mat_RebuildSamplers();
    extern void Mat_ResetSamplerCache();
    extern MatPakBucket* Mat_GetPakBucket(void* pKey);
    extern const char* Mat_FormatTempStr(const char* pFmt, ...);
    extern const char* Mat_FormatRsonErr(const char* pFmt, ...);
    extern void Mat_Warning(s32 nChannel, const char* pFmt, ...);
    extern void Mat_DispatchDrawCall(void* a, void* b, u32 c, u8 d, u32 e, u32 f, u8 g, void* h, u32 i, u32 j, u32 k, void* l, u32 m, u64 n);
    extern void** Mat_AllocQueryObj();
    extern void Mat_FreeHandleSlot(void* pPool, u16* pHandle);
    extern void Mat_FlushPendingUploads();
    extern ITextureQueryVTable* Mat_FindTextureByName(const char* pName);
    extern ITextureQueryVTable* Mat_GetPrimaryRenderTarget();
    extern void Mat_PopMatrixMode(s32 nMode);
    extern void Mat_Callback0();
    extern void Mat_Callback1();
    extern void Mat_Callback2();
    extern void Mat_Callback3();
    extern void Mat_Callback8_0();
    extern void Mat_Callback8_1();
    extern void Mat_Callback8_2();
    extern void Mat_Callback8_3();
    extern void Mat_Callback8_4();
    extern void Mat_Callback8_5();
    extern void Mat_Callback8_6();
    extern void Mat_Callback8_7();
    extern void Mat_CreateTexBuffer(u32 a, u32 b, void* c, u32 zero, u16 flags);
    extern void* Mat_AllocPoolA();
    extern void* Mat_AllocPoolB();
    extern void* Mat_HashLookup(void* pKey);
    extern void Mat_ConCmdDtor(void* pThis);
    extern void Mat_SubDtor100(void* pThis);
    extern void Mat_SubDtor290(void* pThis);
    extern void Mat_WStringConvertDtor(void* pThis);
    extern void Mat_StdExceptionCopy(const void* pSrc, void* pDst);
    extern void Mat_StdExceptionDestroy(void* pData);
    extern void Mat_ResetShaderState(u32 nZero);
    extern void Mat_ClearRenderTargets();
    extern void Mat_FlushCommandList();
    extern void Mat_DrawIndexedCompat(void* a, u32 b, void* c, u32 d, u32 e, void* f);
    extern void Mat_CompleteAsyncJob(MatStreamJobState* pState, u8 nCode, u32 nErr);
    extern void Mat_FlushQueue();
    extern void Mat_EndFrameCleanup();
    extern void Mat_ApplyFrameMode(bool bFlag, void* pArg);
    extern s32 Mat_PakStartAsync(void* a, void* b, void* c, u32 zero);
    extern bool Mat_PakWaitAsync(s32 nHandle, void* pOut);
    extern void Mat_BindEnvMapInternal(void* pEnvMap, u16 nSlot);
    extern void Mat_ApplyPassMode();
    extern void Mat_ClearStateInternal();
    extern void Mat_MemSet(void* pDst, s32 nVal, u64 nSize);
    extern void Mat_UpdateCameraUniforms();
    extern void Mat_SetLightSlot(void* pDst, const void* pSrc, u32 nCount);
    extern u32 Mat_CalcImageMemRequired(s32 w, s32 h, s32 depth, s32 fmt, s32 mips, u64 zero);
    extern s32 Mat_StrCmpI(const char* a, const char* b);
    extern void Mat_GrowU32Array(MatDynArrayU32* pArr, s32 nDelta);
    extern u32 Mat_FixedArrayFindSlot(void* pFreeList);
}

// ============================================================================
// Material system, texture, and render context implementations
// ============================================================================

// @decomp va=0x1403d5540 symbol=CTexture_vfunc_0 status=cleaned name=CTexture::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_0(CTextureHandleObj* pThis)
{
    u16 nHandle = pThis->m_nHandleId;
    Mat_TexDtorCore(pThis);
    Mat_FreeHandleSlot(g_pTexHandlePool, &nHandle);
}

// @decomp va=0x1403de930 symbol=Mat_FlushUploadsLocked status=cleaned name=sub_1403de930 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat_FlushUploadsLocked()
{
    g_pfnMatEnterCS(g_MatCritSec);
    Mat_FlushPendingUploads();
    g_pfnMatLeaveCS(g_MatCritSec);
}

// @decomp va=0x1403ee2f0 symbol=Mat_GetSmallFB0Width status=cleaned name=sub_1403ee2f0 subsys=rendering
extern "C" DECOMP_NOINLINE s32 Mat_GetSmallFB0Width()
{
    ITextureQueryVTable* pTex = Mat_FindTextureByName("_rt_SmallFB0");
    if (!pTex)
        return 0;
    return pTex->GetActualWidth();
}

// @decomp va=0x1403ee320 symbol=Mat_GetSmallFB0Height status=cleaned name=sub_1403ee320 subsys=rendering
extern "C" DECOMP_NOINLINE s32 Mat_GetSmallFB0Height()
{
    ITextureQueryVTable* pTex = Mat_FindTextureByName("_rt_SmallFB0");
    if (!pTex)
        return 0;
    return pTex->GetActualHeight();
}

// @decomp va=0x1403c0080 symbol=CMaterialSystem_vfunc_112 status=cleaned name=CMaterialSystem::vfunc_112 subsys=rendering
extern "C" DECOMP_NOINLINE bool CMaterialSystem_vfunc_112(void* /*pThis*/, const char* pName)
{
    ITextureQueryVTable* pTex = pName ? Mat_FindTextureByName(pName) : nullptr;
    return pTex != nullptr;
}

// @decomp va=0x1403d5350 symbol=ITextureInternal_vfunc_45 status=cleaned name=ITextureInternal::vfunc_45 subsys=rendering
extern "C" DECOMP_NOINLINE void* ITextureInternal_vfunc_45(void** pThis, u32 nFlags)
{
    *pThis = &g_pVTableITextureInternal;
    if (nFlags & 1u)
        operator_delete_sized(pThis, 8ull);
    return pThis;
}

// @decomp va=0x1403d55c0 symbol=CReferenceToHandleTexture_vfunc_45 status=cleaned name=CReferenceToHandleTexture::vfunc_45 subsys=rendering
extern "C" DECOMP_NOINLINE void* CReferenceToHandleTexture_vfunc_45(void** pThis, u32 nFlags)
{
    *pThis = &g_pVTableITextureInternal;
    if (nFlags & 1u)
        operator_delete_sized(pThis, 0x18ull);
    return pThis;
}

// @decomp va=0x1404018d0 symbol=StdFacetBase_vfunc_0 status=cleaned name=std::_Facet_base::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* StdFacetBase_vfunc_0(void** pThis, u32 nFlags)
{
    *pThis = &g_pVTableStdFacet;
    if (nFlags & 1u)
        operator_delete_sized(pThis, 8ull);
    return pThis;
}

// @decomp va=0x140401ca0 symbol=Codecvt_vfunc_0 status=cleaned name=codecvt::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* Codecvt_vfunc_0(void** pThis, u32 nFlags)
{
    *pThis = &g_pVTableStdFacet;
    if (nFlags & 1u)
        operator_delete_sized(pThis, 0x40ull);
    return pThis;
}

// @decomp va=0x140430b90 symbol=CPolyhedron_vfunc_0 status=cleaned name=CPolyhedron::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void* CPolyhedron_vfunc_0(void** pThis, u32 nFlags)
{
    *pThis = &g_pVTablePolyhedron;
    if (nFlags & 1u)
        operator_delete_sized(pThis, 0x30ull);
    return pThis;
}

// @decomp va=0x1403c6580 symbol=CMaterialSystem_vfunc_165 status=cleaned name=CMaterialSystem::vfunc_165 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_165(void* /*pThis*/, CMaterialCallbackTable* pOut)
{
    pOut->m_pFn0 = reinterpret_cast<void*>(&Mat_Callback0);
    pOut->m_pFn2 = reinterpret_cast<void*>(&Mat_Callback2);
    pOut->m_pFn1 = reinterpret_cast<void*>(&Mat_Callback1);
    pOut->m_pFn3 = reinterpret_cast<void*>(&Mat_Callback3);
}

// @decomp va=0x1403c65b0 symbol=CMaterialSystem_vfunc_166 status=cleaned name=CMaterialSystem::vfunc_166 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_166(void* /*pThis*/, CMaterialCallbackTable8* pOut)
{
    pOut->m_pFn[0] = reinterpret_cast<void*>(&Mat_Callback8_0);
    pOut->m_pFn[1] = reinterpret_cast<void*>(&Mat_Callback8_1);
    pOut->m_pFn[2] = reinterpret_cast<void*>(&Mat_Callback8_2);
    pOut->m_pFn[6] = reinterpret_cast<void*>(&Mat_Callback8_6);
    pOut->m_pFn[7] = reinterpret_cast<void*>(&Mat_Callback8_7);
    pOut->m_pFn[3] = reinterpret_cast<void*>(&Mat_Callback8_3);
    pOut->m_pFn[4] = reinterpret_cast<void*>(&Mat_Callback8_4);
    pOut->m_pFn[5] = reinterpret_cast<void*>(&Mat_Callback8_5);
}

// @decomp va=0x1404111d0 symbol=ShaderAPI_LookupTexPageEntry status=cleaned name=sub_1404111d0 subsys=rendering
extern "C" DECOMP_NOINLINE MatTexPageEntry88* ShaderAPI_LookupTexPageEntry(s16 nHandle)
{
    u32 nRel = static_cast<u32>(nHandle - g_nMatTexHandleBase);
    return &g_ppMatTexPages[static_cast<u64>(nRel) >> 7]->m_Entries[nRel & 0x7Fu];
}

// @decomp va=0x1403d0c60 symbol=CMatRenderContext_vfunc_104 status=cleaned name=CMatRenderContext::vfunc_104 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_104(void* /*pThis*/, void* a, u32 b, void* c, u32 d, u32 e, void* f)
{
    Mat_DrawIndexedCompat(a, b, c, d, e, f);
}

// @decomp va=0x140439b50 symbol=Mat_OnAsyncIOResult status=cleaned name=sub_140439b50 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat_OnAsyncIOResult(u32 nErrCode, u32 nBytesRead, MatStreamJobWrap* pWrap)
{
    --g_nMatActiveAsyncCount;
    MatStreamJobState* pState = pWrap->m_pState;
    if (nErrCode == 0 && static_cast<u64>(nBytesRead) == pState->m_nExpectedSize)
    {
        Mat_CompleteAsyncJob(pState, 1u, 0u);
        return;
    }
    u32 nFinalErr = (nErrCode == 0) ? 0x08716253u : nErrCode;
    Mat_CompleteAsyncJob(pState, 2u, nFinalErr);
}

// @decomp va=0x1403ca4d0 symbol=MatSys_FlushAndResetFrame status=cleaned name=sub_1403ca4d0 subsys=rendering
extern "C" DECOMP_NOINLINE void MatSys_FlushAndResetFrame(CMaterialSystemObj* pThis)
{
    if (g_nMatThreadMode == 1)
    {
        g_nMatQueuedFlushFlag = 1;
        Mat_FlushQueue();
        pThis->m_bForceFlushFlag = 1;
    }
    Mat_EndFrameCleanup();
    Mat_ApplyFrameMode(false, nullptr);
}

// @decomp va=0x1403d14a0 symbol=CMatRenderContext_vfunc_39 status=cleaned name=CMatRenderContext::vfunc_39 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_39(void* /*pThis*/, ITextureQueryVTable* pTex)
{
    if (pTex)
    {
        g_nMatEnvMapTexHandle = pTex->GetShaderAPITextureHandle(0);
        return;
    }
    g_nMatEnvMapTexHandle = static_cast<u16>(g_nMatDefaultTexBase + 2u);
}

// @decomp va=0x140441e90 symbol=Pak_LoadSync status=cleaned name=sub_140441e90 subsys=rendering
extern "C" DECOMP_NOINLINE s32 Pak_LoadSync(void* a, void* b, void* c, void* pOut)
{
    s32 nHandle = Mat_PakStartAsync(a, b, c, 0u);
    if (nHandle != -1)
    {
        if (!Mat_PakWaitAsync(nHandle, pOut))
            nHandle = -1;
    }
    return nHandle;
}

// @decomp va=0x1403d46f0 symbol=CMatRenderContext_vfunc_20 status=cleaned name=CMatRenderContext::vfunc_20 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_20(CMatRenderContextState* pThis, s32 nMode)
{
    if (g_nMatActivePassModeGlobal != nMode)
    {
        g_nMatActivePassModeGlobal = nMode;
        Mat_ApplyPassMode();
    }
    pThis->m_nActivePassMode = nMode;
}

// @decomp va=0x1403d2e20 symbol=CMatRenderContext_vfunc_194 status=cleaned name=CMatRenderContext::vfunc_194 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_194(void* /*pThis*/)
{
    Mat_ClearStateInternal();
    Mat_MemSet(g_MatResetTail, 0, 0xB8ull);
    g_nMatResetHead[0] = 0ull;
    g_nMatResetHead[1] = 0ull;
    g_nMatResetHead[2] = 0ull;
    g_nMatResetHeadTail = 0u;
}

// @decomp va=0x1403c9690 symbol=CMaterialSystem_vfunc_137 status=cleaned name=CMaterialSystem::vfunc_137 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_137(void* /*pThis*/, const MatCameraBlock64* pCam)
{
    g_MatCameraBlock = *pCam;
    Mat_UpdateCameraUniforms();
    g_nMatCameraDirtyBits |= 4u;
}

// @decomp va=0x1403c9b00 symbol=CMaterialSystem_vfunc_46 status=cleaned name=CMaterialSystem::vfunc_46 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_46(CMaterialSystemObj* pThis)
{
    s64 nCount = pThis->m_nListenerCount;
    for (u64 i = 0; i < static_cast<u64>(nCount); ++i)
    {
        pThis->m_ppListeners[static_cast<s32>(i)]();
    }
}

// @decomp va=0x1403c2900 symbol=Mat_CompareTexSortEntries status=cleaned name=sub_1403c2900 subsys=rendering
extern "C" DECOMP_NOINLINE s32 Mat_CompareTexSortEntries(const u16* pA, const u16* pB)
{
    MatTexSortEntry24* pTable = g_pMatTexSortTable;
    ITextureQueryVTable* pTexA = pTable[*pA].m_pTexture;
    ITextureQueryVTable* pTexB = pTable[*pB].m_pTexture;
    const char* pszB = pTexB->GetName();
    const char* pszA = pTexA->GetName();
    return Mat_StrCmpI(pszA, pszB);
}

// @decomp va=0x14043e240 symbol=StreamReader_ConsumeBytes status=cleaned name=sub_14043e240 subsys=rendering
extern "C" DECOMP_NOINLINE bool StreamReader_ConsumeBytes(MatStreamReader* pThis, u64* pReq)
{
    u64 nAvail = pThis->m_nRemaining;
    u64 nReq = *pReq;
    if (nReq <= nAvail)
    {
        pThis->m_pCursor += nReq;
        pThis->m_nRemaining = nAvail - nReq;
        *pReq = 0ull;
        return false;
    }
    pThis->m_pCursor += nAvail;
    pThis->m_nRemaining = 0ull;
    *pReq = nReq - nAvail;
    return true;
}

// @decomp va=0x1403ca2d0 symbol=CMaterialSystem_vfunc_187 status=cleaned name=CMaterialSystem::vfunc_187 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_187(CMatSysWithContext* pThis, IMaterialTypeVTable* pMat)
{
    IMatContextBindVTable* pCtx = reinterpret_cast<IMatContextBindVTable*>(&pThis->m_pContextSlot);
    if (pCtx->GetCurrentMaterial() == pMat)
    {
        u8 nType = pMat->GetMaterialType();
        Mat_BindContextMaterial(pCtx, g_ppDefaultMaterialByType[nType], nullptr);
    }
}

// @decomp va=0x140442170 symbol=Pak_HashTableLookup status=cleaned name=sub_140442170 subsys=rendering
extern "C" DECOMP_NOINLINE void* Pak_HashTableLookup(void* pKey)
{
    u32 nSlot = static_cast<u32>(reinterpret_cast<u64>(pKey)) & 0x3FFFFu;
    void* pCur = g_MatPakHashTable.m_Entries[nSlot].m_pKey;
    while (pCur != pKey)
    {
        if (!pCur)
            return nullptr;
        nSlot = (nSlot + 1u) & 0x3FFFFu;
        pCur = g_MatPakHashTable.m_Entries[nSlot].m_pKey;
    }
    return g_MatPakHashTable.m_Entries[nSlot].m_pValue;
}

// @decomp va=0x1403d4250 symbol=CMatRenderContext_vfunc_67 status=cleaned name=CMatRenderContext::vfunc_67 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_67(CMatStateStackCtx* pThis, void* pArg)
{
    pThis->m_Stack[pThis->m_nDepth] = g_MatCurrentState80;
    ++pThis->m_nDepth;
    Mat_ApplyState80(pArg);
}

// @decomp va=0x1403d77b0 symbol=CTexture_vfunc_46 status=cleaned name=CTexture::vfunc_46 subsys=rendering
extern "C" DECOMP_NOINLINE void CTexture_vfunc_46(MatTextureFlagsObj* pThis, s32 nFrame, s16* pPrimary, s16* pSecondary)
{
    u32 nFlags = pThis->m_nFlags;
    if ((nFlags & 0x08800000u) == 0x08800000u)
    {
        *pPrimary = -2;
        *pSecondary = -2;
        return;
    }
    s16* pHandles = pThis->m_pHandles;
    s16 nH0 = pHandles[0];
    *pPrimary = nH0;
    if (nFrame == 0 && pSecondary != nullptr)
    {
        if ((nFlags & 0x10000u) != 0)
        {
            *pSecondary = pHandles[1];
            return;
        }
        s16 nSec = (nH0 == -1) ? -1 : -2;
        if ((nFlags & 0x800000u) != 0)
            nSec = -2;
        *pSecondary = nSec;
    }
}

// @decomp va=0x140439680 symbol=Mat_WaitSlotReady status=cleaned name=sub_140439680 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat_WaitSlotReady(u32 nSlot)
{
    g_pfnMatEnterCS(g_MatSlotCritSec);
    u8* pReady = &g_MatSlotWaitArray[static_cast<u8>(nSlot)].m_bReady;
    while (*pReady == 0)
    {
        g_pfnMatSleepCondVar(g_MatSlotCondVar, g_MatSlotCritSec, 0xFFFFFFFFu, 0u);
    }
    g_pfnMatLeaveCS(g_MatSlotCritSec);
}

// @decomp va=0x140410010 symbol=ShaderAPI_DrawQuadIndexed status=cleaned name=sub_140410010 subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderAPI_DrawQuadIndexed(u32 nFirstQuad, u32 nNumQuads, u32 nBaseVtx, u8 bFlag, void* pArg4)
{
    Mat_DispatchDrawCall(nullptr, nullptr, 0u, bFlag, 0u, nBaseVtx, bFlag, g_pMatQuadDrawTarget, nFirstQuad * 6u, nNumQuads * 6u, 2u, pArg4, 4u, 0ull);
}

// @decomp va=0x14043d350 symbol=Pak_RecordStatEntry status=cleaned name=sub_14043d350 subsys=rendering
extern "C" DECOMP_NOINLINE void Pak_RecordStatEntry(u32 nVal)
{
    if (!g_pMatPakStatBlock)
    {
        g_pMatPakStatBlock = static_cast<MatPakStatBlock*>(g_MatPakAllocator.m_pfnAlloc(&g_MatPakAllocator, 0x11D410ull, 8u));
        g_pMatPakStatBlock->m_nCount = 0u;
        g_pMatPakStatBlock->m_nField04 = 0u;
        g_pMatPakStatBlock->m_nField08 = 0u;
    }
    g_pMatPakStatBlock->m_nEntries[g_pMatPakStatBlock->m_nCount] = nVal;
    ++g_pMatPakStatBlock->m_nCount;
}
