#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    u8 reserved[0x10];
    int time;
};
struct Network
{
    struct Methods { void (*Changed)(Network*, int*); };
    Methods* methods;
};

struct Player
{
    byte pad[0x5a90];
    Network notify;
    byte pad5A98[0x5c6c - 0x5a98];
    int time;
    byte pad5C70[16];
    int count;
};
extern "C" Globals* gpGlobals_14D4EC368;
}

// @decomp va=0x140ddd8c0 size=88 symbol=ResetNetCounters_140DDD8C0 status=cleaned name=ResetNetCounters subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetNetCounters_140DDD8C0(Player* self)
{
    self->notify.methods->Changed(&self->notify, &self->time);
    self->time = gpGlobals_14D4EC368->time;
    self = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    self->notify.methods->Changed(&self->notify, &self->count);
    self->count = 0;
}
