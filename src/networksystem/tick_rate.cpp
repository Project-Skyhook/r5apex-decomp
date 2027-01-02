// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Option { byte pad[0x68]; float value; };
extern "C" int g_ServerMode_14184500C;
extern "C" Option* g_ServerRate_141843AD8;
extern "C" Option* volatile g_ClientRate_141841538;
extern "C" float g_TickInterval_141740D60;
}

// @decomp va=0x140309ed0 symbol=Network_TickRate status=cleaned subsys=network
extern "C" DECOMP_NOINLINE int Network_TickRate()
{
    auto* option = g_ServerMode_14184500C == 3 ? g_ServerRate_141843AD8 : g_ClientRate_141841538;
    __m128 value = _mm_load_ss(&option->value);
    float rate = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(1.0f), value));
    return int((1.0f / rate) / g_TickInterval_141740D60 + 0.5f);
}
