// @decomp-flags /favor:AMD64
#include "tier0/platform.h"

namespace
{
extern "C" void* Clear_14119FFD0(void*, s32, size_t);
extern "C" u8 g_BreakSet_167F4F540[256];
extern "C" bool g_Initialized_14D40BB08;

struct CommandArgs {
    s32 source, count;
    ptrdiff_t start;
    char command[512], tokens[512];
    char* values[64];
};

struct CommandStorage { CommandArgs* value; };
}

// @decomp va=0x14046f570 symbol=CommandArgs_Init status=cleaned name=CCommand::Init subsys=engine_core
extern "C" DECOMP_NOINLINE CommandArgs* __fastcall CommandArgs_Init(CommandStorage storage)
{
    CommandArgs* args = storage.value;
    if (!g_Initialized_14D40BB08)
    {
        g_Initialized_14D40BB08 = true;
        Clear_14119FFD0(g_BreakSet_167F4F540, 0, 256);
        unsigned char c = '{';
        const char* p = "{}()':";
        for (; c; c = *p)
        {
            ++p;
            g_BreakSet_167F4F540[c] = 1;
        }
    }
    args->count = 0;
    args->start = 0;
    args->command[0] = 0;
    args->source = -1;
    return args;
}
