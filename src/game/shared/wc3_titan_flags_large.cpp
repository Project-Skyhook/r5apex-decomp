// Source Engine game/shared: CNPC_Titan::ClearTitanFlags implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Globals
{
    byte pad[0x78];
    short* flags;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void Init_140CFAA40(byte*);
extern "C" void Refresh_140D649B0(byte*);

static FORCEINLINE void ClearFlag(byte* self, short mask)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    _InterlockedAnd16(g_Globals_14D4EC368->flags + 32 + index, ~mask);
    Refresh_140D649B0(self);
}

// @decomp va=0x14102d6e0 symbol=ClearTitanFlags_14102D6E0 status=cleaned name=CNPC_Titan::ClearTitanFlags subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearTitanFlags_14102D6E0(byte* self)
{
    Init_140CFAA40(self);
    ClearFlag(self, 16);
    ClearFlag(self, 32);
    ClearFlag(self, 32);
}
