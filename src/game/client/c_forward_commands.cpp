#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Command
{
    int source;
    int count;
    byte pad[8];
    char text[1024];
    const char* args[64];

    FORCEINLINE const char* Arg(int i) const
    {
        return i >= 0 && i < count ? args[i] : "";
    }
};
struct Engine
{
    struct Methods { void* slots[22]; void (*ServerCommand)(Engine*, const char*, bool); }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);

static FORCEINLINE void Append(char* out, const char* text)
{
    size_t used = strlen(out);
    size_t bytes = strlen(text);
    if (used + bytes >= 256)
        bytes = 255 - used;
    if (bytes)
        Append_1411C1A80(out, text, bytes)[255] = 0;
}

static FORCEINLINE void Forward(const Command* args, const char* name)
{
    char text[256];
    Copy_1411BD6D0(text, name, 256);
    text[255] = 0;
    for (size_t i = 1; i < static_cast<size_t>(args->count); ++i)
    {
        Append(text, " ");
        Append(text, args->Arg(static_cast<int>(i)));
    }
    g_Engine_14D415040->methods->ServerCommand(g_Engine_14D415040, text, true);
}
}

// @decomp va=0x1408ea730 symbol=GiveCommand_1408EA730 status=cleaned name=GiveCommand subsys=client_entities
extern "C" void GiveCommand_1408EA730(const Command* args)
{
    Forward(args, "give_server");
}

// @decomp va=0x1408eaad0 symbol=BotLoadoutCommand_1408EAAD0 status=cleaned name=BotLoadoutCommand subsys=client_entities
extern "C" void BotLoadoutCommand_1408EAAD0(const Command* args)
{
    Forward(args, "bot_loadout_server");
}
