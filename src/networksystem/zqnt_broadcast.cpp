// @decomp-ltcg
// @decomp-flags /fp:precise
// Iterates server clients and records/sends a network message to eligible states.
#include "tier0/platform.h"
#include <intrin.h>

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
