// Server AI set node debug selection.
#include "tier0/platform.h"
#include <cstdlib>

namespace
{
struct Command
{
    int unused;
    int count;
    byte pad[0x418 - 8];
    const char* first;
    const char* second;
};
extern "C" int g_firstNode_14172B810;
extern "C" int g_secondNode_14172B1C8;
}

// @decomp va=0x140f1d580 symbol=SetNodeDebugSelection_140F1D580 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNodeDebugSelection_140F1D580(const Command* __restrict command)
{
    const char* empty = "";
    g_firstNode_14172B810 = atoi(command->count <= 1 ? empty : command->first);
    g_secondNode_14172B1C8 = atoi(command->count > 2 ? command->second : empty);
}


