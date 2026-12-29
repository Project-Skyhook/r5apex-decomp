// Surface text draw helper

#include "tier0/platform.h"
#include <malloc.h>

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
