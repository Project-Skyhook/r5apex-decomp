// Source Engine networksystem: SendNamedText implementation.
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
extern "C" void Submit_1403211A0(int, const char*, const char*);

// @decomp va=0x1402c2b50 symbol=SendNamedText_1402C2B50 status=cleaned name=SendNamedText subsys=network
extern "C" DECOMP_NOINLINE void SendNamedText_1402C2B50(const Command* args)
{
    char text[4096] = {};
    char name[16] = {};
    Format_14047CBE0(name, sizeof(name), "%s", args->Arg(1));
    Format_14047CBE0(text, sizeof(text), "%s", args->Arg(2));
    for (int i = 3; i < args->argc; ++i)
        Format_14047CBE0(text, sizeof(text), "%s %s", text, args->Arg(i));

    Submit_1403211A0(60, name, text);
}
