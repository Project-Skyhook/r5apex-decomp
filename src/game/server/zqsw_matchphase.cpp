// Server world: sets the active match phase and validates team round counts.
#include "tier0/platform.h"

struct MatchHost
{
    struct Methods
    {
        void* pad[144];
        void (*SetPhase)(MatchHost*, int, int, int, int, int, int, int, int, int);
    }* methods;
};
extern "C" MatchHost* g_Host_14D4EC388;
extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x140e48070 symbol=SetMatchPhase_140E48070 status=cleaned name=SetMatchPhase subsys=server_and_world
extern "C" void SetMatchPhase_140E48070(int index, int phase, int imc, int militia, int a, int b, int c, int d, int e)
{
    if ((unsigned)index <= 4)
    {
        if ((unsigned)imc > 255)
            Warning_1408DDB70("Invalid roundsIMC %i", imc);
        if ((unsigned)militia > 255)
            Warning_1408DDB70("Invalid roundsMilitia %i", militia);
        g_Host_14D4EC388->methods->SetPhase(g_Host_14D4EC388, index, phase, imc, militia, a, b, c, d, e);
    }
    else
        Warning_1408DDB70("Invalid index given for match phase: %d.\n", index);
}
