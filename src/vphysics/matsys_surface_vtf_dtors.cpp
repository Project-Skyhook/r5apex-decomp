// Material system surface state/text helpers and VTF texture reset/destruction.

#include "tier0/platform.h"
#include <string.h>
#include <malloc.h>

// Wave 10 - Side A physics: CVTFTexture::Reset.


struct IMemAllocW10
{
    virtual void V00();
    virtual void* Alloc(size_t sz);
    virtual void V02();
    virtual void* Realloc(void* p, size_t sz);
    virtual void V04();
    virtual void Free(void* p);
};

extern "C" IMemAllocW10* g_pMemAllocW10;
extern "C" IMemAllocW10* CreateGlobalMemAllocW10();

struct CVTFTextureW10
{
    virtual ~CVTFTextureW10();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void V57();
    virtual void FreeImageData(bool bFree); // +0x1d0

    s32 m_nWidth;              // +0x08
    s32 m_nHeight;             // +0x0c
    s32 m_nDepth;              // +0x10
    s32 m_nFormat;             // +0x14
    s32 m_nMipCount;           // +0x18
    s32 m_nLowResFormat;       // +0x1c
    s32 m_nLowResWidth;        // +0x20
    s32 m_nLowResHeight;       // +0x24
    s32 m_nFlags;              // +0x28
    s32 m_nFrameCount;         // +0x2c
    s32 m_nStartFrame;         // +0x30
    s32 m_pad34;               // +0x34
    s32 m_nBumpScale;          // +0x38
    s32 m_pad3c;               // +0x3c
    float m_vecReflectivity[3];// +0x40
    float m_flBumpScale;       // +0x4c
    s32 m_nFormat2;            // +0x50
    s32 m_nLowResImageSize;    // +0x54
    s32 m_nLowResFmt2;         // +0x58
    s32 m_nLowResW2;           // +0x5c
    s32 m_nLowResH2;           // +0x60
    s32 m_pad64;               // +0x64
    void* m_pLowResData;       // +0x68
    u8 m_pad70[0x20];          // +0x70
    float m_flUnk90;           // +0x90
    float m_flUnk94;           // +0x94
    u8 m_pad98[0x68];          // +0x98
    s32 m_aExt[9];             // +0x100

    // @decomp va=0x1405a11e0 symbol=?Reset@CVTFTextureW10@@QEAAXXZ status=cleaned name=CVTFTexture::vfunc_1 subsys=physics
    DECOMP_NOINLINE void Reset()
    {
        m_nMipCount = 1;
        m_nWidth = 0;
        m_nHeight = 0;
        m_nDepth = 0;
        m_nFormat = 0;
        m_nLowResWidth = 0;
        m_nLowResHeight = 0;
        m_nFlags = 0;
        m_nLowResFormat = -1;
        m_flBumpScale = 1.0f;
        m_nFormat2 = 0;
        m_flUnk90 = -1.0f;
        m_flUnk94 = -1.0f;
        m_vecReflectivity[0] = 1.0f;
        m_vecReflectivity[1] = 1.0f;
        m_vecReflectivity[2] = 1.0f;
        FreeImageData(true);
        m_nBumpScale = 0;
        m_pad3c = 0;
        m_nFrameCount = 0;
        m_nStartFrame = 0;
        m_nLowResFmt2 = -1;
        m_nLowResW2 = 0;
        m_nLowResH2 = 0;
        void* pLow = m_pLowResData;
        if (pLow)
        {
            if (!g_pMemAllocW10)
                g_pMemAllocW10 = CreateGlobalMemAllocW10();
            g_pMemAllocW10->Free(pLow);
            m_pLowResData = nullptr;
        }
        m_nLowResImageSize = 0;
        memset(m_aExt, 0, sizeof(m_aExt));
        m_aExt[0] = 0x24;
    }
};

extern "C" void* KeepVTFResetPtrW10()
{
    auto q = &CVTFTextureW10::Reset;
    return *(void**)&q;
}

// ---------------------------------------------------------------------------

// Physics VTF multi-container destructor


namespace VtfTextureDtorImpl
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;           // +0x00
        s64 m_nAllocationCount; // +0x08
        s64 m_nGrowSize;        // +0x10

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    IMemAlloc* a = g_pMemAlloc;
                    if (!a)
                    {
                        a = CreateGlobalMemAlloc();
                        g_pMemAlloc = a;
                    }
                    a->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    extern "C" const char g_vtbl_5a0f00_a[];
    extern "C" const char g_vtbl_5a0f00_b[];
    extern "C" void (*g_pfn_5a0f00)(void*, bool);
    extern "C" void VTF_ReleaseSlotTables_1405a1570(void* self);

    struct VTFObj5a0f00
    {
        const char* vtbl;     // +0x00
        u8 pad08[0x4C];
        s32 m_nFlag54;        // +0x54
        u8 pad58[0x10];
        void* m_pBuf68;       // +0x68
        UtlMem<u8> m_mem70;   // +0x70
        s32 m_size88;         // +0x88
        u8 pad8c[0x14];
        UtlMem<u8> m_memA0;   // +0xA0
        s32 m_sizeB8;         // +0xB8
        u32 padbc;
        UtlMem<u8> m_memC0;   // +0xC0
        s32 m_sizeD8;         // +0xD8
        u32 paddc;
        UtlMem<u8> m_memE0;   // +0xE0
        s32 m_sizeF8;         // +0xF8
    };
}

namespace VtfTextureDtorImpl {

// @decomp va=0x1405a0f00 symbol=CVTFTexture_Dtor status=cleaned name=CVTFTexture::~CVTFTexture subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_Dtor(VTFObj5a0f00* __restrict self)
{
    self->vtbl = g_vtbl_5a0f00_a;
    g_pfn_5a0f00(self, true);
    if (self->m_nFlag54)
    {
        void* p = self->m_pBuf68;
        MemAlloc()->Free(p);
    }
    self->m_pBuf68 = nullptr;
    self->m_nFlag54 = 0;
    VTF_ReleaseSlotTables_1405a1570(self);
    self->m_sizeF8 = 0;
    self->m_memE0.Purge();
    self->m_memE0.Purge();
    self->m_sizeD8 = 0;
    self->m_memC0.Purge();
    self->m_memC0.Purge();
    self->m_sizeB8 = 0;
    self->m_memA0.Purge();
    self->m_memA0.Purge();
    self->m_size88 = 0;
    self->m_mem70.Purge();
    self->m_mem70.Purge();
    self->vtbl = g_vtbl_5a0f00_b;
}
} // namespace VtfTextureDtorImpl

// ---------------------------------------------------------------------------

// Surface text draw helper


namespace MatSurfTextImpl
{
    struct MatSurfaceStub
    {
        u8 _pad00[0x110];
        s32 m_hFont; // +0x110
    };

    extern "C" void MatSurf_Begin();
    extern "C" void MatSurf_End();
    extern "C" void MatSurf_DrawGlyphs(s32 unused, s32 font, s32 flags, const u16* text, void* buf1, void* buf2, s32 len);

    // @decomp va=0x140544370 symbol=CMatSystemSurface_DrawUnicodeText status=cleaned name=CMatSystemSurface::DrawUnicodeText subsys=physics
    extern "C" DECOMP_NOINLINE void CMatSystemSurface_DrawUnicodeText(MatSurfaceStub* self, s32 font, const u16* text)
    {
        if (!text || text[0] == 0)
            return;
        MatSurf_Begin();
        self->m_hFont = font;
        s32 len = 0;
        while (text[len] != 0)
            len++;
        void* buf1 = _alloca((static_cast<u64>(len) * 4 + 15) & ~15ULL);
        void* buf2 = _alloca((static_cast<u64>(len) * 8 + 15) & ~15ULL);
        MatSurf_DrawGlyphs(len, font, 0, text, buf1, buf2, len);
        MatSurf_End();
    }
}

// ---------------------------------------------------------------------------

// CMatSystemSurface cursor and global state accessors

namespace MatSurfStateImpl
{
    struct SurfaceGlobals
    {
        u8 pad00[0x6C];
        s32 val6C;
    };
    extern SurfaceGlobals* g_pSurfGlobals_141f0b188;
    extern void (*g_pSetCursorFn_14d410ac0)(u32);
}

namespace MatSurfStateImpl {

// @decomp va=0x1405444c0 symbol=CMatSystemSurface_SetCursor status=cleaned name=CMatSystemSurface::SetCursor subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetCursor(void* /*self*/, u16 cursor)
{
    g_pSetCursorFn_14d410ac0(cursor);
}

// @decomp va=0x140544570 symbol=CMatSystemSurface_GetGlobalVal6C status=cleaned name=CMatSystemSurface::vfunc_165 subsys=physics
extern "C" DECOMP_NOINLINE s32 CMatSystemSurface_GetGlobalVal6C()
{
    return g_pSurfGlobals_141f0b188->val6C;
}
} // namespace MatSurfStateImpl