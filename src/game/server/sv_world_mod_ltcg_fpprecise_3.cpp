// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from zqsw_damage.cpp ---
namespace src_m0 {
// Server world: sends a damage-dealt notification message to an attacker player.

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
} // namespace src_m0

// --- Merged from zqsw_hud.cpp ---
namespace src_m1 {
// Server world: serializes and sends a HUD message to recipients.

namespace HudRecipient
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
using namespace HudRecipient;

extern "C" void Destroy_140E012D0(Filter*);


inline HudRecipient::Filter::~Filter()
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

namespace HudMessage
{
struct Engine
{
    void** methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" void* message_14D4ECAF0;
extern "C" void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" __declspec(noalias) bool WriteString_14046DE30(void*, const char*);
}
using namespace HudMessage;

struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}


extern "C" void* g_methods_141544DD0[];

static FORCEINLINE void SendByte(int value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WRITE_BYTE called with no active message\n");
    WriteCheckedBits_1401F9620((Writer*)message_14D4ECAF0, value, 8);
}


extern "C" void AddPlayer_140E014F0(Filter*, byte*);
extern "C" __declspec(noalias) void WriteBits_14046D130(void*, const void*, int);

static FORCEINLINE void WriteFloat(float value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteFloat called with no active message\n");
    float copy = value;
    WriteBits_14046D130(message_14D4ECAF0, &copy, 32);
}

struct HudParams
{
    float x, y;
    int effect;
    byte color[4], color2[4];
    float fadeIn, fadeOut, holdTime, fxTime;
    byte channel;
};

// @decomp va=0x140e382e0 symbol=HudMsg_140E382E0 status=cleaned name=HudMsg subsys=server_and_world
extern "C" DECOMP_NOINLINE void HudMsg_140E382E0(byte* recipient, const HudParams* params, const char* message)
{
    Filter filter;
    filter.methods = g_methods_141544DD0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    if (recipient)
        AddPlayer_140E014F0(&filter, recipient);
    else
    {
        filter.count = 0;
        for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
        {
            if (u8* player = GetPlayer(g_globals_14D4EC368, i))
                AddRecipient(&filter, player);
        }
    }
    filter.reliable = true;
    BeginMessage_140D5FBF0(&filter, "HudMsg", 0);
    SendByte(params->channel);
    WriteFloat(params->x);
    WriteFloat(params->y);
    SendByte(params->color[0]);
    SendByte(params->color[1]);
    SendByte(params->color[2]);
    SendByte(params->color[3]);
    SendByte(params->color2[0]);
    SendByte(params->color2[1]);
    SendByte(params->color2[2]);
    SendByte(params->color2[3]);
    SendByte(params->effect);
    WriteFloat(params->fadeIn);
    WriteFloat(params->fadeOut);
    WriteFloat(params->holdTime);
    WriteFloat(params->fxTime);
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteString called with no active message\n");
    WriteString_14046DE30(message_14D4ECAF0, message);
    reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
    message_14D4ECAF0 = nullptr;
}

extern "C" __declspec(dllexport) void WriteHudField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m1

// --- Merged from zqsw_mixlayer.cpp ---
namespace src_m2 {
// Server world: broadcasts a sound mix-layer trigger factor update.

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

namespace MixLayer
{
struct Engine
{
    void** methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" void* message_14D4ECAF0;
extern "C" void* g_methods_1414DC080[];
extern "C" void* reliableMethods_1414DB6A0[];
extern "C" void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" __declspec(noalias) bool WriteString_14046DE30(void*, const char*);
extern "C" void WriteBits_14046D130(void*, const void*, int);
}
using namespace MixLayer;

// @decomp va=0x140c46f90 symbol=SetMixLayerTriggerFactor_140C46F90 status=cleaned name=SetMixLayerTriggerFactor subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMixLayerTriggerFactor_140C46F90(const char* layer, const char* trigger, float factor)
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
    filter.methods = reliableMethods_1414DB6A0;
    filter.reliable = true;
    BeginMessage_140D5FBF0(&filter, "SetMixLayerTriggerFactor", 0);
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteString called with no active message\n");
    WriteString_14046DE30(message_14D4ECAF0, layer);
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteString called with no active message\n");
    WriteString_14046DE30(message_14D4ECAF0, trigger);
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteFloat called with no active message\n");
    float value = factor;
    WriteBits_14046D130(message_14D4ECAF0, &value, 32);
    reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
    message_14D4ECAF0 = nullptr;
}
} // namespace src_m2

// --- Merged from zqsw_rumble.cpp ---
namespace src_m3 {
// Server world: sends a controller rumble user message to a player.

namespace ChecksumRecipient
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
using namespace ChecksumRecipient;

extern "C" void Destroy_140E012D0(Filter*);


inline ChecksumRecipient::Filter::~Filter()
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

namespace ClientChecksum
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
using namespace ClientChecksum;

struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}


extern "C" void* singleMethods_1414DB620[];

static FORCEINLINE void SendByte(byte value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WRITE_BYTE called with no active message\n");
    WriteCheckedBits_1401F9620((Writer*)message_14D4ECAF0, value, 8);
}

// @decomp va=0x140dc7f40 symbol=SendRumble_140DC7F40 status=cleaned name=SendRumble subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendRumble_140DC7F40(u8* player, byte index, byte amount, byte flags)
{
    if (player[0x499])
        return;
    Filter filter;
    Recipient target;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    target.removed = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.methods = singleMethods_1414DB620;
    short slot = *reinterpret_cast<short*>(player + 0x58);
    int client = slot != -1 ? slot : 0;
    target.index = client;
    Append_1401B4AA0(&filter.players, &target);
    if (filter.useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == player)
        RemoveRecipient(&filter, player);
    filter.reliable = true;
    BeginMessage_140D5FBF0(&filter, "Rumble", 0);
    SendByte(index);
    SendByte(amount);
    SendByte(flags);
    reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
    message_14D4ECAF0 = nullptr;
}

extern "C" __declspec(dllexport) void WriteRumbleField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m3

// --- Merged from zqsw_shake.cpp ---
namespace src_m4 {
// Server world: sends a screen-shake user message to a player.

namespace ShakeRecipient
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
using namespace ShakeRecipient;

extern "C" void Destroy_140E012D0(Filter*);


inline ShakeRecipient::Filter::~Filter()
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

namespace ShakeMessage
{
struct Engine
{
    void** methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" void* message_14D4ECAF0;
extern "C" void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" __declspec(noalias) bool WriteString_14046DE30(void*, const char*);
}
using namespace ShakeMessage;

struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}


extern "C" void* singleMethods_1414DB620[];

static FORCEINLINE void SendByte(int value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WRITE_BYTE called with no active message\n");
    WriteCheckedBits_1401F9620((Writer*)message_14D4ECAF0, value, 8);
}


extern "C" void AddPlayer_140E014F0(Filter*, byte*);
extern "C" __declspec(noalias) void WriteBits_14046D130(void*, const void*, int);

static FORCEINLINE void WriteFloat(float value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteFloat called with no active message\n");
    float copy = value;
    WriteBits_14046D130(message_14D4ECAF0, &copy, 32);
}

// @decomp va=0x140e377b0 symbol=ShakePlayer_140E377B0 status=cleaned name=ShakePlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShakePlayer_140E377B0(u8* player, float amplitude, float frequency, float duration, int command)
{
    if (command == 1)
        amplitude = 0.0f;
    else if (amplitude <= 0.0f)
        return;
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
    BeginMessage_140D5FBF0(&filter, "Shake", 0);
    SendByte(command);
    WriteFloat(amplitude);
    WriteFloat(frequency);
    WriteFloat(duration);
    reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
    message_14D4ECAF0 = nullptr;
}

extern "C" __declspec(dllexport) void WriteShakeField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m4

// --- Merged from zqsw_vgmenu.cpp ---
namespace src_m5 {
// Server world: sends a VGUI menu user message to a player or recipient filter.

namespace ChecksumRecipient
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
using namespace ChecksumRecipient;

extern "C" void Destroy_140E012D0(Filter*);


inline ChecksumRecipient::Filter::~Filter()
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

namespace ClientChecksum
{
struct Engine
{
    void** methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" void* message_14D4ECAF0;
extern "C" void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" __declspec(noalias) bool WriteString_14046DE30(void*, const char*);
}
using namespace ClientChecksum;

struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}


extern "C" void* singleMethods_1414DB620[];

static FORCEINLINE void SendByte(byte value)
{
    if (!message_14D4ECAF0)
        Warning_140464C60("WRITE_BYTE called with no active message\n");
    WriteCheckedBits_1401F9620((Writer*)message_14D4ECAF0, value, 8);
}

// @decomp va=0x140dbb8e0 symbol=SendMenu_140DBB8E0 status=cleaned name=SendMenu subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendMenu_140DBB8E0(u8* player, const char* menu, void*, Recipient recipient)
{
    Filter filter;
    Recipient& target = recipient;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    target.removed = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.methods = singleMethods_1414DB620;
    short slot = *reinterpret_cast<short*>(player + 0x58);
    target.index = slot != -1 ? slot : 0;
    Append_1401B4AA0(&filter.players, &target);
    if (filter.useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == player)
        RemoveRecipient(&filter, player);
    filter.reliable = true;
    BeginMessage_140D5FBF0(&filter, "VGUIMenu", 0);
    if (!message_14D4ECAF0)
        Warning_140464C60("WriteString called with no active message\n");
    WriteString_14046DE30(message_14D4ECAF0, menu);
    SendByte(0);
    SendByte(0);
    reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
    message_14D4ECAF0 = nullptr;
}

extern "C" __declspec(dllexport) void WriteMenuField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m5

// --- Merged from zqsworld_closestlinkednode.cpp ---
namespace src_m6 {
namespace ClosestLinkedNode
{
struct Position { float x, y, z; };
struct Node
{
    int index;
    unsigned reserved;
    Position position;
    byte pad[0x38 - 0x14];
    int* links;
    byte between[16];
    int count;
};
struct Link
{
    short from, to;
    int reserved;
    unsigned char flags;
};
extern "C" Link** links_165DB18D0;
extern "C" Node** nodes_165DAD7F0;

static FORCEINLINE float Distance(const Position& origin, const Position& point)
{
    float dx = point.x - origin.x;
    float dy = point.y - origin.y;
    float dz = point.z - origin.z;
    return dy * dy + dx * dx + dz * dz;
}
}
using namespace ClosestLinkedNode;

// @decomp va=0x140ca5420 symbol=ClosestLinkedNode_140CA5420 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Node* ClosestLinkedNode_140CA5420(const Position* position, Node* initial)
{
    Node* closest = initial;
    float best = Distance(*position, initial->position);
    long long count = initial->count;
    Link** links = links_165DB18D0;
    Node** nodes = nodes_165DAD7F0;
    for (long long i = 0; i < count; ++i)
    {
        const Link* link = links[initial->links[i]];
        if (!(link->flags & 1))
        {
            short next = initial->index == link->from ? link->to : link->from;
            Node* candidate = nodes[next];
            float distance = Distance(*position, candidate->position);
            if (best > distance)
            {
                best = distance;
                closest = candidate;
            }
        }
    }
    return closest;
}
} // namespace src_m6

// --- Merged from zqsworld_nearestmarker.cpp ---
namespace src_m7 {
namespace FindNearestMarker
{
struct Point { float x, y, z; };
struct Marker { Point location; byte tail[8]; };
struct Entity
{
    void** methods;
    byte pad[0x230 - 8];
    unsigned poseFlags;
    byte beforeOrigin[0x450 - 0x234];
    Point origin;
    byte beforeFlags[0x5bfc - 0x45c];
    unsigned flags;
};
struct Task
{
    void* unknown;
    Entity* entity;
    byte pad[0x4f8 - 16];
    int index;
    byte beforeTime[0x52c - 0x4fc];
    float lastTime;
};
struct Time { byte pad[0x10]; float current; };
struct Candidate { int index; float distance; };
extern "C" Marker markers_1427C4074[];
extern "C" int markerCount_1427C41B0;
extern "C" Time* globals_14D4EC368;
extern "C" void UpdateTransform_140D00790(Entity*);
}
using namespace FindNearestMarker;

// @decomp va=0x140ca2ed0 symbol=RefreshNearestMarker_140CA2ED0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RefreshNearestMarker_140CA2ED0(Task* task, float distance)
{
    Entity* entity = task->entity;
    if (!(entity->flags & 0x100))
        return;
    float now = globals_14D4EC368->current;
    if (!(now - task->lastTime > 0.55f))
        return;
    int size = 0;
    task->lastTime = now;
    if (static_cast<byte>(entity->poseFlags >> 11) & 1)
        UpdateTransform_140D00790(entity);
    int count = markerCount_1427C41B0;
    Candidate candidates[16];
    int i = 0;
    long long wide;
    if (count > 0)
    {
        float px = entity->origin.x;
        float py = entity->origin.y;
        float pz = entity->origin.z;
        wide = 0;
        const Marker* marker = markers_1427C4074;
        float maxDistance = distance * distance;
        for (; i < count; ++i, ++marker)
        {
            auto& point = static_cast<const volatile Point&>(marker->location);
            float x = point.x;
            float y = point.y;
            x -= px;
            float z = point.z;
            y -= py;
            z -= pz;
            _ReadBarrier();
            float d2 = x * x;
            d2 += y * y;
            d2 += z * z;
            if (d2 > maxDistance)
                continue;
            long long pos = 0;
            const long long n = wide;
            for (; pos < n; ++pos)
            {
                if (candidates[pos].distance > d2)
                    break;
            }
            for (long long dst = n; dst > pos; --dst)
                candidates[dst] = candidates[dst - 1];
            ++size;
            ++wide;
            candidates[pos].distance = d2;
            candidates[pos].index = i;
        }
    }
    for (long long i = 0; i < size; ++i)
    {
        int index = candidates[i].index;
        wide = 0;
        const Marker* marker = &markers_1427C4074[index];
        Entity* owner = task->entity;
        if (!reinterpret_cast<bool (*)(Entity*, const Marker*)>(owner->methods[0x998 / 8])(owner, marker))
            continue;
        owner = task->entity;
        if (reinterpret_cast<bool (*)(Entity*, const Marker*, int, void*)>(owner->methods[0x508 / 8])(owner, marker, 0x84081, nullptr))
        {
            task->index = index;
            return;
        }
    }
}
} // namespace src_m7
