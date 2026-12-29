// Engine networking: serializes a store offer purchase user message.
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
struct Message
{
    struct Methods
    {
        void* slots[5];
        bool (*Write)(Message*, Writer*);
        bool (*Reliable)(Message*);
        void* unused;
        int (*Type)(Message*);
        int (*Group)(Message*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    byte pad[16];
    void* buffer;
    bool overflow;
    s64 limit;
    s64 length;
    byte reserved[32];
    Writer writer;
};
struct Channel
{
    byte pad[32];
    void* lock;
    Writer reliable;
    byte other[24];
    Writer unreliable;
    byte reserved[0x1a30];
    int type;
};
extern "C" Channel* g_Channel_14180A0F0;
extern "C" Message::Methods g_MessageMethods_14133C5A0;
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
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
    writer->pos += bits;
}
__declspec(dllexport) DECOMP_NOINLINE void WriteOfferBits(Writer* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}


extern "C" void WriteBits_14046D130(Writer*, const void*, s64);
extern "C" void Error_140464C60(const char*, ...);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

// @decomp va=0x1402a7c70 symbol=SendOffer_1402A7C70 status=cleaned name=SendOffer subsys=engine_core
extern "C" void SendOffer_1402A7C70(int id, byte option, byte quantity, u64 count, u16* items, u16* extra)
{
    Message msg;
    byte storage[528];
    msg.limit = -1;
    msg.group = 0;
    msg.channel = nullptr;
    msg.methods = &g_MessageMethods_14133C5A0;
    msg.overflow = false;
    msg.buffer = nullptr;
    msg.length = 0;
    Writer& out = msg.writer;
    out.overflow = false;
    out.assertOverflow = true;
    msg.reliable = true;
    out.data = (unsigned*)storage;
    out.bytes = sizeof(storage);
    out.bits = sizeof(storage) * 8;
    out.pos = 0;
    out.name = nullptr;
    WriteCheckedBits_1401F9620(&out, 3, 8);
    WriteBits_14046D130(&out, &id, 32);
    WriteBits_14046D130(&out, &option, 8);
    WriteBits_14046D130(&out, &quantity, 8);
    WriteCheckedBits_1401F9620(&out, (unsigned)count, 32);
    WriteCheckedBits_1401F9620(&out, ((unsigned*)&count)[1], 32);
    for (u64 i = 0; i < count; ++i)
        WriteBits_14046D130(&out, &items[i], 16);
    for (int i = 0; i < 4; ++i)
        WriteBits_14046D130(&out, &extra[i], 16);
    if (out.overflow)
        Error_140464C60("%s() overflowed on buf[%d].\n", "MTX_SendUserMsg_PurchaseStoreOffer", out.bytes);
    Channel* channel = g_Channel_14180A0F0;
    if (channel->type)
    {
        msg.methods->Reliable(&msg);
        Writer* writer = &channel->reliable;
        if (writer == &channel->unreliable && ((writer->bits - writer->pos) & ~7) < 2048)
            return;
        AcquireSRWLockExclusive(&channel->lock);
        msg.methods->Group(&msg);
        writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)writer)));
        WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
        if (!writer->overflow)
            msg.methods->Write(&msg, writer);
        channel = reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)channel)));
        ReleaseSRWLockExclusive(&channel->lock);
    }
}
