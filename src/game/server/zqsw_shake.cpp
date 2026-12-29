// Server world: sends a screen-shake user message to a player.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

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
