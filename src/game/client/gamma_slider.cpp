#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/strformat.h"

namespace
{
struct ClientEngine
{
    struct Methods
    {
        void* reserved[0xb8 / 8];
        void (*Command)(ClientEngine*, const char*);
    }* methods;
};
extern "C" ClientEngine* g_ClientEngine_14D415040;
}

// @decomp va=0x140789090 symbol=ApplyGammaSlider_140789090 status=cleaned name=ApplyGammaSlider subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyGammaSlider_140789090(float slider)
{
    char command[256];
    const float low = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(slider), _mm_set_ss(0.0f)));
    const float value = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(low), _mm_set_ss(1.f)));
    Format_14047CBE0(command, sizeof(command), "mat_gamma %f", 1.75f - value * 1.5f);
    g_ClientEngine_14D415040->methods->Command(g_ClientEngine_14D415040, command);
}
