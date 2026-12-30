// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Globals { double realtime; };
struct TimedEntry
{
    u8 pad00[0x460];
    float duration;
    float endTime;
    u8 pad468[0xf];
    u8 enabled;
};
struct Command
{
    s32 reserved;
    s32 count;
    u8 pad08[0x410];
    const char* argument;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" s32 g_Count_1647B4FD0;
extern "C" TimedEntry** g_Entries_1647B4FB8;
extern "C" int ParseInteger_14047C560(const char*);
}

// @decomp va=0x140753eb0 symbol=SetEntryDuration_140753EB0 status=cleaned name=SetEntryDuration subsys=client_entities
extern "C" DECOMP_NOINLINE void SetEntryDuration_140753EB0(Command* cmd)
{
    int argc = cmd->count;
    if (argc < 1)
        return;
    const char* s = argc <= 1 ? "" : cmd->argument;
    float duration = static_cast<float>(ParseInteger_14047C560(s));
    if (duration <= 0.0f)
        duration = 0.1f;
    int i = 0;
    if (i >= g_Count_1647B4FD0)
        return;
    Globals* globals = g_Globals_14171F448;
    do
    {
        TimedEntry* entry = g_Entries_1647B4FB8[i];
        if (entry->enabled)
        {
            entry->duration = duration;
            entry->endTime = static_cast<float>(globals->realtime + static_cast<double>(duration));
        }
    } while (++i < g_Count_1647B4FD0);
}
