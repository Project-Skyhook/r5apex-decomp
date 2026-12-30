#include "tier1/convar_ref.h"
#include <intrin.h>

namespace
{
using namespace ConsoleVariable;
struct Globals { u8 pad00[0x10]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" ConVar* g_Delay_1422B63A8;
extern "C" ConVar* g_PlayerDelay_1422B4A18;
extern "C" ConVar* g_AlternateDelay_141F2E978;
}

// @decomp va=0x1405eaae0 symbol=ComputeEntityDeadline_1405EAAE0 status=cleaned name=ComputeEntityDeadline subsys=client_entities
extern "C" DECOMP_NOINLINE float ComputeEntityDeadline_1405EAAE0(u8* self)
{
    using GetPlayer = u8* (*)(u8*);
    using Check = bool (*)(u8*);
    float delay = g_Delay_1422B63A8->number;
    u8* player = self ? (*reinterpret_cast<GetPlayer**>(self))[0x550 / 8](self) : nullptr;
    if (player && player[0x3a92])
    {
        float minimum = g_PlayerDelay_1422B4A18->number;
        delay = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(delay), _mm_set_ss(minimum)));
    }
    else if ((*reinterpret_cast<Check**>(self))[0x4c0 / 8](self))
        delay = g_AlternateDelay_141F2E978->number;
    return delay + g_Globals_14171F448->time;
}
