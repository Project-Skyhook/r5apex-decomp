// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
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
