// Server world: broadcasts a beam-points temporary effect to recipients.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace BeamBroadcast
{
struct Vector { float x, y, z; };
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
using namespace BeamBroadcast;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_1414DC080[];

inline BeamBroadcast::Filter::~Filter()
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

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

struct Effects
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void BeamPoints(Filter*, const Vector*, const Vector*, int, int, int, int,
                            float, float, float, int, float, int, int, int, int, int);
};
extern "C" byte g_Effects_1427B2890[];
struct Beam
{
    byte pad[0xe0];
    byte color[4];
    byte gap[0xb10 - 0xe4];
    float frameRate;
    byte reserved[0xbc4 - 0xb14];
    int model;
    byte reserved2[0xbd8 - 0xbc8];
    float life, width, amplitude;
    int speed;
    byte reserved3[0xbf8 - 0xbe8];
    int frame;
};

// @decomp va=0x140d41af0 symbol=BeamPoints_140D41AF0 status=cleaned name=BeamPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE void BeamPoints_140D41AF0(Beam* beam, const Vector* start, const Vector* end)
{
    Filter filter;
    filter.methods = g_methods_1414DC080;
    filter.players = nullptr;
    filter.capacity = 0;
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    reinterpret_cast<Effects*>(g_Effects_1427B2890)->BeamPoints(&filter, start, end, beam->model, 0, beam->frame, int(beam->frameRate),
        beam->life, beam->width, beam->width, 0, beam->amplitude, beam->color[0], beam->color[1],
        beam->color[2], beam->color[3], beam->speed);
}
