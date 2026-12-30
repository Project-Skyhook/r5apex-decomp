#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Time { u8 reserved[16]; float now; };
extern "C" Time* g_Time_14171F448;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" float Evaluate_140872060(void*, float, float, float, float, void*, bool);
}

// @decomp va=0x140874250 symbol=EvaluatePlayerValue_140874250 status=cleaned name=EvaluatePlayerValue subsys=client_entities
extern "C" DECOMP_NOINLINE float EvaluatePlayerValue_140874250(u8* entity, void* context, float first, float second)
{
    using AsPlayer = u8* (*)(u8*);
    u8* player;
    if (!entity || !(player = (*reinterpret_cast<AsPlayer**>(entity))[0x550 / 8](entity)))
    {
        Warning_1408DDB70("First argument was not a player\n");
        return 0.0f;
    }
    void* state = *reinterpret_cast<void* volatile*>(player + 0x2240);
    state = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(state))));
    bool active = *reinterpret_cast<int*>(player + 0x4098) == 2;
    float& scale = *reinterpret_cast<float*>(player + 0x409c);
    return Evaluate_140872060(context, first, second, scale, g_Time_14171F448->now, state, active);
}
