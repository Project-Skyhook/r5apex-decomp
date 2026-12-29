// Server AI interval timer setter.
#include <intrin.h>
// @decomp-flags /fp:precise
namespace AIInterval
{
struct NPC { char pad[0x5e14]; float deadline; };
struct Globals { char pad[0x10]; float curtime; };
struct Random { void** methods; };
using RandomInt = int (*)(Random*, int, int);
extern Random random_14241D000;
extern Globals* globals_14D4EC368;
extern float Round_1412009E0(float);
}
using namespace AIInterval;

// @decomp va=0x140ebae10 symbol=AI_SetInterval_140EBAE10 status=cleaned name=AI_SetInterval subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SetInterval_140EBAE10(NPC* self, float low, float high)
{
    int ticks = static_cast<int>(Round_1412009E0(low * 10.0f));
    float delay;
    if (high == 0.0f)
        delay = static_cast<float>(ticks);
    else
    {
        if (!ticks)
            ticks = 1;
        int end = static_cast<int>(Round_1412009E0(high * 10.0f));
        delay = reinterpret_cast<RandomInt>(random_14241D000.methods[3])(&random_14241D000, ticks, end);
    }
    self->deadline = globals_14D4EC368->curtime + delay * 0.1f;
    _ReadWriteBarrier();
}
