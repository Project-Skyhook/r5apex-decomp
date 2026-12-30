#include <intrin.h>
#include "tier0/platform.h"

struct BrushOwner { byte reserved[0x140]; void* brush; };
extern "C" BrushOwner* g_Owner_141740D50;
extern "C" void ClearBrushResources_14027B910(void*);

// @decomp va=0x14024a0d0 symbol=ClearCurrentBrushResources_14024A0D0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearCurrentBrushResources_14024A0D0()
{
    BrushOwner* owner = reinterpret_cast<BrushOwner*>(
        _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(g_Owner_141740D50))));
    if (owner)
    {
        void* brush = owner->brush;
        if (brush)
            ClearBrushResources_14027B910(brush);
    }
}
