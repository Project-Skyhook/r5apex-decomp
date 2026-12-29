// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace ChatRecipient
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
using namespace ChatRecipient;

extern "C" void Destroy_140E012D0(Filter*);

inline ChatRecipient::Filter::~Filter()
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

namespace ChatMessage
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
using namespace ChatMessage;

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

struct Setting { u8 pad[0x6c]; int value; };
extern "C" Setting *forceTeams_1423DCC38, *restrictChat_14234A768;

static FORCEINLINE void WriteFlag(Writer* writer, bool set)
{
    if (writer->position + 1 > writer->bits)
        writer->overflow = true;
    else if (!writer->overflow)
    {
        u64 address;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(writer->data), &address);
        byte& data = ((byte*)address)[(s64)_mm_cvtsi128_si64(_mm_cvtsi64_si128(writer->position >> 3))];
        if (set)
            data |= 1L << (_mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position & 7)));
        else
            data &= ~(1L << (_mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position & 7))));
        ++writer->position;
    }
}

// @decomp va=0x140d59e40 symbol=SayText_140D59E40 status=cleaned name=CServerGameDLL__OnReceivedSayTextMessage subsys=server_and_world
extern "C" DECOMP_NOINLINE void SayText_140D59E40(void*, int client, const char* message, bool teamOnly)
{
    u8* sender = GetPlayer(g_globals_14D4EC368, client);
    if (!sender)
        return;
    if (forceTeams_1423DCC38->value)
        teamOnly = !teamOnly ? true : teamOnly;
    float& lastMessage = *(float*)(sender + 0x6c2c);
    float now = *(float*)((byte*)g_globals_14D4EC368 + 0x10);
    lastMessage = lastMessage > now ? lastMessage : now;
    Setting*& chat = restrictChat_14234A768;
    bool restricted = chat->value && sender[0x499];
    for (int i = 1; i <= g_globals_14D4EC368->maxPlayers; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (!player)
            continue;
        if (player != sender)
        {
            if (teamOnly && *(int*)(sender + 0x594) != *(int*)(player + 0x594))
                continue;
            if (restricted && !player[0x499])
                continue;
        }
        Filter filter;
        filter.methods = singleMethods_1414DB620;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
        filter.growSize = 0;
        filter.reliable = filter.init = false;
        filter.count = 0;
        filter.useExclusion = filter.delay = false;
        AddRecipient(&filter, player);
        filter.reliable = true;
        BeginMessage_140D5FBF0(&filter, "SayText", 2);
        short slot = *(short*)(sender + 0x58);
        SendByte(slot != -1 ? slot : 0);
        if (!message_14D4ECAF0)
            Warning_140464C60("WriteString called with no active message\n");
        WriteString_14046DE30(message_14D4ECAF0, message);
        if (!message_14D4ECAF0)
            Warning_140464C60("WriteBool called with no active message\n");
        Writer* writer = (Writer*)message_14D4ECAF0;
        WriteFlag(writer, teamOnly);
        WriteFlag(writer, restricted);
        reinterpret_cast<void(*)(Engine*)>(engine_14D4EC388->methods[29])(engine_14D4EC388);
        message_14D4ECAF0 = nullptr;
    }
}

extern "C" __declspec(dllexport) void WriteSayTextField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
