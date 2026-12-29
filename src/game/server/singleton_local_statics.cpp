// Server local-static singleton accessor helpers.
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

struct ServerSingleton
{
    const void* const* methods;
    explicit ServerSingleton(const void* const* table)
    {
        methods = reinterpret_cast<const void* const*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(table))));
    }
};

extern "C" const void* const g_Methods_14150FAE8[];

// @decomp va=0x140d10520 symbol=Server_GetSingleton_D10520 status=cleaned name=Server_GetSingleton subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerSingleton* Server_GetSingleton_D10520()
{
    static ServerSingleton instance(g_Methods_14150FAE8);
    return &instance;
}

extern "C" const void* const g_Methods_14150E2E0[];

// @decomp va=0x140d11770 symbol=Server_GetSingleton_D11770 status=cleaned name=Server_GetSingleton subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerSingleton* Server_GetSingleton_D11770()
{
    static ServerSingleton instance(g_Methods_14150E2E0);
    return &instance;
}

extern "C" const void* const g_Methods_14153EE40[];

// @decomp va=0x140e5bee0 symbol=Server_GetSingleton_E5BEE0 status=cleaned name=Server_GetSingleton subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerSingleton* Server_GetSingleton_E5BEE0()
{
    static ServerSingleton instance(g_Methods_14153EE40);
    return &instance;
}
