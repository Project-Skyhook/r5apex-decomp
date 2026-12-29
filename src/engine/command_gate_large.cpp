// Source Engine: Gates and dispatches a console command string against state flags.
#include "tier0/platform.h"

struct CommandGate
{
    struct Methods
    {
        void* reserved[29];
        bool (*block29)(CommandGate*);
        void* pad;
        bool (*block31)(CommandGate*);
        bool (*block32)(CommandGate*);
    }* methods;
};
extern "C" CommandGate* g_gate_14B383138;
extern "C" void AddText_14020D370(int, const char*, int);

// @decomp va=0x140283860 symbol=DispatchText_140283860 status=cleaned name=DispatchText subsys=engine_core
extern "C" DECOMP_NOINLINE bool DispatchText_140283860(void*, const int* state, const char* command)
{
    if (g_gate_14B383138 && g_gate_14B383138->methods->block29(g_gate_14B383138))
        return false;
    if (g_gate_14B383138 && g_gate_14B383138->methods->block31(g_gate_14B383138))
        return false;
    if (g_gate_14B383138 && g_gate_14B383138->methods->block32(g_gate_14B383138))
        return false;
    if (*state == 0)
    {
        AddText_14020D370(0, command, 0);
        return true;
    }
    return *state == 1;
}
