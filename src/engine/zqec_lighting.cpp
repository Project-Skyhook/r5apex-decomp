// Engine client: decodes packed lighting vectors.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" unsigned FindLightingIndex_140256720(const void *, int *, u16 *);
extern "C" void DecodePackedVectors_140256B70(unsigned, float, float *);
extern "C" void ApplyLighting_140201630(const void *, float *);

// @decomp va=0x140201870 symbol=ClientGetLighting_140201870 status=cleaned name=CEngineClient::GetLighting subsys=engine_core
extern "C" NOINLINE void ClientGetLighting_140201870(void *, const void *model, float scale, float *out)
{
    {
        int unusedIndex = -1;
        u16 handle = 0xffff;
        unsigned index = FindLightingIndex_140256720(model, &unusedIndex, &handle);
        DecodePackedVectors_140256B70(index, scale, out);
    }
    model = reinterpret_cast<const void *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(model))));
    ApplyLighting_140201630(model, out);
}
