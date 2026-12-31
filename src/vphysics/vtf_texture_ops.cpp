// @decomp-flags /fp:precise
// VTF texture post-processing, mip alpha assignment, and material frame selection.

#include "tier0/platform.h"
#include <cstring>

// Material system surface and VTF texture post-process helpers

namespace PhysMatVtfImpl
{
    struct IMaterialFull
    {
        void** vtbl;
        FORCEINLINE s32 GetNumAnimationFrames()
        {
            return reinterpret_cast<s32(*)(IMaterialFull*)>(vtbl[0x38 / 8])(this);
        }
        FORCEINLINE s16 FindVarFast(const char* name, u32* token)
        {
            return reinterpret_cast<s16(*)(IMaterialFull*, const char*, s32, u32*)>(vtbl[0x328 / 8])(this, name, 0, token);
        }
        FORCEINLINE void SetFrame(u16 idx, s32 frame)
        {
            reinterpret_cast<void(*)(IMaterialFull*, u32, s32)>(vtbl[0x3B0 / 8])(this, idx, frame);
        }
    };

    struct MatSystem
    {
        void** vtbl;
        FORCEINLINE IMaterialFull* GetMaterial(s32 id)
        {
            return reinterpret_cast<IMaterialFull*(*)(MatSystem*, s32)>(vtbl[0x38 / 8])(this, id);
        }
    };
    extern MatSystem g_pMatSystem_141f0b080;

    struct CVTFHeaderData
    {
        u32 size;
        u32 flags;
        u8 data[0x1c];
    };
    static_assert(sizeof(CVTFHeaderData) == 0x24, "VTF header data size");

    extern "C" void* Copy_14119E100(void*, const void*, size_t);

    struct CVTFTexture
    {
        void** vtbl;
        u8 pad08[0xF8];
        CVTFHeaderData header; // +0x100

        FORCEINLINE bool CallBool(u32 off)
        {
            return reinterpret_cast<bool(*)(CVTFTexture*)>(vtbl[off / 8])(this);
        }
        FORCEINLINE void CallVoid(u32 off)
        {
            reinterpret_cast<void(*)(CVTFTexture*)>(vtbl[off / 8])(this);
        }
        FORCEINLINE void CallInt(u32 off, s32 v)
        {
            reinterpret_cast<void(*)(CVTFTexture*, s32)>(vtbl[off / 8])(this, v);
        }
    };
}

namespace PhysMatVtfImpl {

// @decomp va=0x1405499e0 symbol=CMatSystemSurface_SetMaterialFrame status=cleaned name=CMatSystemSurface::SetMaterialFrame subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetMaterialFrame(
    void* /*self*/, s32 id, s32 frame, u32* token)
{
    IMaterialFull* mat = g_pMatSystem_141f0b080.GetMaterial(id);
    if (!mat)
        return;
    s32 numFrames = mat->GetNumAnimationFrames();
    if (!numFrames)
        return;
    s16 idx = mat->FindVarFast("$frame", token);
    if (idx == -1)
        return;
    mat->SetFrame(static_cast<u16>(idx), frame % numFrames);
}

// @decomp va=0x1405a5810 symbol=CVTFTexture_PostProcess status=cleaned name=CVTFTexture::PostProcess subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_PostProcess(
    CVTFTexture* self, bool b1, s32 n, bool b2, bool b3)
{
    if (self->CallBool(0xF8))
    {
        if (b2)
            self->CallVoid(0x178);
        if (b1)
            self->CallInt(0x168, n);
    }
    self->CallVoid(0x1F0);
    if (!b3)
        self->CallVoid(0x180);
    if (self->header.flags & 0x1000)
        self->CallVoid(0x188);
    if (self->header.flags & 0x10000)
        self->CallVoid(0x190);
    self->CallVoid(0x198);
    self->CallVoid(0x1A0);
}

// @decomp va=0x1405a58e0 symbol=CVTFTexture_SetHeaderData status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_SetHeaderData(CVTFTexture* self, const u32* src)
{
    memset(&self->header, 0, sizeof(self->header));
    const u32 size = *src;
    const u32 capacity = sizeof(self->header);
    if (size > sizeof(self->header))
        Copy_14119E100(&self->header, src, capacity);
    else
        Copy_14119E100(&self->header, src, size);
    self->header.size = capacity;
}

} // namespace PhysMatVtfImpl

// ---------------------------------------------------------------------------

// VTF texture mip alpha helper


namespace VtfMipAlphaImpl
{
    struct CVTFTexture
    {
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual void V08();
        virtual void V09();
        virtual void V10();
        virtual void V11();
        virtual void V12();
        virtual void V13();
        virtual void V14();
        virtual void V15();
        virtual void V16();
        virtual void V17();
        virtual void V18();
        virtual void V19();
        virtual void V20();
        virtual void V21();
        virtual void V22();
        virtual void V23();
        virtual void V24();
        virtual void V25();
        virtual void V26();
        virtual void V27();
        virtual void V28();
        virtual void V29();
        virtual void V30();
        virtual void V31();
        virtual void V32();
        virtual void V33();
        virtual void V34();
        virtual void ComputeMipLevelDimensions(s32 mipLevel, s32* pW, s32* pH, s32* pD); // +0x118 (slot 35)
        virtual void V36();
        virtual void V37();
        virtual void V38();
        virtual void V39();
        virtual void V40();
        virtual u8* ImageData(s32 frame, s32 face, s32 mipLevel); // +0x148 (slot 41)

        u8 _pad08[0x18];
        s32 m_nMipCount;   // +0x20
        s32 m_nFaceCount;  // +0x24
        s32 m_nFrameCount; // +0x28

        DECOMP_NOINLINE void SetAlphaToMipLevel();
    };

    // @decomp va=0x1405a50f0 symbol=?SetAlphaToMipLevel@CVTFTexture@VtfMipAlphaImpl@@QEAAXXZ status=cleaned name=CVTFTexture::SetAlphaToMipLevel subsys=physics
    void CVTFTexture::SetAlphaToMipLevel()
    {
        for (s32 mip = 0; mip < m_nMipCount; mip++)
        {
            s32 w, h, d;
            ComputeMipLevelDimensions(mip, &w, &h, &d);
            s32 count = w * h * d;
            u8 alpha = static_cast<u8>((1.0f / static_cast<f32>(1 << mip)) * 255.0f);
            for (s32 frame = 0; frame < m_nFrameCount; frame++)
            {
                for (s32 face = 0; face < m_nFaceCount; face++)
                {
                    u8* pData = ImageData(frame, face, mip);
                    u8* pEnd = pData + count * 4;
                    while (pData < pEnd)
                    {
                        pData[3] = alpha;
                        pData += 4;
                    }
                }
            }
        }
    }
}
