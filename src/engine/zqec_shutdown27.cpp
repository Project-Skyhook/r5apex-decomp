// @decomp-ltcg
// Sends an optional disconnect reason, notifies the handler, removes the socket, and closes the net channel.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow;

};
struct Address
{
    int type;
    byte ip[16];
    u16 port;
    byte pad;
    byte flags;
};
struct Handler
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Closed(const char*, bool) = 0;
};
struct Message
{
    virtual void Release(int) = 0;
};
struct Channel
{
    bool permanent, closed, pad, closing;
    byte filler[0x5c];
    BitWriter writer;
    byte pad2[0x58];
    int socket;
    byte pad3[0x170 - 0xd4];
    Handler* handler;
    Message** messages;
    s64 capacity, grow;
    int count;
    void* reserved;
    byte pad4[0x1ab0 - 0x1a0];
    Address remote;
};
struct Setting
{
    byte pad[0x6c];
    int value;
};
extern "C" Setting* g_Silent_14173DE18;
extern "C" int g_Event_14B37CA28;
extern "C" void Reset_14025EF70(Channel*, bool);
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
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
__declspec(dllexport) DECOMP_NOINLINE void WriteShutdownBits(BitWriter* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}


extern "C" void WriteString_14046DE30(BitWriter*, const char*);
extern "C" void Send_140261D10(Channel*, int);
extern "C" void Signal_14045BF20(int, int, s64);
extern "C" void Remove_140264300(Address*);
extern "C" void Close_140264ED0(Channel*, bool);

// @decomp va=0x14025f190 symbol=ShutdownChannel_14025F190 status=cleaned name=CNetChan::Shutdown subsys=engine_core
extern "C" void ShutdownChannel_14025F190(Channel* channel, const char* reason, bool crash, bool destroy)
{
    if (channel->socket < 0)
        return;
    channel->closing = true;
    Reset_14025EF70(channel, true);
    if (reason && !g_Silent_14173DE18->value)
    {
        WriteCheckedBits_1401F9620(&channel->writer, 1, 7);
        WriteString_14046DE30(&channel->writer, reason);
        Send_140261D10(channel, 0);
    }
    int event = g_Event_14B37CA28;
    channel->socket = -1;
    if (event)
        Signal_14045BF20(event, 0, -1);
    Address& addr = channel->remote;
    Remove_140264300(&addr);
    memset(addr.ip, 0, sizeof(addr.ip));
    addr.port = 0;
    addr.type = 0;
    addr.flags = 0;
    if (channel->handler)
    {
        channel->handler->Closed(reason, crash);
        channel->handler = nullptr;
    }
    for (int i = 0; i < channel->count; ++i)
        if (channel->messages[i])
            channel->messages[i]->Release(1);
    channel->count = 0;
    if (channel->grow >= 0)
    {
        if (channel->messages)
        {
            GetMemAlloc()->Free(channel->messages);
            channel->messages = nullptr;
        }
        channel->capacity = 0;
    }
    channel->reserved = nullptr;
    if (!channel->permanent && destroy)
        Close_140264ED0(channel, true);
    else
    {
        Close_140264ED0(channel, false);
        channel->closed = true;
    }
}
