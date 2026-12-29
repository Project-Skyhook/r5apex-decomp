// Server CTeam player removal handler.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ServerTeam
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


extern "C" u8* g_rules_141724338;
}
using namespace ServerTeam;

// @decomp va=0x140e13b30 symbol=Team_RemovePlayer_140E13B30 status=cleaned name=CTeam::RemovePlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE void Team_RemovePlayer_140E13B30(u8* team, u8* player)
{
    int& count = *reinterpret_cast<int*>(team + 0xb48);
    u8**& members = *reinterpret_cast<u8***>(team + 0xb30);
    int index = -1;
    for (int i = 0; i < count; ++i)
    {
        if (members[i] == player)
        {
            index = i;
            break;
        }
    }
    if (index != -1)
    {
        s64 tail = count - index - 1;
        if (tail > 0)
            memmove(members + index, members + (index + 1), tail * sizeof(*members));
        --count;
    }
    NetworkStateChanged(team);
    using MemberCount = int (*)(u8*);
    if (!(*reinterpret_cast<MemberCount**>(team))[0x8e8 / 8](team))
        *reinterpret_cast<int*>(team + 0xc88) = 0;
    if (g_rules_141724338[0x18])
        ++*reinterpret_cast<int*>(team + 0xc94);
}
