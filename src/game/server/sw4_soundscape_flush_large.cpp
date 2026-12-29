// Server soundscape flush.
#include "tier0/platform.h"

namespace FlushSoundscapes
{
struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;
static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0)
    {
        byte* player = nullptr;
        if (index <= globals->maxPlayers)
        {
            if (short(index) == -1)
                return nullptr;
            player = reinterpret_cast<byte**>(globals->data + 0x3c040)[short(index)];
            if (!player || *reinterpret_cast<int*>(player + 0x6300) == 2)
                return nullptr;
        }
        return player;
    }
    return nullptr;
}

extern int commandClient_14D4ECBF4;
extern byte* engine_14D4EC388;
extern byte system_1427B6EB0[];
extern byte* scripts_1427B6EC8;
extern int count_1427B6ED0;
extern void Clear_1401B4DE0(byte*);
extern bool Reload_140E0A230(byte*);

static FORCEINLINE bool Dedicated()
{
    using Query = bool (*)(byte*);
    return (*reinterpret_cast<Query**>(engine_14D4EC388))[3](engine_14D4EC388);
}

static FORCEINLINE void Flush(byte* player)
{
    using ClientCommand = void (*)(byte*, int, const char*, ...);
    (*reinterpret_cast<ClientCommand**>(engine_14D4EC388))[26](engine_14D4EC388,
        *reinterpret_cast<short*>(player + 0x58), "cl_soundscape_flush\n");
}
}
using namespace FlushSoundscapes;

// @decomp va=0x140e09c80 symbol=SoundscapeFlush_140E09C80 status=cleaned name=SoundscapeFlush subsys=server_and_world
extern "C" DECOMP_NOINLINE void SoundscapeFlush_140E09C80()
{
    byte* player = GetPlayer(g_globals_14D4EC368, commandClient_14D4ECBF4 + 1);
    using IsPlayer = bool (*)(byte*);
    if (!player || !(*reinterpret_cast<IsPlayer**>(player))[93](player))
        player = nullptr;

    if (Dedicated())
    {
        if (player)
            return;
    }
    else if (!player || player != (Dedicated() ? nullptr : GetPlayer(g_globals_14D4EC368, 1)))
        return;

    count_1427B6ED0 = 0;
    Clear_1401B4DE0(scripts_1427B6EC8);
    Reload_140E0A230(system_1427B6EB0);
    if (Dedicated())
    {
        for (int i = 1; i <= g_globals_14D4EC368->maxPlayers; ++i)
        {
            if (byte* client = GetPlayer(g_globals_14D4EC368, i))
                Flush(client);
        }
    }
    else
        Flush(player);
}
