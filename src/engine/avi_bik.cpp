// Source Engine: AVI & Bink video material/channel subsystem (CAvi, CAVIMaterial, CBik)

#include "tier0/pointer_bits.h"
#include "tier0/sized_delete.h"

// ============================================================================
// Interfaces & Data Structures
// ============================================================================

struct IMaterial
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void DecrementReferenceCount() = 0; // +0x68
};

struct ITexture
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    virtual void ReleaseReference(int n) = 0;   // +0x78
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void DeleteIfUnreferenced() = 0;    // +0xf0
};

struct IMaterialSystem;

struct IBikInterface
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void Pause(u16 hMaterial) = 0;           // +0x1d0
    virtual void Unpause(u16 hMaterial) = 0;         // +0x1d8
    virtual bool IsPaused(u16 hMaterial) = 0;        // +0x1e0
    virtual bool IsFinished(u16 hMaterial) = 0;      // +0x1e8
    virtual bool IsAudioEnabled(u16 hMaterial) = 0;  // +0x1f0
};

template <typename T>
struct LinkedListNode_t
{
    T   m_Element;  // +0x00
    u16 m_Previous; // +0x08
    u16 m_Next;     // +0x0A
    u32 m_Pad;      // +0x0C
};

template <typename T>
struct LinkedList_t
{
    LinkedListNode_t<T>* m_pElements; // +0x00
    u64                  m_nAlloc;    // +0x08
    u64                  m_nGrow;     // +0x10
    u16                  m_Head;      // +0x18
    u16                  m_Tail;      // +0x1A
    u16                  m_FirstFree; // +0x1C
    u16                  m_Count;     // +0x1E
    u8                   m_Pad[0x10]; // +0x20..+0x2F
};

struct CAVIMaterial
{
    void**     m_vtable;      // +0x00
    IMaterial* m_pMaterial;   // +0x08
    bool       m_bUnownedMat; // +0x10
    u8         m_pad11[7];    // +0x11
    ITexture*  m_pTexture;    // +0x18
    u8         m_pad20[0x78]; // +0x20..+0x97
};

struct CAvi
{
    void** m_vtable; // +0x00
};

struct BinkHandle_t
{
    u8  m_pad00[0x154];
    int m_nPaused; // +0x154
};

struct BinkPlaneSet_t
{
    void* m_pY;       // +0x00
    u32   m_pad08;    // +0x08
    u32   m_nYPitch;  // +0x0C
    void* m_pCr;      // +0x10
    u32   m_pad18;    // +0x18
    u32   m_nCrPitch; // +0x1C
    void* m_pCb;      // +0x20
    u32   m_pad28;    // +0x28
    u32   m_nCbPitch; // +0x2C
    void* m_pA;       // +0x30
    u32   m_pad38;    // +0x38
    u32   m_nAPitch;  // +0x3C
};

struct CBikMaterial
{
    IMaterial*     m_pMaterial;      // +0x00
    u8             m_pad08[0x28];    // +0x08
    BinkHandle_t*  m_pBink;          // +0x30
    u8             m_pad38[0x14];    // +0x38
    u32            m_nCurrentBuffer; // +0x4C
    BinkPlaneSet_t m_Buffers[2];     // +0x50..+0xCF
    u32            m_nBinkFlags;     // +0xD0
    int            m_nWidth;         // +0xD4
    int            m_nHeight;        // +0xD8
    u8             m_padDC[4];
    s32            m_readIndex;
    s32            m_writeIndex;
    double         m_flTimeOffset;   // +0xE8
    double         m_flPauseTime;
    u8             m_padF8;
    bool           m_active;
    u8             m_padFA;
    bool           m_finished;
    u8             m_padFC[0x6C];
    u8             m_pauseLock[0x28];
    u8             m_playbackLock[0x28];
};

struct CBikRuiSlot
{
    int m_nChannel; // +0x00
};

struct BinkChannel_t
{
    u32  m_nChannelIdx;  // +0x000
    char m_szName[0x104];// +0x004
    u16  m_hBikMaterial; // +0x108
    u8   m_bLoop;        // +0x10A
    u8   m_nFlags;       // +0x10B
    u8   m_pad10C[0x32]; // +0x10C
    u8   m_bPaused;      // +0x13E
    u8   m_pad13F;       // +0x13F
    u8   m_TexY[0x178];  // +0x140
    u8   m_TexCr[0x178]; // +0x2B8
    u8   m_TexCb[0x178]; // +0x430
    u8   m_TexA[0x178];  // +0x5A8
    u8   m_pad720[0x90]; // +0x720..+0x7AF
};

struct CBik
{
    void**                      m_vtable;       // +0x00
    LinkedList_t<CBikMaterial*> m_BIKMaterials; // +0x08
    LinkedList_t<CBikRuiSlot*>  m_BIKRuiSlots;  // +0x38
    u8                          m_pad68[0x20];  // +0x68
    BinkChannel_t               m_Channels[10]; // +0x88
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern IMaterialSystem* g_pMaterialSystem;
extern IBikInterface*   g_pBikGlobal;
extern bool             g_bBinkNoDevice;
extern void*            g_ITextureRegeneratorVtable;

extern void BikRuiSlot_Unbind(CBikRuiSlot* pSlot);
extern void BikRuiSlot_Bind(CBikRuiSlot* pSlot);
extern void BikChannel_Stop(BinkChannel_t* pChannel);
extern void BikMaterial_UpdateVolume(CBikMaterial* pMat);

extern __declspec(dllimport) int  __stdcall BinkSetSoundSystem(void* openFn, void* param);
extern __declspec(dllimport) void __stdcall BinkOpenWaveOut();
extern __declspec(dllimport) void __stdcall BinkOpenDirectSound();
extern __declspec(dllimport) void __stdcall BinkOpenMiles();
extern __declspec(dllimport) void __stdcall BinkOpenXAudio2();
}

static DECOMP_FORCEINLINE bool MatchExactStringN(const char* a, const char* b, intp count)
{
    while (count > 0)
    {
        u8 ca = (u8)*a;
        --count;
        if (ca != (u8)*b)
            return false;
        if (!ca)
            return true;
        ++a;
        ++b;
    }
    return true;
}

// ============================================================================
// Texture regenerators & AVI material destructors / interface queries
// ============================================================================

// @decomp va=0x1402a93f0 symbol=ITextureRegenerator_VectorDtor status=cleaned name=ITextureRegenerator::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* ITextureRegenerator_VectorDtor(void** self, u32 flags)
{
    *self = &g_ITextureRegeneratorVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x1402ad3f0 symbol=CCheckerboardTexture_VectorDtor status=cleaned name=CCheckerboardTexture::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CCheckerboardTexture_VectorDtor(void** self, u32 flags)
{
    *self = &g_ITextureRegeneratorVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x18);
    }
    return self;
}

// @decomp va=0x1402aa7b0 symbol=CAVIMaterial_VectorDtor status=cleaned name=CAVIMaterial::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CAVIMaterial_VectorDtor(CAVIMaterial* self, u32 flags)
{
    if (self->m_pTexture && g_pMaterialSystem)
    {
        self->m_pTexture->ReleaseReference(-1);
        self->m_pTexture->DeleteIfUnreferenced();
        self->m_pTexture = NULL;
    }
    if (self->m_pMaterial && g_pMaterialSystem)
    {
        if (!self->m_bUnownedMat)
        {
            self->m_pMaterial->DecrementReferenceCount();
        }
        self->m_pMaterial = NULL;
    }
    self->m_vtable = &g_ITextureRegeneratorVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x98);
    }
    return self;
}

// @decomp va=0x1402abcd0 symbol=CAvi_QueryInterface status=cleaned name=CAvi::QueryInterface subsys=engine_core
extern "C" DECOMP_NOINLINE void* CAvi_QueryInterface(CAvi* self, const char* pInterfaceName)
{
    if (MatchExactStringN(pInterfaceName, "VAvi001", 8))
    {
        return self;
    }
    return NULL;
}

// ============================================================================
// CBik video system methods
// ============================================================================

// @decomp va=0x1402b08f0 symbol=CBik_QueryInterface status=cleaned name=CBik::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CBik_QueryInterface(CBik* self, const char* pInterfaceName)
{
    if (MatchExactStringN(pInterfaceName, "VBik001", 8))
    {
        return self;
    }
    return NULL;
}

// @decomp va=0x1402b0e70 symbol=CBik_UnbindRuiSlot status=cleaned name=CBik::vfunc_11 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_UnbindRuiSlot(CBik* self, u16 hSlot)
{
    if (hSlot == 0xFFFF)
        return;
    BikRuiSlot_Unbind(self->m_BIKRuiSlots.m_pElements[hSlot].m_Element);
}

// @decomp va=0x1402b0e90 symbol=CBik_BindRuiSlot status=cleaned name=CBik::vfunc_12 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_BindRuiSlot(CBik* self, u16 hSlot)
{
    if (hSlot == 0xFFFF)
        return;
    BikRuiSlot_Bind(self->m_BIKRuiSlots.m_pElements[hSlot].m_Element);
}

// @decomp va=0x1402b0f60 symbol=CBik_DetachRuiSlot status=cleaned name=CBik::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_DetachRuiSlot(CBik* self, u16 hSlot)
{
    if (hSlot == 0xFFFF)
        return;
    CBikRuiSlot* pSlot = self->m_BIKRuiSlots.m_pElements[hSlot].m_Element;
    if (pSlot->m_nChannel >= 0)
    {
        pSlot->m_nChannel = -1;
        BikRuiSlot_Unbind(pSlot);
    }
}

// @decomp va=0x1402b11c0 symbol=CBik_StopChannel status=cleaned name=CBik::vfunc_18 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_StopChannel(CBik* self, u32 nChannel)
{
    if (nChannel <= 9)
    {
        BikChannel_Stop(&self->m_Channels[nChannel]);
    }
}

// @decomp va=0x1402b11e0 symbol=CBik_PauseChannel status=cleaned name=CBik::vfunc_19 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_PauseChannel(CBik* self, u32 nChannel)
{
    if (nChannel > 9)
        return;
    BinkChannel_t* pChan = &self->m_Channels[nChannel];
    u16 hMat = pChan->m_hBikMaterial;
    if (hMat != 0xFFFF && pChan->m_nFlags == 0)
    {
        pChan->m_bPaused = 1;
        g_pBikGlobal->Pause(hMat);
    }
}

// @decomp va=0x1402b1230 symbol=CBik_UnpauseChannel status=cleaned name=CBik::vfunc_20 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_UnpauseChannel(CBik* self, u32 nChannel)
{
    if (nChannel > 9)
        return;
    BinkChannel_t* pChan = &self->m_Channels[nChannel];
    u16 hMat = pChan->m_hBikMaterial;
    if (hMat != 0xFFFF && pChan->m_nFlags == 0)
    {
        pChan->m_bPaused = 0;
        g_pBikGlobal->Unpause(hMat);
    }
}

// @decomp va=0x1402b14f0 symbol=CBik_IsChannelActive status=cleaned name=CBik::vfunc_22 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_IsChannelActive(CBik* self, u32 nChannel)
{
    BinkChannel_t* pChan = &self->m_Channels[nChannel];
    return pChan->m_hBikMaterial != 0xFFFF && pChan->m_nFlags == 0;
}

// @decomp va=0x1402b1590 symbol=CBik_IsChannelPaused status=cleaned name=CBik::vfunc_24 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_IsChannelPaused(CBik* self, u32 nChannel)
{
    BinkChannel_t* pChan = &self->m_Channels[nChannel];
    u16 hMat = pChan->m_hBikMaterial;
    if (hMat != 0xFFFF && pChan->m_nFlags == 0)
    {
        return g_pBikGlobal->IsPaused(hMat);
    }
    return false;
}

// @decomp va=0x1402b15d0 symbol=CBik_IsChannelFinished status=cleaned name=CBik::vfunc_25 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_IsChannelFinished(CBik* self, u32 nChannel)
{
    BinkChannel_t* pChan = &self->m_Channels[nChannel];
    u16 hMat = pChan->m_hBikMaterial;
    if (hMat != 0xFFFF && pChan->m_nFlags == 0)
    {
        return g_pBikGlobal->IsFinished(hMat);
    }
    return false;
}

// @decomp va=0x1402b1610 symbol=CBik_IsChannelAudioEnabled status=cleaned name=CBik::vfunc_26 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_IsChannelAudioEnabled(CBik* self, u32 nChannel)
{
    BinkChannel_t* pChan = &self->m_Channels[nChannel];
    u16 hMat = pChan->m_hBikMaterial;
    if (hMat != 0xFFFF && pChan->m_nFlags == 0)
    {
        return g_pBikGlobal->IsAudioEnabled(hMat);
    }
    return false;
}

// @decomp va=0x1402b1b70 symbol=CBik_GetChannelTextures status=cleaned name=CBik::vfunc_32 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_GetChannelTextures(CBik* self, u8 nChannel, void** pY, void** pCr, void** pCb, void** pA)
{
    if (nChannel >= 10)
        return;

    BinkChannel_t* pChan = &self->m_Channels[nChannel];
    if (pChan->m_hBikMaterial == 0xFFFF || (pChan->m_nFlags & 1))
    {
        *pY = NULL;
        *pCr = NULL;
        *pCb = NULL;
        *pA = NULL;
        return;
    }
    *pY = pChan->m_TexY;
    *pCr = pChan->m_TexCr;
    *pCb = pChan->m_TexCb;
    *pA = pChan->m_TexA;
}

// @decomp va=0x1402b1c20 symbol=CBik_OffsetStartTime status=cleaned name=CBik::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_OffsetStartTime(CBik* self, u16 hMaterial, double flDelta)
{
    if (hMaterial == 0xFFFF)
        return false;
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    pMat->m_flTimeOffset -= flDelta;
    return true;
}

// @decomp va=0x1402b1cd0 symbol=CBik_GetMaterial status=cleaned name=CBik::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE IMaterial* CBik_GetMaterial(CBik* self, u16 hMaterial)
{
    if (hMaterial != 0xFFFF)
        return self->m_BIKMaterials.m_pElements[hMaterial].m_Element->m_pMaterial;
    return NULL;
}

// @decomp va=0x1402b1df0 symbol=CBik_GetFrameSize status=cleaned name=CBik::vfunc_38 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_GetFrameSize(CBik* self, u16 hMaterial, int* pWidth, int* pHeight)
{
    if (hMaterial != 0xFFFF)
    {
        CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
        *pWidth = pMat->m_nWidth;
        *pHeight = pMat->m_nHeight;
        return;
    }
    *pHeight = 1;
    *pWidth = 1;
}

// @decomp va=0x1402b1eb0 symbol=CBik_GetYPlane status=cleaned name=CBik::vfunc_43 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CBik_GetYPlane(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_pY;
}

// @decomp va=0x1402b1ed0 symbol=CBik_GetYPitch status=cleaned name=CBik::vfunc_44 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 CBik_GetYPitch(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_nYPitch;
}

// @decomp va=0x1402b1ef0 symbol=CBik_GetCrPlane status=cleaned name=CBik::vfunc_45 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CBik_GetCrPlane(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_pCr;
}

// @decomp va=0x1402b1f10 symbol=CBik_GetCrPitch status=cleaned name=CBik::vfunc_46 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 CBik_GetCrPitch(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_nCrPitch;
}

// @decomp va=0x1402b1f30 symbol=CBik_GetCbPlane status=cleaned name=CBik::vfunc_47 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CBik_GetCbPlane(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_pCb;
}

// @decomp va=0x1402b1f50 symbol=CBik_GetCbPitch status=cleaned name=CBik::vfunc_48 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 CBik_GetCbPitch(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_nCbPitch;
}

// @decomp va=0x1402b1f70 symbol=CBik_GetAPlane status=cleaned name=CBik::vfunc_49 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CBik_GetAPlane(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_pA;
}

// @decomp va=0x1402b1f90 symbol=CBik_GetAPitch status=cleaned name=CBik::vfunc_50 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 CBik_GetAPitch(CBik* self, u16 hMaterial)
{
    CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
    return pMat->m_Buffers[pMat->m_nCurrentBuffer].m_nAPitch;
}

// @decomp va=0x1402b20e0 symbol=CBik_SetDirectSoundDevice status=cleaned name=CBik::vfunc_55 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_SetDirectSoundDevice(CBik* /*self*/, void* pDevice)
{
    g_bBinkNoDevice = false;
    return BinkSetSoundSystem((void*)BinkOpenDirectSound, pDevice) != 0;
}

// @decomp va=0x1402b2110 symbol=CBik_SetMilesSoundDevice status=cleaned name=CBik::vfunc_56 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_SetMilesSoundDevice(CBik* /*self*/, void* pDevice)
{
    if (!pDevice)
    {
        g_bBinkNoDevice = true;
        return BinkSetSoundSystem((void*)BinkOpenWaveOut, NULL) != 0;
    }
    g_bBinkNoDevice = false;
    return BinkSetSoundSystem((void*)BinkOpenMiles, pDevice) != 0;
}

// @decomp va=0x1402b2160 symbol=CBik_SetXAudio2Device status=cleaned name=CBik::vfunc_57 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_SetXAudio2Device(CBik* /*self*/, void* pDevice)
{
    if (!pDevice)
    {
        g_bBinkNoDevice = true;
        return BinkSetSoundSystem((void*)BinkOpenWaveOut, NULL) != 0;
    }
    g_bBinkNoDevice = false;
    return BinkSetSoundSystem((void*)BinkOpenXAudio2, pDevice) != 0;
}

// @decomp va=0x1402b2320 symbol=CBik_IsPaused status=cleaned name=CBik::vfunc_60 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_IsPaused(CBik* self, u16 hMaterial)
{
    if (hMaterial == 0xFFFF)
        return false;
    return self->m_BIKMaterials.m_pElements[hMaterial].m_Element->m_pBink->m_nPaused != 0;
}

namespace
{
extern "C" void (*EnterCriticalSection_1412969C0)(void*);
extern "C" void (*LeaveCriticalSection_1412969B0)(void*);

struct PlaybackLock
{
    void* section;
    explicit FORCEINLINE PlaybackLock(void* lock) : section(lock)
    {
        EnterCriticalSection_1412969C0(section);
    }
    FORCEINLINE ~PlaybackLock()
    {
        LeaveCriticalSection_1412969B0(section);
    }
};
}

// @decomp va=0x1402ade70 symbol=CheckPlayback_1402ADE70 status=cleaned name=CBikMaterial::CheckPlayback subsys=engine_core
extern "C" DECOMP_NOINLINE bool CheckPlayback_1402ADE70(CBikMaterial* material)
{
    PlaybackLock lock(material->m_playbackLock);
    if (material->m_finished)
        goto finished;
    if (material->m_writeIndex != material->m_readIndex)
        return false;
    if (!material->m_active)
        goto finished;
    return false;
finished:
    return true;
}

// @decomp va=0x1402b2350 symbol=CBik_CheckPlayback_1402B2350 status=cleaned name=CBik::CheckPlayback subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_CheckPlayback_1402B2350(CBik* self, u16 hMaterial)
{
    if (hMaterial == 0xFFFF)
        return false;
    auto* slot = PointerOps::ThroughCarry(self->m_BIKMaterials.m_pElements + hMaterial);
    return CheckPlayback_1402ADE70(slot->m_Element);
}

// @decomp va=0x1402b2960 symbol=CBik_UpdateVolume status=cleaned name=CBik::vfunc_69 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_UpdateVolume(CBik* self, u16 hMaterial)
{
    if (hMaterial == 0xFFFF)
        return;
    BikMaterial_UpdateVolume(self->m_BIKMaterials.m_pElements[hMaterial].m_Element);
}

// @decomp va=0x1402b2980 symbol=CBik_HasAlphaOrLoop status=cleaned name=CBik::vfunc_70 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_HasAlphaOrLoop(CBik* self, u16 hMaterial)
{
    if (hMaterial != 0xFFFF)
    {
        CBikMaterial* pMat = self->m_BIKMaterials.m_pElements[hMaterial].m_Element;
        if (pMat->m_pBink)
            return (pMat->m_nBinkFlags & 0x04002000) != 0;
    }
    return false;
}

static_assert(offsetof(CBikMaterial, m_pauseLock) == 0x168, "Pause timing lock");
static_assert(offsetof(CBikMaterial, m_playbackLock) == 0x190, "Playback state lock");

extern "C" double Plat_FloatTime_140466C00();
extern "C" __declspec(dllimport) int BinkPause(BinkHandle_t*, int);

// @decomp va=0x1402b2210 symbol=CBik_Pause_1402B2210 status=cleaned name=CBik::Pause subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_Pause_1402B2210(CBik* self, u16 handle)
{
    if (handle == 0xffff)
        return;

    CBikMaterial* material = self->m_BIKMaterials.m_pElements[handle].m_Element;
    PlaybackLock lock(material->m_pauseLock);
    BinkHandle_t* decoder = material->m_pBink;
    if (!decoder->m_nPaused)
    {
        material->m_flPauseTime = Plat_FloatTime_140466C00();
        decoder = material->m_pBink;
    }
    BinkPause(decoder, 1);
}

// @decomp va=0x1402b2290 symbol=CBik_Resume_1402B2290 status=cleaned name=CBik::Resume subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_Resume_1402B2290(CBik* self, u16 handle)
{
    if (handle == 0xffff)
        return;

    CBikMaterial* material = self->m_BIKMaterials.m_pElements[handle].m_Element;
    PlaybackLock lock(material->m_pauseLock);
    BinkHandle_t* decoder = material->m_pBink;
    if (decoder->m_nPaused)
    {
        const double interval = Plat_FloatTime_140466C00() - material->m_flPauseTime;
        decoder = material->m_pBink;
        material->m_flPauseTime = 0.0;
        material->m_flTimeOffset += interval;
    }
    BinkPause(decoder, 0);
}
