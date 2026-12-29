// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zq2e_reconnect.cpp ---
namespace src_m0 {
namespace
{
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

struct Message;
struct Methods
{
    void* reserved[5];
    bool (*Write)(Message*, Writer*);
    bool (*Reliable)(Message*);
    void* gap;
    int (*Type)(Message*);
    const char* (*Name)(Message*);
};
struct Message
{
    Methods* methods;
    int group;
    bool reliable;
    void* channel;
    void* handler;
    int state, count;
    char level[64], map[32];
    u64 id;
    char mode[32];
};

extern "C" Methods g_SignonMethods_141344CE0;
extern "C" void (*Enter_141296960)(void*), (*Leave_141296968)(void*);
struct Stream
{
    Writer writer;
    byte reserved[32];
};
struct Channel
{
    byte prefix[32];
    void* lock;
    Stream reliable, unreliable;
    byte gap[0x1ab0-0x98];
    int active;

    FORCEINLINE void Send(Message& msg)
    {
        if (!active) return;
        Writer* out = &unreliable.writer;
        if (msg.methods->Reliable(&msg))
            out = &reliable.writer;
        out = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(out))));
        if (out == &unreliable.writer && ((out->bits - out->position) & ~7) < 2048)
            return;

        out = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(out))));
        Enter_141296960(&lock);
        msg.methods->Name(&msg);
        WriteCheckedBits_1401F9620(out, msg.methods->Type(&msg), 7);
        if (!out->overflow)
            msg.methods->Write(&msg, out);
        Leave_141296968(&lock);
    }
};

struct Client
{
    byte header[0x14];
    short userID;
    byte gap[0x369-0x16];
    byte flags[3];
    byte gap2[0x3a0-0x36c];
    Channel* channel;
    byte reserved[8];
    int state;
    byte gap3[0x5a0-0x3b4];
    bool fake;
    byte gap4[0x186a0-0x5a1];
    bool ready;
    byte gap5[0x487c0-0x186a1];
    byte sender[64];
};
struct Listener
{
    void (**vtable)(Listener*, short, const char*);
};
extern "C" {
extern int g_ServerState_16073AE08;
extern Listener* g_Listener_14B383428;
void CancelTransfer_140263A00(void*);
void Reset_14025EF70(Channel*, bool);
void Notify_140312A90();
void FillSignon_140308020(int, Message*);
}
}

// @decomp va=0x140303580 symbol=ClientReconnect_140303580 status=cleaned name=ClientReconnect subsys=network
extern "C" DECOMP_NOINLINE void ClientReconnect_140303580(Client* client)
{
    if (client->userID != -1 && client->state >= 3 && g_ServerState_16073AE08 >= 2)
        g_Listener_14B383428->vtable[4](g_Listener_14B383428, client->userID, "reconnect");
    CancelTransfer_140263A00(client->sender);
    Reset_14025EF70(client->channel, true);
    int old = client->state;
    client->state = 2;
    if (old < 2 && !client->fake)
        Notify_140312A90();

    Message msg;
    msg.reliable = true;
    msg.group = 0;
    msg.channel = nullptr;
    msg.methods = &g_SignonMethods_141344CE0;
    msg.handler = nullptr;
    msg.state = client->state;
    msg.count = -1;
    msg.level[0] = 0;
    msg.map[0] = 0;

    msg.mode[0] = msg.mode[1] = 0;
    msg.id = 0;
    FillSignon_140308020(msg.state, &msg);
    union { Channel* channel; u64 channelAddress; };
    channel = client->channel;
    channel->Send(msg);
    client->flags[2] = client->flags[1] = client->flags[0] = 0;
    client->ready = false;
}

// Fields in the reconnect message use the same bit writer at varying widths.
extern "C" __declspec(dllexport) void WriteReconnectField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m0

// --- Merged from zqnt_angles.cpp ---
namespace src_m1 {
// Network: WriteToBuffer serializers for SVC_CrosshairAngle and SVC_UpdateStringTable.

namespace
{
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
    {
        writer->overflow = true;
        return;
    }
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

extern "C" void WriteSigned_14046D090(Writer*, int, int);

extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);



struct Crosshair
{
    byte header[32];
    float angles[3];
};

static FORCEINLINE void WriteAngle(Writer* writer, float value)
{
    int encoded = static_cast<int>((value / 360.0) * 65536.0);
    WriteCheckedBits_1401F9620(writer, encoded & 0xffff, 16);
}
}

// @decomp va=0x140356f50 symbol=CrosshairAngle_Write_140356F50 status=cleaned name=SVC_CrosshairAngle::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CrosshairAngle_Write_140356F50(Crosshair* msg, Writer* writer)
{
    WriteAngle(writer, msg->angles[0]);
    WriteAngle(writer, msg->angles[1]);
    WriteAngle(writer, msg->angles[2]);
    return !writer->overflow;
}

namespace
{
static FORCEINLINE void WriteFlag(Writer* writer, bool value)
{
    if (writer->position + 1 > writer->bits)
    {
        writer->overflow = true;
        return;
    }
    if (!writer->overflow)
    {
        byte& target = reinterpret_cast<byte*>(writer->data)[static_cast<s64>(writer->position) >> 3];
        if (value)
            target |= 1 << (writer->position & 7);
        else
            target &= ~(1 << (writer->position & 7));
        ++writer->position;
    }
}

static FORCEINLINE int EntryBits(unsigned limit)
{
    int bits = 0;
    while (limit >>= 1)
        ++bits;
    return bits + 1;
}

struct UpdateTable
{
    byte header[32];
    int table, changed, length;
    byte reserved[68];
    void* data;
    int capacity, bits, position;
};

}

// @decomp va=0x1403593f0 symbol=UpdateStringTable_Write_1403593F0 status=cleaned name=SVC_UpdateStringTable::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool UpdateStringTable_Write_1403593F0(UpdateTable* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteCheckedBits_1401F9620(writer, msg->table, EntryBits(32) - 1);
    if (msg->changed == 1)
        WriteFlag(writer, false);
    else
    {
        WriteFlag(writer, true);
        WriteCheckedBits_1401F9620(writer, msg->changed, 16);
    }
    WriteCheckedBits_1401F9620(writer, msg->length, 20);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}
} // namespace src_m1

// --- Merged from zqnt_broadcast.cpp ---
namespace src_m2 {
// Iterates server clients and records/sends a network message to eligible states.

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow, assertOnOverflow;
    const char* debugName;
};

struct Message
{
    struct Methods
    {
        void* reserved[5];
        byte (*WriteToBuffer)(Message*, Writer*);
        bool (*IsReliable)(Message*);
        int (*GetGroup)(Message*);
        int (*GetType)(Message*);
        const char* (*GetName)(Message*);
    }* methods;
};

struct Client
{
    byte pad[16];
    int slot;
    byte pad2[0x334 - 20];
    int start;
    byte pad3[0x378 - 0x338];
    float delay;
    byte pad4[0x3B0 - 0x37C];
    int state;
    byte tail[0x4a4c0 - 0x3b4];
};
struct Stream
{
    int pad;
    int bits;
    int bytes;
    unsigned* data;
};
struct Record
{
    byte pad[16];
    Stream streams[3];
};
struct Recorder
{
    bool active;
    byte pad[39];
    Record* records;
};
struct Var { byte pad[0x6c]; int value; };

extern "C" Var* g_Enabled_1417454F8;
extern "C" Recorder* g_Recorder_1634DE408;
extern "C" int g_Tick_16073AE10;
extern "C" float g_Interval_141740D60;
extern "C" bool Send_140302E60(Client*, Message*, bool, bool);

extern "C" {
static DECOMP_NOINLINE float GetDelay_140302B80(Client* client, int tick)
{
    if (!client->start)
        return 0.f;
    float delay = client->delay;
    return tick - int(delay / g_Interval_141740D60 + 0.5f) < client->start ? 0.f : delay;
}
}

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

static FORCEINLINE bool Write(Writer* writer, Message* message)
{
    message->methods->GetName(message);
    unsigned value = message->methods->GetType(message);
    const int bits = 7;
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return false;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest = (dest & g_WriteMasks_14D40D6A0[offset][bits]) | (value << offset);
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next = (next & g_WriteMasks_14D40D6A0[0][bits - available]) | (value >> available);
    }
    writer->position += bits;
    if (writer->overflow)
        return false;
    return message->methods->WriteToBuffer(message, writer) != 0;
}
}

namespace
{
static FORCEINLINE bool RecordMessage(Client* client, Message* message, bool recordOnly)
{
    if (g_Enabled_1417454F8->value && g_Recorder_1634DE408 && g_Recorder_1634DE408->active)
    {
        bool skip = client->state != 6 && client->state != 8;
        if (message->methods->GetGroup(message) != 2 && !skip)
        {
            bool special = recordOnly || message->methods->GetGroup(message) == 1;
            int slot = client->slot;
            Recorder* recorder = g_Recorder_1634DE408;
            bool reliableMessage = message->methods->IsReliable(message);
            unsigned index = 1;
            if (reliableMessage)
                index = 0;
            if (special)
                index = 2;
            Stream& stream = recorder->records[slot].streams[index];
            Writer writer;
            writer.data = stream.data;
            writer.bits = 262144;
            writer.position = 0;
            writer.overflow = false;
            writer.assertOnOverflow = true;
            writer.debugName = nullptr;
            writer.bytes = 32768;
            writer.position = stream.bits;
            bool result = Write(&writer, message);
            stream.bits = writer.position;
            stream.bytes = (writer.position + 7) >> 3;
            if (message->methods->GetGroup(message) != 3 && !recordOnly && GetDelay_140302B80(client, g_Tick_16073AE10) == 0.f)
                result = result && Send_140302E60(client, message, false, false);
            return result;
        }
    }
    if (recordOnly)
        return true;
    return Send_140302E60(client, message, false, false);
}

struct Server
{
    byte pad[0x3bc];
    int count;
    byte pad2[0x40];
    Client clients[128];
};
}

// @decomp va=0x140312470 symbol=BroadcastMessage_140312470 status=cleaned name=BroadcastMessage subsys=network
extern "C" DECOMP_NOINLINE void BroadcastMessage_140312470(Server* server, Message* message, bool activeOnly, bool recordOnly)
{
    for (int i = 0; i < server->count; ++i)
    {
        Client* client = &server->clients[i];
        if (activeOnly && client->state != 8)
            continue;
        if (client->state < 3)
            continue;
        if (!RecordMessage(client, message, recordOnly))
            message->methods->IsReliable(message);
    }
}

extern "C" __declspec(dllexport) float QueryBroadcastDelay(Client* client, int tick)
{
    return GetDelay_140302B80(client, tick);
}
} // namespace src_m2

// --- Merged from zqnt_progress.cpp ---
namespace src_m3 {
// Reads Origin enumeration progress records under lock and reports error-level metrics.

namespace
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}


struct Record
{
    byte pad[8];
    const char* name;
    byte reserved[104];
    double value;
    const char* text;
    double next;
    const char* nextText;
    byte tail[40];

    static void* operator new[](size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }
};

extern "C" void EndRead_1410A2BE0(void*);

extern "C" int Read_1410A37C0(void*, Record*, size_t, size_t, size_t, size_t*);

static_assert(sizeof(Record) == 192, "Record layout");
struct CriticalSection { u64 data[5]; };
struct MetricSetting { byte pad[0x6c]; int enabled; };
extern "C" CriticalSection g_Lock_160697B30;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" const char** g_Names_160697A80;
extern "C" int g_Count_160697A98;
extern "C" char** g_Labels_160697AA0;
extern "C" unsigned* g_Values_160697AC0;
extern "C" char** g_Next_160697AE0;
extern "C" bool g_Complete_1634F16A4;
extern "C" int g_ErrorLevel_1634F16A8;
extern "C" MetricSetting* g_Metrics_141871D58;
extern "C" void SubmitMetric_140234980(const char*, ...);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
}

// @decomp va=0x1403308d0 symbol=ReadProgress_1403308D0 status=cleaned name=ReadProgress subsys=network
extern "C" DECOMP_NOINLINE int ReadProgress_1403308D0(void*, void* reader, size_t count, size_t, int)
{
    EnterCriticalSection(&g_Lock_160697B30);
    int numNames = g_Count_160697A98;
    Record* records = new Record[count];
    size_t received = 0;
    int result = Read_1410A37C0(reader, records, count * sizeof(Record), 0, count, &received);
    if (!result)
    {
        for (int i = 0; size_t(i) < count; ++i)
        {

            const char* name = records[i].name;
            for (int j = 0; j < numNames; ++j)
            {
                if (Compare_140466D30(name, g_Names_160697A80[j]))
                    continue;
                char* text = g_Labels_160697AA0[j];
                Copy_1411BD6D0(text, records[i].text, 16);
                text[15] = 0;
                _ReadWriteBarrier();
                g_Values_160697AC0[j] = unsigned(records[i].value * 100.0 + 0.5);
                if (records[i].next > records[i].value)
                {
                    text = g_Next_160697AE0[j];
                    Copy_1411BD6D0(text, records[i].nextText, 16);
                    text[15] = 0;
                }
                break;
            }
        }
        g_Complete_1634F16A4 = true;
    }
    else
    {
        g_ErrorLevel_1634F16A8 = result;
        if (g_Metrics_141871D58->enabled)
            SubmitMetric_140234980("s_origin.errorLevel.%s.%d:1|c\n", "OriginReadEnumerationSync", result);
    }
    EnsureAllocator();
    g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, records);
    EndRead_1410A2BE0(reader);
    LeaveCriticalSection(&g_Lock_160697B30);
    return result;
}
} // namespace src_m3

// --- Merged from zqnt_record.cpp ---
namespace src_m4 {
// Records or dispatches a network message to a client or active demo recorder.

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow, assertOnOverflow;
    const char* debugName;
};

struct Message
{
    struct Methods
    {
        void* reserved[5];
        byte (*WriteToBuffer)(Message*, Writer*);
        bool (*IsReliable)(Message*);
        int (*GetGroup)(Message*);
        int (*GetType)(Message*);
        const char* (*GetName)(Message*);
    }* methods;
};

struct Client
{
    byte pad[16];
    int slot;
    byte pad2[0x334 - 20];
    int start;
    byte pad3[0x378 - 0x338];
    float delay;
    byte pad4[0x3B0 - 0x37C];
    int state;
};
struct Stream
{
    int pad;
    int bits;
    int bytes;
    unsigned* data;
};
struct Record
{
    byte pad[16];
    Stream streams[3];
};
struct Recorder
{
    bool active;
    byte pad[39];
    Record* records;
};
struct Var { byte pad[0x6c]; int value; };

extern "C" Var* g_Enabled_1417454F8;
extern "C" Recorder* g_Recorder_1634DE408;
extern "C" int g_Tick_16073AE10;
extern "C" float g_Interval_141740D60;
extern "C" bool Send_140302E60(Client*, Message*, bool, bool);

extern "C" {
static DECOMP_NOINLINE float GetDelay_140302B80(Client* client, int tick)
{
    if (!client->start)
        return 0.f;
    float delay = client->delay;
    return tick - int(delay / g_Interval_141740D60 + 0.5f) < client->start ? 0.f : delay;
}
}

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

static FORCEINLINE bool Write(Writer* writer, Message* message)
{
    message->methods->GetName(message);
    unsigned value = message->methods->GetType(message);
    const int bits = 7;
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        return false;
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
    if (writer->overflow)
        return false;
    return message->methods->WriteToBuffer(message, writer) != 0;
}
}

// @decomp va=0x140302bc0 symbol=RecordMessage_140302BC0 status=cleaned name=RecordMessage subsys=network
extern "C" DECOMP_NOINLINE bool RecordMessage_140302BC0(Client* client, Message* message, bool recordOnly, bool reliable, bool voice)
{
    if (g_Enabled_1417454F8->value && g_Recorder_1634DE408 && g_Recorder_1634DE408->active)
    {
        bool skip = client->state != 6 && client->state != 8;
        if (message->methods->GetGroup(message) != 2 && !skip)
        {
            bool special = recordOnly || message->methods->GetGroup(message) == 1;
            int slot = client->slot;
            Recorder* recorder = g_Recorder_1634DE408;
            size_t index = message->methods->IsReliable(message) || reliable ? 0 : 1;
            if (special)
                index = 2;
            Stream& stream = recorder->records[slot].streams[index];
            Writer writer;
            writer.data = stream.data;
            writer.bits = 262144;
            writer.position = 0;
            writer.overflow = false;
            writer.assertOnOverflow = true;
            writer.debugName = nullptr;
            writer.bytes = 32768;
            writer.position = stream.bits;
            bool result = Write(&writer, message);
            stream.bits = writer.position;
            stream.bytes = (writer.position + 7) >> 3;
            if (message->methods->GetGroup(message) != 3 && !recordOnly && GetDelay_140302B80(client, g_Tick_16073AE10) == 0.f)
                result = result && Send_140302E60(client, message, reliable, voice);
            return result;
        }
    }
    if (recordOnly)
        return true;
    return Send_140302E60(client, message, reliable, voice);
}

extern "C" __declspec(dllexport) float QueryDelay(Client* client, int tick)
{
    return GetDelay_140302B80(client, tick);
}
} // namespace src_m4

// --- Merged from zqnt_settings.cpp ---
namespace src_m5 {
// Network: updates client rate and userinfo settings clamped to server limits.

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
    byte flags;
    u16 high;
};


extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}

struct Setting
{
    byte reserved[0x6c];
    int value;
};
struct Channel
{
    byte reserved[0x1b0];
    int maxRoutable;
};
struct KeySystem
{
    struct Methods
    {
        void *reserved[4];
        const char *(*name)(KeySystem *, int);
    } *methods;
};
struct ClientEvents
{
    struct Methods
    {
        void *reserved[7];
        void (*changed)(ClientEvents *, u16);
    } *methods;
};
struct Client
{
    byte pad[0x10];
    int slot;
    u16 id;
    byte pad2[0x31c - 0x16];
    bool goodReputation;
    byte pad3[0x360 - 0x31d];
    KeyValues *settings;
    bool dirty;
    void *server;
    byte pad4[0x3a0 - 0x378];
    Channel *channel;
    byte pad5[0x3dc - 0x3a8];
    char datacenter[64];
    byte pad6[0x10];
    bool communityValid;
    int community;
    byte pad7[0x5a0 - 0x434];
    bool fake;
    byte pad8[2];
    bool local;
    byte pad9[12];
    int updateTicks;
    byte pad10[0x4a400 - 0x5b4];
    bool loopback;
};
extern "C" const char match_myDatacenter_141328CF0[];
extern "C" Setting *g_MaxRate_141843858;
extern "C" Setting *g_MinRate_141842A78;
extern "C" Setting *g_CheckPlaylist_14173A7B8;
extern "C" float g_TickInterval_141740D60;
extern "C" bool g_Mode_14B37C844, g_Mode_14B37CA23, g_Mode_14B37C845, g_Mode_14B37C52E;
extern "C" bool g_ServerFlag_16073AEEA;
extern "C" int g_ServerMode_1634DE458;
extern "C" KeyValues *g_Playlist_16705B9F0;
extern "C" KeySystem g_Keys_141F105C0;
extern "C" ClientEvents *g_Events_14B383428;
extern "C" void Copy_1401F9C10(char *, const char *, size_t);
extern "C" void CheckName_1402790C0(const char *);
extern "C" void Record_140234980(const char *, ...);
extern "C" void Update_14030F540(void *, int);

static FORCEINLINE int GetInt(KeyValues *settings, const char *key, int fallback)
{
    KeyValues *value = FindKey_1404744E0(settings, key, false);
    return value ? ReadInt(value) : fallback;
}
static FORCEINLINE int Clamp(int value, int minimum, int maximum)
{
    return value < minimum ? minimum : value > maximum ? maximum : value;
}
static FORCEINLINE const char *PlaylistName(KeyValues *key)
{
    if (!key)
        return nullptr;
    return g_Keys_141F105C0.methods->name(&g_Keys_141F105C0, (key->high << 8) | key->reserved[3]);
}
static FORCEINLINE const char *GetDatacenter(Client *client, const char *key)
{
    if (client->settings && *key)
    {
        const char *value = GetString_140474AE0(client->settings, key, "");
        if (*value)
            return value;
        KeyValues *item = FindKey_1404744E0(client->settings, key, false);
        if ((item && item->type) || client->fake || client->local)
            return value;
    }
    return "";
}
}

// @decomp va=0x140307ad0 symbol=Client_UpdateUserSettings_140307AD0 status=cleaned name=CClient::UpdateUserSettings subsys=network
extern "C" DECOMP_NOINLINE void Client_UpdateUserSettings_140307AD0(Client *client)
{
    client->loopback = GetInt(client->settings, "voice_loopback", 0) != 0;
    int rate = GetInt(client->settings, "cl_updaterate_mp", 20);
    if (g_MaxRate_141843858->value > 0)
        rate = Clamp(rate, 1, g_MaxRate_141843858->value);
    if (g_MinRate_141842A78->value > 0)
        rate = Clamp(rate, g_MinRate_141842A78->value, 100);
    rate = Clamp(rate, 1, 100);
    client->updateTicks = int((1.0f / rate) / g_TickInterval_141740D60 + 0.5f);

    int packetSize = GetInt(client->settings, "net_maxroutable", 1200);
    if (client->channel)
        client->channel->maxRoutable = packetSize;
    Copy_1401F9C10(client->datacenter, GetDatacenter(client, match_myDatacenter_141328CF0), 64);
    const char *playlist = GetString_140474AE0(client->settings, "match_playlist", "");
    if (!g_Mode_14B37C844 && !g_Mode_14B37CA23 && !g_Mode_14B37C845 && !g_Mode_14B37C52E)
    {
        KeyValues *active = g_Playlist_16705B9F0;
        const char *name;
        if (!active)
            name = nullptr;
        else
        {
            name = PlaylistName(active);
            active = g_Playlist_16705B9F0;
        }
        if (strcmp(playlist, name) && !client->fake && !g_ServerFlag_16073AEEA &&
            g_CheckPlaylist_14173A7B8->value)
        {
            if (strlen(playlist) >= 1)
            {
                CheckName_1402790C0(playlist);
                active = g_Playlist_16705B9F0;
            }
            Record_140234980("dedi.wrongPlaylist.theirs.%s.ours.%s:1|c\n", playlist, PlaylistName(active));
        }
    }
    int community = GetInt(client->settings, "community", 1);
    if (client->community != community)
    {
        client->community = community;
        client->communityValid = false;
    }
    if (g_ServerMode_1634DE458 != 2)
        client->goodReputation = GetInt(client->settings, "match_goodReputation", 1) != 0;
    Update_14030F540(client->server, client->slot);
    client->dirty = false;
    g_Events_14B383428->methods->changed(g_Events_14B383428, client->id);
}
} // namespace src_m5

// --- Merged from zqsl_client.cpp ---
namespace src_m6 {
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct Manager
{
    struct Methods
    {
        void* slots[6];
        void (*Select)(Manager*, int);
        void* pad[8];
        void (*Mark)(Manager*, const char*, int, bool);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* slots[11];
        void (*Transition)(Engine*, int, int);
        void* pad[23];
        void (*Disconnect)(Engine*);
        void* reserved;
        bool (*Paused)(Engine*);
    }* methods;
};
struct Var
{
    struct Methods
    {
        void* slots[16];
        void (*Set)(Var*, int);
    }* methods;
    byte pad[0x64];
    int value;
};
struct Channel
{
    byte pad[0xd8];
    double lastReceived;
    byte pad1[0x16c - 0xe0];
    float timeout;
    byte pad2[0x1ab0 - 0x170];
    int state;
};

extern "C" Manager g_Manager_14180A080;
extern "C" Var* g_Enabled_14173E938;
extern "C" Var* g_Flag_14173C018;
extern "C" int g_Frame_14B37D06C;
extern "C" int g_Last_1427D7C8C;
extern "C" int g_State_14180A128;
extern "C" bool g_Pending_14B37D96B;
extern "C" Engine g_Engine_141741310;
extern "C" bool g_Paused_14180A1F0;
extern "C" bool g_Running_14B37D969;
extern "C" bool g_UseTicks_141822D48;
extern "C" s64 g_ClientTick_14180A1D4;
extern "C" int g_Tick_141809DE0;
extern "C" float g_Interval_141740D60;
extern "C" float g_ClientTime_14180A140;
extern "C" float g_Time_141809DB0;
extern "C" float g_ClientDelta_141822D58;
extern "C" float g_Delta_141809DD0;
extern "C" Var* g_Defer_141809088;
extern "C" Var* g_CheckState_141807F28;
extern "C" byte g_Client_14180A098[];
extern "C" Channel* g_Channel_14180A0F0;
extern "C" double g_Clock_14B37C838;
struct Packet
{
    byte pad[0x28];
    int* data;
    byte pad1[8];
    bool overflow;
    byte pad2[0x17];
    unsigned word;
    int available;
    const unsigned* next;
    const unsigned* end;

    FORCEINLINE void SkipHeader()
    {
        int left = available;
        if (left > 32)
        {
            available -= 32;
            word = 0;
            return;
        }
        available = left == 32 ? 32 : left;
        if (next == end)
        {
            ++next;
            available = 1;
            if (left < 32)
                overflow = true;
            word = 0;
        }
        else if (next > end)
        {
            overflow = true;
            word = 0;
        }
        else
        {
            word = *next++;
            if (left < 32 && !overflow)
                word >>= 32 - left;
        }
    }
};

struct Handler
{
    struct Methods
    {
        void* reserved;
        void (*Receive)(Handler*, Packet*);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        byte* (*Allocate)(Allocator*, size_t);
    }* methods;
};
struct Sample { float elapsed; byte reserved[56]; };
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" bool g_Stop_14B37C972;
extern "C" Var* g_Reset_141739DB8;
extern "C" double Time_140466C00();
extern "C" byte g_BufferPool_160676E90[];
extern "C" byte g_SampleLock_1634E13A8[];
extern "C" unsigned g_SampleIndex_1634DE4C4;
extern "C" Sample g_Samples_1634DE4E0[];
extern "C" __declspec(dllimport) byte* InterlockedPopEntrySList(void*);
extern "C" __declspec(dllimport) byte* InterlockedPushEntrySList(void*, void*);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Packet* NextPacket_140265970(int, byte*, bool);
extern "C" Channel* FindChannel_140264920(int, Packet*);
extern "C" void ProcessPacket_1402630C0(Channel*, Packet*);

static FORCEINLINE byte* Allocate(size_t bytes)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator->methods->Allocate(allocator, bytes);
}

extern "C" {
static DECOMP_NOINLINE void Process_140265D60(int socket, Handler* handler, int header, bool active, void* = nullptr)
{
    if (g_Stop_14B37C972)
    {
        if (g_Reset_141739DB8->value)
            g_Stop_14B37C972 = false;
        return;
    }
    float start = float(Time_140466C00());
    byte* entry = InterlockedPopEntrySList(g_BufferPool_160676E90);
    if (!entry)
    {
        byte* raw = Allocate(0x40037);
        if (raw)
        {
            entry = reinterpret_cast<byte*>((reinterpret_cast<u64>(raw) + 23) & ~u64(15));
            reinterpret_cast<byte**>(entry)[-1] = raw;
        }
    }
    byte* buffer = reinterpret_cast<byte*>(reinterpret_cast<u64>(entry) + 16);
    if (!buffer)
        buffer = Allocate(0x40010);
    while (Packet* packet = NextPacket_140265970(socket, buffer, active))
    {
        if (*packet->data == header)
        {
            packet->SkipHeader();
            handler->methods->Receive(handler, packet);
        }
        else
        {
            if (Channel* channel = FindChannel_140264920(socket, packet))
                ProcessPacket_1402630C0(channel, packet);
            if (g_Stop_14B37C972)
                break;
        }
    }
    InterlockedPushEntrySList(g_BufferPool_160676E90, buffer - 16);
    float elapsed = float(Time_140466C00() - start);
    EnterCriticalSection(g_SampleLock_1634E13A8);
    g_Samples_1634DE4E0[g_SampleIndex_1634DE4C4].elapsed = elapsed;
    LeaveCriticalSection(g_SampleLock_1634E13A8);
}

// Other callers supply their own socket, handler and packet header.
__declspec(dllexport) DECOMP_NOINLINE void ProcessClientPackets(int socket, Handler* handler, int header, bool active)
{
    Process_140265D60(socket, handler, header, active);
}
}

extern "C" void Warning_140210590(int, const char*, ...);
extern "C" void Disconnect_14023CCA0(bool);

static FORCEINLINE void Mark(int line, bool active)
{
    g_Manager_14180A080.methods->Mark(&g_Manager_14180A080,
        "c:\\depot\\r5launch\\src\\engine\\client\\cl_main.cpp", line, active);
}
static FORCEINLINE bool Running()
{
    return !g_Paused_14180A1F0 && g_Running_14B37D969 && !g_Engine_141741310.methods->Paused(&g_Engine_141741310);
}
static FORCEINLINE bool TimedOut(Channel* channel)
{
    if (!channel || channel->timeout < 0.0f)
        return false;
    bool timedOut = g_Clock_14B37C838 > channel->lastReceived + channel->timeout;
    if (timedOut && g_CheckState_141807F28->value)
        timedOut = channel->state != 1;
    return timedOut;
}
}

// @decomp va=0x1402bdba0 symbol=ClientFrame_1402BDBA0 status=cleaned name=ClientFrame subsys=network
extern "C" DECOMP_NOINLINE void ClientFrame_1402BDBA0()
{
    g_Manager_14180A080.methods->Select(&g_Manager_14180A080, 0);
    Mark(492, false);
    if (g_Enabled_14173E938->value)
    {
        if (g_Flag_14173C018->value)
        {
            if (g_Last_1427D7C8C != g_Frame_14B37D06C - 1)
            {
                g_Flag_14173C018->methods->Set(g_Flag_14173C018, 0);
                return;
            }
        }
        else
        {
            g_Last_1427D7C8C = g_Frame_14B37D06C;
            return;
        }
    }
    Mark(497, true);
    if (g_State_14180A128 == 8 && g_Pending_14B37D96B)
        g_Engine_141741310.methods->Transition(&g_Engine_141741310, -1, 0);
    if (g_State_14180A128 == 9 && g_Pending_14B37D96B)
        g_Engine_141741310.methods->Transition(&g_Engine_141741310, 1, 0);
    if (Running())
    {
        g_Tick_141809DE0 = int(_mm_cvtsi128_si64(_mm_cvtsi64_si128(g_ClientTick_14180A1D4)));
        g_Time_141809DB0 = g_UseTicks_141822D48 ? g_Tick_141809DE0 * g_Interval_141740D60 : g_ClientTime_14180A140;
    }
    float delta = Running() ? g_ClientDelta_141822D58 : 0.0f;
    g_Delta_141809DD0 = delta;
    if (!g_Defer_141809088->value)
        Process_140265D60(0, reinterpret_cast<Handler*>(g_Client_14180A098), -1, true);
    if (g_State_14180A128 >= 2 && TimedOut(g_Channel_14180A0F0))
    {
        Warning_140210590(1, "#DISCONNECT_TIMEDOUT_NETCHAN");
        g_Engine_141741310.methods->Disconnect(&g_Engine_141741310);
        Disconnect_14023CCA0(true);
        return;
    }
    Mark(603, false);
}
} // namespace src_m6

// --- Merged from zqsl_signon.cpp ---
namespace src_m7 {
extern "C" __declspec(selectany) int _fltused = 0x9875;
namespace
{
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

struct Message;
struct Methods
{
    void* reserved[5];
    bool (*Write)(Message*, Writer*);
    bool (*Reliable)(Message*);
    void* gap;
    int (*Type)(Message*);
    const char* (*Name)(Message*);
};
struct Message
{
    Methods* methods;
    int group;
    bool reliable;
    void* channel;
    byte header[0x40 - 0x18];
    int slot;
    byte payload[0x830 - 0x44];
};
extern "C" Methods g_InfoMethods_141344E48;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Stream
{
    Writer writer;
    byte reserved[32];
};
static FORCEINLINE Writer* WriterPointer(Writer* out)
{
    return reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(out))));
}

struct Channel
{
    byte prefix[32];
    void* lock;
    Stream reliable, unreliable;
    byte gap0[0xe8 - 0x98];
    int rate;
    byte gap1[0x16c - 0xec];
    float timeout;
    byte gap[0x1ab0 - 0x170];
    int active;

    FORCEINLINE void Send(Message& msg)
    {
        if (!active) return;
        Writer* out = &unreliable.writer;
        if (msg.methods->Reliable(&msg))
            out = &reliable.writer;
        out = WriterPointer(out);
        if (out == &unreliable.writer && ((out->bits - out->position) & ~7) < 2048)
            return;

        out = WriterPointer(out);
        AcquireSRWLockExclusive(&lock);
        msg.methods->Name(&msg);
        WriteCheckedBits_1401F9620(out, msg.methods->Type(&msg), 7);
        if (!out->overflow)
            msg.methods->Write(&msg, out);
        ReleaseSRWLockExclusive(&lock);
    }
};

struct Client
{
    byte header[16];
    int slot;
    u16 userID;
    byte gap[0x369 - 0x16];
    bool connected, pending, joined;
    byte reserved[4];
    void* server;
    byte pad[0x3a0 - 0x378];
    Channel* channel;
    byte pad2[8];
    int state;
};
struct Listener
{
    struct Vtable
    {
        void* reserved;
        void (*Connect)(Listener*, u16);
        void* unused;
        void (*Activate)(Listener*, u16, bool);
    }* methods;
};
struct Var { byte pad[0x6c]; int value; };

extern "C" {
float Timeout_140211220();
float Timeout_1402112C0();
extern Var* g_AllowPending_141843158;
extern Listener* g_Listener_14B383428;
extern volatile bool g_Public_163442368;
extern unsigned g_Mode_14184500C;
extern Var* g_UseInitialRate_141842D98;
extern Var* g_InitialRate_141842ED8;
extern Var* g_MaxRate_141740538;
extern Var* g_SendInfo_141844618;
void Configure_14025FCE0(Channel*, bool, int, int);
void Prepare_140303D30(Client*);
void Activate_140303AE0(Client*);
void FillInfo_14030F680(void*, Message*);
void Transmit_140261D10(Channel*, bool);

static DECOMP_NOINLINE void ClampTimeout_14025FC90(Channel* channel)
{
    float timeout = channel->timeout;
    if (timeout > 3600.0f)
        channel->timeout = 3600.0f;
    else if (timeout <= 0.0f)
        channel->timeout = -1.0f;
    else if (timeout < 3.0f)
        channel->timeout = 3.0f;
}
}
}

// @decomp va=0x1403032d0 symbol=SignonState_1403032D0 status=cleaned name=SignonState subsys=network
extern "C" DECOMP_NOINLINE bool SignonState_1403032D0(Client* client, int state)
{
    float activeTimeout = Timeout_140211220();
    float initialTimeout = Timeout_1402112C0();
    int current = client->state;
    if (state != current)
    {
        if (state == 3 && g_AllowPending_141843158->value)
            client->pending = true;
        return true;
    }

    if (state == 2)
    {
        g_Listener_14B383428->methods->Connect(g_Listener_14B383428, client->userID);
        Channel* channel = client->channel;
        channel->timeout = initialTimeout;
        ClampTimeout_14025FC90(channel);
        Configure_14025FCE0(client->channel, true, 0x40000, 0);
    }
    else if (state == 8 && !client->joined)
    {
        Channel* channel = client->channel;
        bool isPublic = g_Public_163442368;
        channel->timeout = activeTimeout;
        ClampTimeout_14025FC90(channel);
        g_Listener_14B383428->methods->Activate(g_Listener_14B383428, client->userID, isPublic);
        client->joined = true;
    }

    client = reinterpret_cast<Client*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(client))));
    if (client->channel && g_Mode_14184500C - 1 <= 1)
    {
        auto* setting = g_UseInitialRate_141842D98->value && current != 8 ? g_InitialRate_141842ED8 : g_MaxRate_141740538;
        float rate = float(setting->value);
        client->channel->rate = int(rate < 1000.0f ? 1000.0f : rate > 1.0e9f ? 1.0e9f : rate);
    }
    switch (current)
    {
    case 2:
        client->connected = true;
        _ReadWriteBarrier();
        if (g_SendInfo_141844618->value)
        {
            Message msg;
            msg.reliable = true;
            msg.group = 0;
            msg.channel = nullptr;
            msg.methods = &g_InfoMethods_141344E48;
            msg.slot = client->slot;
            FillInfo_14030F680(client->server, &msg);
            client->channel->Send(msg);
            Transmit_140261D10(client->channel, false);
        }
        break;
    case 3:
        client->pending = true;
        break;
    case 4:
        client->pending = false;
        Prepare_140303D30(client);
        break;
    case 6:
        Activate_140303AE0(client);
        break;
    }
    return true;
}

extern "C" __declspec(dllexport) void WriteSignonField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m7
