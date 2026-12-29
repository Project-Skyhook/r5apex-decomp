// Server AI set random navigation delay.
#include "tier0/platform.h"

namespace
{
struct NPC
{
    byte base[0x5f3c];
    int delay;
    unsigned setAt;
};
struct FrameState
{
    byte base[0x10];
    unsigned timeBits;
};
struct Random
{
    struct Methods
    {
        void* slots[3];
        int (*RandomInt)(Random*, int, int);
    }* methods;
};
}
extern "C" Random random_14241D000;
extern "C" FrameState* g_AI_AlertGlobals;

// @decomp va=0x140ec07d0 symbol=SetRandomNavigationDelay status=cleaned name=SetRandomNavigationDelay subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetRandomNavigationDelay(NPC* self, bool extraDelay)
{
    const int minimum = 2;
    int delay = random_14241D000.methods->RandomInt(&random_14241D000, minimum, minimum + 1);
    self->delay = delay;
    if (extraDelay)
        self->delay = ++delay;
    self->setAt = g_AI_AlertGlobals->timeBits;
}
