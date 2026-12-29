// CWin32Surface font character metrics lookup (non-LTCG).

#include <stdint.h>
#include "tier0/platform.h"

typedef int32_t s32;

namespace AgW5fVguiWin32Surf {

struct VirtualObj {
    void** vtbl;
};

struct FontRange {
    s32 low;
    s32 high;
    VirtualObj* pFont;
}; // 0x10

struct FontInfo {
    FontRange* m_pRanges;
    uint8_t pad08[0x10];
    s32 m_nRanges;       // +0x18
    uint32_t pad1C;
    s32 m_nDefault;      // +0x20
    uint8_t pad24[0x0C];
}; // 0x30

extern "C" FontInfo* g_pFonts_w5f;

} // namespace AgW5fVguiWin32Surf

using namespace AgW5fVguiWin32Surf;

// @decomp va=0x1405186f0 size=156 status=cleaned symbol=CWin32Surface__vfunc_91_w5f
extern "C" DECOMP_NOINLINE void CWin32Surface__vfunc_91_w5f(void*, s32 font, s32 ch, s32* a, s32* b, s32* c) {
    FontInfo* info = &g_pFonts_w5f[font];
    for (s32 i = 0; i < info->m_nRanges; ++i) {
        if (ch >= info->m_pRanges[i].low && ch <= info->m_pRanges[i].high) {
            VirtualObj* sub = info->m_pRanges[i].pFont;
            if (sub) {
                reinterpret_cast<void (*)(VirtualObj*, s32, s32*, s32*, s32*)>(sub->vtbl[0x28 / 8])(sub, ch, a, b, c);
                return;
            }
            break;
        }
    }
    *c = 0;
    *a = 0;
    *b = g_pFonts_w5f[font].m_nDefault;
}
