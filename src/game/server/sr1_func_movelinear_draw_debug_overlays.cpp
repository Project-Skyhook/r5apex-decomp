// @decomp-flags /fp:precise
// CFuncMoveLinear::DrawDebugTextOverlays implementation.
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

extern "C" void sub_14047CBE0(char* buf, int maxLen, const char* fmt, ...);
extern "C" void sub_140CE53E0(void* ent, int line, const char* text, float duration, int r, int g, int b, int a);
extern "C" int sub_140CE5C70(void* ent);

struct CFuncMoveLinear_Debug
{
    u8 _pad0[0x554];
    Vector m_vecLocalOrigin; // 0x554
    u8 _pad560[0x80];
    u32 m_debugOverlays;     // 0x5E0
    u8 _pad5E4[0x53C];
    Vector m_vecPos1;        // 0xB20
    Vector m_vecPos2;        // 0xB2C
    u8 _padB38[0x2C];
    Vector m_vecTarget;      // 0xB64
};

// @decomp va=0x140d539d0 symbol=CFuncMoveLinear_DrawDebugTextOverlays status=cleaned name=CFuncMoveLinear::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE int CFuncMoveLinear_DrawDebugTextOverlays(CFuncMoveLinear_Debug* self)
{
    int line = sub_140CE5C70(self);
    if (self->m_debugOverlays & 1)
    {
        char buffer[512];
        float dx = self->m_vecPos1.x - self->m_vecPos2.x;
        float dy = self->m_vecPos1.y - self->m_vecPos2.y;
        float dz = self->m_vecPos1.z - self->m_vecPos2.z;
        float totalDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((dy * dy) + (dx * dx) + (dz * dz))));

        float cdx = self->m_vecPos1.x - self->m_vecLocalOrigin.x;
        float cdy = self->m_vecPos1.y - self->m_vecLocalOrigin.y;
        float cdz = self->m_vecPos1.z - self->m_vecLocalOrigin.z;
        float curDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((cdy * cdy) + (cdx * cdx) + (cdz * cdz))));
        sub_14047CBE0(buffer, 512, "Current Pos: %3.3f", curDist / totalDist);
        sub_140CE53E0(self, line, buffer, 0.0f, 255, 255, 255, 255);
        ++line;

        float tdx = self->m_vecPos1.x - self->m_vecTarget.x;
        float tdy = self->m_vecPos1.y - self->m_vecTarget.y;
        float tdz = self->m_vecPos1.z - self->m_vecTarget.z;
        float tgtDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((tdy * tdy) + (tdx * tdx) + (tdz * tdz))));
        sub_14047CBE0(buffer, 512, "Target Pos: %3.3f", tgtDist / totalDist);
        sub_140CE53E0(self, line, buffer, 0.0f, 255, 255, 255, 255);
        ++line;
    }
    return line;
}
