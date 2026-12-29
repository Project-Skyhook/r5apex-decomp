// Source Engine: Handles playlist console command argument dispatch.
#include "tier0/platform.h"

struct PlaylistArgs
{
    u8 pad[4];
    int count;
    u8 storage[0x408];
    const char* argv[64];

    const char* arg(int i) const
    {
        if (i < 0 || i >= count)
            return "";
        return argv[i];
    }
};

extern "C" bool g_playlistChanged_14B37DEA3;
extern "C" int V_snprintf_14047CBE0(char*, int, const char*, ...);
extern "C" void UpdatePlaylist_140279CF0(const char*);

// @decomp va=0x140279f50 symbol=PlaylistCommand_140279F50 status=cleaned name=PlaylistCommand subsys=engine_core
extern "C" DECOMP_NOINLINE void PlaylistCommand_140279F50(const PlaylistArgs* args)
{
    if (args->count < 2)
        return;
    char name[32] = {};
    V_snprintf_14047CBE0(name, sizeof(name), "%s", args->arg(1));
    for (int i = 2; i < args->count; ++i)
        V_snprintf_14047CBE0(name, sizeof(name), "%s %s", name, args->arg(i));
    g_playlistChanged_14B37DEA3 = true;
    UpdatePlaylist_140279CF0(name);
}
