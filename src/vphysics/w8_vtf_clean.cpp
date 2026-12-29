// @decomp-flags /fp:precise
// VTF texture mip alpha helper

#include "tier0/platform.h"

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
