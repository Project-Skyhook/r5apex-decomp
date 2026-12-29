#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct CommandArgs
{
    int reserved;
    int argc;
    byte storage[0x408];
    const char* argv[1];

    const char* const* Items() const
    {
        return argc ? argv : nullptr;
    }
};
struct Command
{
    struct Methods
    {
        void* reserved[9];
        void (*setText)(Command*, const char*);
    }* methods;
};
struct CvarSystem
{
    struct Methods
    {
        void* reserved[14];
        Command* (*findCommand)(CvarSystem*, const char*);
    }* methods;
};

extern "C" CvarSystem* g_cvars_14D40B348;
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
}

// @decomp va=0x140213fc0 symbol=ApplyCommandText_140213FC0 status=cleaned name=ApplyCommandText subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyCommandText_140213FC0(const CommandArgs* args)
{
    if (args->argc < 2)
        return;
    const char* name = args->Items()[1];
    CvarSystem* system = g_cvars_14D40B348;
    Command* command = system->methods->findCommand(system, name);
    if (!command)
        return;

    char text[1024];
    text[0] = '\0';
    for (int i = 2; i < args->argc; ++i)
    {
        if (i != 2)
        {
            const size_t length = strlen(text);
            size_t append = 1;
            if (length + append >= sizeof(text))
                append = sizeof(text) - 1 - length;
            if (append)
                Append_1411C1A80(text, " ", append)[sizeof(text) - 1] = '\0';
        }
        const char* item = args->Items()[i];
        const size_t length = strlen(text);
        const size_t itemLength = strlen(item);
        size_t append = _mm_cvtsi128_si64(_mm_cvtsi64_si128(sizeof(text) - 1 - length));
        if (length + itemLength < sizeof(text))
            append = itemLength;
        if (append)
            Append_1411C1A80(text, item, append)[sizeof(text) - 1] = '\0';
    }
    command->methods->setText(command, text[0] ? text : nullptr);
}
