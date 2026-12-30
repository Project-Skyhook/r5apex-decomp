#include "tier0/platform.h"

namespace
{
struct Command
{
    int source;
    int argc;
    byte storage[0x408];
    const char* args[64];
    FORCEINLINE const char* Arg(int i) const { return argc <= i ? "" : args[i]; }
};
extern "C" int Parse_1411ADD80(const char*);
extern "C" int g_Count_14171C178;
extern "C" void* g_Processor_14D40BB00;
extern "C" byte g_Default_141737218[];
extern "C" void Configure_140467E60(int);
extern "C" void Run_140469210();
}

// @decomp va=0x14022f890 symbol=Engine_CmdProcessItems status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_CmdProcessItems(Command* args)
{
    int count = args->argc == 1 ? 1 : Parse_1411ADD80(args->Arg(1));
    int mode = args->argc == 2 ? 1 : Parse_1411ADD80(args->Arg(2));
    g_Count_14171C178 = count;
    if (count <= 65536)
    {
        g_Processor_14D40BB00 = g_Default_141737218;
        Configure_140467E60(mode);
        Run_140469210();
    }
}
