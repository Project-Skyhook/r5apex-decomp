// Source Engine: Forwards a command line string through CEngineClient (vfunc_22).
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Arguments
{
    int source;
    int argc;
    u64 prefix;
    char text[1024];
    char storage[512];
};
}

extern "C" bool g_breaksReady_14D40BB08;
extern "C" u8 g_breaks_167F4F540[256];
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Tokenize_14046F5F0(Arguments*, const char*);
extern "C" void Forward_14020F060(Arguments*);

// @decomp va=0x140201e70 symbol=EngineClient_ForwardCommand_140201E70 status=cleaned name=CEngineClient::vfunc_22 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_ForwardCommand_140201E70(void*, const char* line)
{
    char text[256];
    Format_14047CBE0(text, 255, "cmd %s", line);
    if (!g_breaksReady_14D40BB08)
    {
        g_breaksReady_14D40BB08 = true;
        Clear_14119FFD0(g_breaks_167F4F540, 0, 256);
        const char* text = "{}()':";
        u8 ch = text[0];
        const char* p = text;
        do
        {
            g_breaks_167F4F540[static_cast<u8>(ch)] = 1;
            ch = *++p;
        } while (ch);
    }
    Arguments args;
    args.source = -1;
    args.argc = 0;
    args.prefix = 0;
    args.text[0] = 0;
    Tokenize_14046F5F0(&args, text);
    Forward_14020F060(&args);
}
