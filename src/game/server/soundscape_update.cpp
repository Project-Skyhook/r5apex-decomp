#include "mathlib/vector.h"
#include <intrin.h>

namespace SoundscapeThink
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

struct Player
{
    byte pad[0x444];
    Vector origin;
    byte pad1[0x56c - 0x450];
    Vector viewOffset;
    byte pad2[0x5c40 - 0x578];
    int soundscape;
    byte pad3[0x6300 - 0x5c44];
    int state;
};

struct Update
{
    Player* player;
    byte* current;
    Vector position;
    float distance;
    int traces;
    bool found;
};

struct System
{
    byte pad[0x28];
    byte** entries;
    s64 capacity, grow;
    int count;
    int reserved;
    int active;
};
extern "C" byte* debug_1427A9CC8;
extern "C" void Update_140E08610(byte*, Update*);
}
using namespace SoundscapeThink;

// @decomp va=0x140e0a4d0 size=500 symbol=SoundscapeFrameUpdate_140E0A4D0 status=cleaned name=CSoundscapeSystem::vfunc_15 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SoundscapeFrameUpdate_140E0A4D0(System* self)
{
    if (self->count <= 0)
        return;
    int traces = 0, players = 0;
    int maxPlayers = 2, maxTraces = 4;
    if (*reinterpret_cast<int*>(debug_1427A9CC8 + 0x6c) & 2)
    {
        maxPlayers = 128;
        maxTraces = 9999;
    }

    Globals* globals = g_globals_14D4EC368;
    for (int i = 0; i < globals->maxPlayers && traces <= maxTraces && players <= maxPlayers; ++i)
    {
        self->active = (self->active + 1) % globals->maxPlayers;
        int slot = self->active + 1;
        if (slot <= 0 || slot > globals->maxPlayers || short(slot) == -1)
            continue;
        Player* player = reinterpret_cast<Player**>(globals->data + 0x3c040)[short(slot)];
        if (player && player->state != 2)
        {
            int index = player->soundscape;
            byte* current = nullptr;
            if (index > 0 && index <= self->count)
                current = self->entries[index - 1];

            __m128 x = _mm_load_ss(&player->viewOffset.x);
            __m128 y = _mm_load_ss(&player->viewOffset.y);
            float z = player->viewOffset.z;
            _ReadBarrier();
            Update update;
            update.player = player;
            update.current = current;
            update.position.x = _mm_cvtss_f32(x) + player->origin.x;
            update.position.y = _mm_cvtss_f32(y) + player->origin.y;
            update.position.z = z + player->origin.z;
            update.found = false;
            update.distance = 0;
            update.traces = 0;
            if (current)
            {
                Update_140E08610(current, &update);
                globals = g_globals_14D4EC368;
            }

            int j = 0;
            if (self->count > 0)
            {
                for (; j < self->count; ++j)
                {
                    if (self->entries[j] != update.current)
                        Update_140E08610(self->entries[j], &update);
                }
                globals = g_globals_14D4EC368;
            }
            ++players;
            traces += update.traces;
        }
    }
}
