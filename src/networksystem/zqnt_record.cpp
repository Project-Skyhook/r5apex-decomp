// @decomp-ltcg
// @decomp-flags /fp:precise
// Records or dispatches a network message to a client or active demo recorder.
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
