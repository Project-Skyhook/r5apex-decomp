// Server break glass and remove.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace CombatRecipients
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
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

extern "C" bool g_eraseRecipients_1423A2C38;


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
using namespace CombatRecipients;

extern "C" void Destroy_140E012D0(Filter*);


inline CombatRecipients::Filter::~Filter()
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

namespace GlassEffects
{
struct Glass
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x3dc - 0x234];
    Vector velocity;
    byte gap2[0x450 - 0x3e8];
    Vector origin, angles;
};
extern void CalcPosition_140D00790(Glass*);
extern void CalcVelocity_140D00F10(Glass*);
extern void Remove_140E37010(void*);
static FORCEINLINE const Vector* Origin(Glass* glass)
{
    if (u8(glass->flags >> 11) & 1)
        CalcPosition_140D00790(glass);
    return &glass->origin;
}
static FORCEINLINE const Vector* Angles(Glass* glass)
{
    if (u8(glass->flags >> 11) & 1)
        CalcPosition_140D00790(glass);
    return &glass->angles;
}
static FORCEINLINE const Vector* Velocity(Glass* glass)
{
    if (u8(glass->flags >> 12) & 1)
        CalcVelocity_140D00F10(glass);
    return &glass->velocity;
}

struct Effects
{
    struct Methods
    {
        void* pad[12];
        void (*Break)(Effects*, Filter*, const Vector*, const Vector*, const Vector*, const Vector*, float, float, float, int);
    };
    Methods* methods;
};
extern Effects g_Effects_1427B2890;
extern void* g_methods_1414DC080[];
}
using namespace GlassEffects;

// @decomp va=0x140d4db80 symbol=BreakGlassAndRemove_140D4DB80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakGlassAndRemove_140D4DB80(Glass* self)
{
    Filter filter;
    filter.methods = g_methods_1414DC080;
    filter.players = nullptr;
    filter.capacity = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    g_Effects_1427B2890.methods->Break(&g_Effects_1427B2890, &filter, Origin(self), Angles(self),
        Velocity(self), Origin(self), 12.0f, 12.0f, 4.0f, 0);
    Remove_140E37010(reinterpret_cast<byte*>(self) + 0x40);
}
