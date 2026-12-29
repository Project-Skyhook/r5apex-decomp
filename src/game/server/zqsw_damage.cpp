// Server world: sends a damage-dealt notification message to an attacker player.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace DamageRecipient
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
using namespace DamageRecipient;

extern "C" void Destroy_140E012D0(Filter*);


inline DamageRecipient::Filter::~Filter()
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


namespace DamageMessage
{
struct Engine
{
    void** methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" void* message_14D4ECAF0;
extern "C" void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern "C" void Warning_140464C60(const char*, ...);
}
using namespace DamageMessage;


extern "C" void* singleMethods_1414DB620[];
struct __declspec(align(4)) Message { u8 header[9]; char text[0x10f]; };
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void ScriptError_141057610(void*, const char*);
extern "C" void* g_vm_14D4EA680;
extern "C" bool g_local_169582EEC;
extern "C" byte* g_player_14D4ECBE0;
extern "C" void WriteEntity_140D5FCF0(byte*);
extern "C" __declspec(noalias) void WriteSigned_14046D090(void*,int,int);
extern "C" __declspec(noalias) void WritePosition_14046D870(void*, const float*);
extern "C" __declspec(noalias) void WriteBits_14046D130(void*, const void*, int);

static FORCEINLINE void WriteShort(int value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WRITE_SHORT called with no active message\n");
    WriteSigned_14046D090(message_14D4ECAF0, value, 16);
}
static FORCEINLINE void WriteFloat(float value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteFloat called with no active message\n");
    float copy = value;
    WriteBits_14046D130(message_14D4ECAF0, &copy, 32);
}

// @decomp va=0x140dc5490 symbol=NotifyDidDamage_140DC5490 status=cleaned name=NotifyDidDamage subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyDidDamage_140DC5490(byte* player, byte* victim, int damage, const float* position, int flags, float amount, short hit, int source, byte* attacker, float time)
{
    if (!victim)
    {
        Message error;
        ScriptError_141057610(g_vm_14D4EA680, Format_140222110(&error, "NotifyDidDamage: invalid entity specified\n")->text);
        return;
    }
    int mode = g_local_169582EEC && g_player_14D4ECBE0 == player ? 1 : 0;
    Filter filter;
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
        filter.growSize = 0;
        filter.reliable = filter.init = false;
        filter.count = 0;
        filter.useExclusion = filter.delay = false;
        filter.methods = singleMethods_1414DB620;
        Recipient target;
        short slot = *reinterpret_cast<short*>(player + 0x58);
        int client = slot != -1 ? slot : 0;
        target.index = client;
        target.removed = false;
        Append_1401B4AA0(&filter.players, &target);
        if (filter.useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == player)
            RemoveRecipient(&filter, player);
    }
    filter.reliable = true;
    BeginMessage_140D5FBF0(&filter, "PlayerNotifyDidDamage", mode);
    WriteEntity_140D5FCF0(victim);
    WriteShort(damage);
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteVec3Coord called with no active message\n");
    WritePosition_14046D870(message_14D4ECAF0, position);
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteLong called with no active message\n");
    WriteSigned_14046D090(message_14D4ECAF0, flags, 32);
    WriteFloat(amount);
    WriteShort(hit);
    WriteShort(source);
    WriteEntity_140D5FCF0(attacker);
    WriteFloat(time);
    WriteFloat(*(float*)((byte*)g_globals_14D4EC368 + 0x10));
    reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
    message_14D4ECAF0 = nullptr;
}
