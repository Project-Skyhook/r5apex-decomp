// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace ServerBroadcast
{
namespace PrintBroadcast
{
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" bool g_eraseRecipients_1423A2C38;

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
using namespace PrintBroadcast;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_1414DC080[];

inline PrintBroadcast::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity, Recipient& player)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        player.index = index;
        player.removed = false;
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

extern "C" void* all_1414DB6A0[];
extern "C" void Print_140E38850(Filter*, int, const char*);

static FORCEINLINE void Broadcast(const char* message, Recipient& recipient)
{
    struct PrintContext
    {
        byte reserved[0x20];
        Filter recipients;
    } context;
    Filter& filter = context.recipients;
    filter.methods = g_methods_1414DC080;
    filter.players = nullptr;
    filter.capacity = 0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player, recipient);
    }
    filter.methods = all_1414DB6A0;
    filter.reliable = true;
    Print_140E38850(&filter, 4, message);
}

// @decomp va=0x140e389f0 size=556 symbol=PrintAll_140E389F0 status=cleaned name=PrintAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrintAll_140E389F0(int, const char* message, const char*, Recipient recipient)
{
    Broadcast(message, recipient);
}

static DECOMP_NOINLINE void CenterPrint_140E389F0(int, const char* message, const char*, Recipient recipient,
    const char* = nullptr, const char* = nullptr)
{
    Broadcast(message, recipient);
}

// Forward the recipient slot unchanged. AddRecipient fills its fields before appending.
// @decomp va=0x140c5b1e0 size=17 symbol=Function_140C5B1E0 name=Script_CenterPrintAll status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Function_140C5B1E0(const char* message, void*, void*, Recipient recipient)
{
    CenterPrint_140E389F0(4, message, nullptr, recipient);
}
}
