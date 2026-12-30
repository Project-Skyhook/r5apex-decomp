// @decomp-flags /fp:precise
#include "mathlib/fast_sincos.h"
#include <intrin.h>

namespace
{
struct AngleEntity
{
    byte pad[0x58];
    s16 edictIndex;
    byte gap[0x630 - 0x5a];
    float cosine;
};

struct ServerGlobals
{
    byte pad[0x78];
    s16* edictFlags;
};
}

extern "C" ServerGlobals* g_Globals_14D4EC368;

// @decomp va=0x140d08690 size=288 symbol=SetAngleCosine_140D08690 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAngleCosine_140D08690(AngleEntity* self, float degrees)
{
    float cosine = _mm_cvtss_f32(MathLib::FastSinCos(degrees * 0.01745329238474369f));
    if (self->cosine != cosine)
    {
        s16 index = self->edictIndex;
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->edictFlags + index + 32, 0x200);
        self->cosine = cosine;
    }
}
