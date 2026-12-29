// @decomp-flags /d2SSAOptimizer-
// VGUI scheme font lookup helper requiring /d2SSAOptimizer-.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;

namespace AgW5dVguiNoSSA {

struct SchemeEntry_vn {
    u16 m_pad00;
    u16 m_sym;
    u16 m_flags;
}; // size 6

struct Scheme_vn {
    u8 pad00[0xA8];
    SchemeEntry_vn* m_pEntriesA8; // +0xA8
    u8 padB0[0x10];
    s32 m_nCountC0;               // +0xC0
};

extern "C" {
    void* g_pSymTable_vn;
    void Sym_Init_47fdc0_vn();
    const char* Sym_Lookup_33d690_vn(void* table, u16* sym);
}

} // namespace AgW5dVguiNoSSA

using namespace AgW5dVguiNoSSA;

// @decomp va=0x140526d40 size=131 status=cleaned symbol=CScheme__GetFontName_vn
extern "C" DECOMP_NOINLINE const char* CScheme__GetFontName_vn(Scheme_vn* self, const u32* fontId) {
    for (s32 i = self->m_nCountC0 - 1; i >= 0; --i) {
        if ((self->m_pEntriesA8[i].m_flags & 0x7FFFu) == *fontId) {
            u16 sym = self->m_pEntriesA8[i].m_sym;
            Sym_Init_47fdc0_vn();
            return Sym_Lookup_33d690_vn(g_pSymTable_vn, &sym);
        }
    }
    return "<Unknown font>";
}
