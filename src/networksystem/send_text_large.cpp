// Source Engine networksystem: SendText implementation.
#include "tier0/platform.h"
#include <string.h>

struct Command
{
    int source;
    int argc;
    size_t argOffset;
    char command[1024];
    const char* argv[64];

    const char* Arg(int index) const
    {
        if (index < 0 || index >= argc)
            return "";
        return argv[index];
    }
};

extern "C" void Format_14047CBE0(char*, int, const char*, ...);

struct TextSettings
{
    byte pad[0x3ce];
    bool enabled;
};

extern "C" int g_Enabled_14C11DF18;
extern "C" TextSettings* g_Settings_141845ED8;
extern "C" void Submit_140320EC0(const char*);

// @decomp va=0x1402c2a40 symbol=SendText_1402C2A40 status=cleaned name=SendText subsys=network
extern "C" DECOMP_NOINLINE void SendText_1402C2A40(const Command* args)
{
    char text[512] = {};
    Format_14047CBE0(text, sizeof(text), "%s", args->Arg(1));
    for (int i = 2; i < args->argc; ++i)
        Format_14047CBE0(text, sizeof(text), "%s %s", text, args->Arg(i));

    if (g_Enabled_14C11DF18 || (g_Settings_141845ED8 && g_Settings_141845ED8->enabled))
        Submit_140320EC0(text);
}
