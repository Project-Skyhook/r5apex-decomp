// @decomp-flags /Ob1
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CGlobalVarsBase
{
    byte pad[0x78];
    byte* m_pEdicts;
};
}

extern "C" void* g_Vtbl_141547BA0;
extern "C" void* g_Vtbl_14155AB00;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void* g_pEngineServer_14D4EC388;

// @decomp va=0x140e06070 size=132 symbol=ServerNetworkable_Dtor_140E06070 status=cleaned name=DestroyServerNetworkable subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerNetworkable_Dtor_140E06070(u8* self)
{
    *reinterpret_cast<void***>(self) = &g_Vtbl_141547BA0;
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    s16 edictIndex = *reinterpret_cast<s16*>(self + 0x18);
    CGlobalVarsBase* globals = gpGlobals_14D4EC368;
    if (edictIndex != -1)
    {
        *reinterpret_cast<void**>(globals->m_pEdicts + static_cast<s64>(edictIndex) * 8 + 0x1c040) = reinterpret_cast<void*>(zero);
        edictIndex = *reinterpret_cast<s16*>(self + 0x18);
        if (edictIndex != -1)
        {
            u8* edicts = globals->m_pEdicts;
            *reinterpret_cast<void**>(edicts + static_cast<s64>(edictIndex) * 8 + 0x3c040) = reinterpret_cast<void*>(zero);
            *reinterpret_cast<u16*>(edicts + static_cast<s64>(edictIndex) * 2 + 0x40) = static_cast<u16>(zero);
            void* engine = g_pEngineServer_14D4EC388;
            reinterpret_cast<void (*)(void*, u16)>((*reinterpret_cast<void***>(engine))[0xa0 / 8])(engine, *reinterpret_cast<u16*>(self + 0x18));
            *reinterpret_cast<s16*>(self + 0x18) = -1;
        }
    }
    *reinterpret_cast<void***>(self) = &g_Vtbl_14155AB00;
}
