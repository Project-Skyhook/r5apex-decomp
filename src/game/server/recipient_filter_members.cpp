// Server CRecipientFilter player and recipient membership helpers.
#include "tier0/platform.h"

namespace ServerRecipients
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
extern "C" bool g_eraseRecipients_1423A2C38;
extern "C" void EraseRecipient_140E01590(Filter*, int);
extern "C" void RemoveRecipients_140E01610(Filter*, u8*);
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;


struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;
extern "C" void AddRecipient_140E014F0(Filter*, u8*);

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace ServerRecipients;

// @decomp va=0x140e01470 symbol=AddAllPlayers_140E01470 status=cleaned name=AddAllPlayers subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddAllPlayers_140E01470(Filter* filter)
{
    Globals* globals = g_globals_14D4EC368;
    filter->count = 0;
    for (int i = 1; i <= globals->clientCount; ++i)
    {
        if (u8* player = GetPlayer(globals, i))
        {
            AddRecipient_140E014F0(filter, player);
            globals = g_globals_14D4EC368;
        }
    }
}

// @decomp va=0x140e014f0 symbol=AddRecipient_140E014F0 status=cleaned name=CRecipientFilter::AddRecipient subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddRecipient_140E014F0(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipients_140E01610(filter, entity);
    }
}

// @decomp va=0x140e01610 symbol=RemoveRecipients_140E01610 status=cleaned name=CRecipientFilter::RemoveRecipient subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveRecipients_140E01610(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient_140E01590(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}
