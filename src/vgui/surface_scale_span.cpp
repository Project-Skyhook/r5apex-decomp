#include "vgui/surface_char.h"
#include "tier0/pointer_bits.h"

extern "C" bool Surface_GetEntry_140544e00(CMatSurfObj2*, s32, SurfDrawCharParam*);

// @decomp va=0x140544d70 symbol=CMatSystemSurface_vfunc36 status=cleaned name=CMatSystemSurface::vfunc_36 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc36(CMatSurfObj2* self, s32 id, f32 frac)
{
    if (!self->m_TextColor.a)
        return;
    SurfDrawCharParam entry;
    entry.m_nFlags28 = 0;
    if (!Surface_GetEntry_140544e00(self, id, &entry))
        return;
    entry.m_nAdvance20 = static_cast<s32>(static_cast<f32>(entry.m_nAdvance20) * frac);
    auto* span = entry.m_pVerts08;
    const float x1 = _mm_cvtss_f32(_mm_move_ss(_mm_setzero_ps(), _mm_load_ss(&span[1].x)));
    const float y1 = span[1].y;
    const float x0 = span[0].x;
    const float y0 = span[0].y;
    const float dx = x1 - x0;
    const float dy = y1 - y0;
    const float xLast = dx * frac + x0;
    const float yLast = dy * frac + y0;
    span[1].x = xLast;
    PointerOps::ThroughSimd(span)[1].y = yLast;
    CMatSystemSurface_vfunc135(self, &entry);
}
