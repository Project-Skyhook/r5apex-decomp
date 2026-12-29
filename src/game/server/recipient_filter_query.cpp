// Server CRecipientFilter recipient index and distance queries.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace ServerRecipientQuery
{
struct Recipient { int index; bool removed; };
struct Filter
{
    u8 reserved[0x10];
    Recipient* players;
    u8 reserved2[0x10];
    int count;
    int reserved3;
    bool useExclusion;
};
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
    u8* player = nullptr;
    if (index > 0 && index <= globals->maxPlayers)
    {
        if (short(index) == -1)
            return nullptr;
        player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (!player || *reinterpret_cast<int*>(player + 0x6300) == 2)
            return nullptr;
    }
    return player;
}

struct Vector { float x, y, z; };
}
using namespace ServerRecipientQuery;

// @decomp va=0x140e01380 symbol=GetRecipientIndex_140E01380 status=cleaned name=GetRecipientIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetRecipientIndex_140E01380(Filter* filter, int pos)
{
    using Count = int (*)(Filter*);
    if (pos >= 0 && pos < (*reinterpret_cast<Count**>(filter))[4](filter))
        return filter->players[pos].index;
    return -1;
}

// @decomp va=0x140e013c0 symbol=GetRecipientDistance_140E013C0 status=cleaned name=GetRecipientDistance subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetRecipientDistance_140E013C0(Filter* filter, int pos, const Vector* point)
{
    int index = filter->players[pos].index;
    u8* player = GetPlayer(g_globals_14D4EC368, index);
    const Vector& origin = *reinterpret_cast<Vector*>(player + 0x444);
    const Vector& offset = *reinterpret_cast<Vector*>(player + 0x56c);
    float x = origin.x + offset.x - point->x;
    float y = origin.y + offset.y - point->y;
    float z = origin.z + offset.z - point->z;
    int distance = int(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z))));
    return distance > 65535 ? 65535 : distance;
}
