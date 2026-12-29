// @decomp-flags /fp:precise
// @decomp-ltcg
extern "C" __declspec(selectany) int _fltused = 0x9875;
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

