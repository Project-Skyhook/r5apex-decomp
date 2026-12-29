// Server death particle effect precaching helper.
#include "tier0/platform.h"

namespace
{
struct Precache
{
    virtual void Register(int type, const char* name, bool preload, void* context) = 0;
};
}

// @decomp va=0x140c0c540 symbol=PrecacheDeathEffects_140C0C540 status=cleaned name=PrecacheDeathEffects subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheDeathEffects_140C0C540(Precache* cache, bool preload)
{
    cache->Register(2, "dissolve", preload, nullptr);
    cache->Register(2, "death_pinkmist", preload, nullptr);
    cache->Register(2, "death_pinkmist_nochunk", preload, nullptr);
    cache->Register(2, "death_char", preload, nullptr);
    cache->Register(2, "P_phase_shift_out", preload, nullptr);
    cache->Register(2, "dissolve_bird", preload, nullptr);
}
