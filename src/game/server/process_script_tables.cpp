#include "tier0/platform.h"
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void ProcessTwoTables_140E40050(void*);

// @decomp va=0x140c6fe90 symbol=ProcessScriptTables_140C6FE90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ProcessScriptTables_140C6FE90(void* context)
{
    if (g_ScriptVM_14D4EA680)
        ProcessTwoTables_140E40050(context);
}
