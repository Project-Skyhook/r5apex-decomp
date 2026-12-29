// Engine networking: validates and processes an incoming network packet against timing thresholds.
// @decomp-flags /fp:precise
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

};
struct Address
{
    int type;
    byte ip[16];
    u16 port;
    byte flags, channel;
};
struct Packet
{
    Address source;
    byte pad[24];
    MessageReader reader;
    int size, wireSize;
};
struct Handler
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void PacketStart(int, int) = 0;
    virtual void PacketEnd() = 0;
};
struct Channel
{
    byte pad0[8];
    int sequence, acknowledged;
    byte pad1[0xc8];
    double last;
    byte pad2[8];
    int rate;
    byte pad3[0x84];
    Handler* handler;
    byte pad4[0x1938];
    Address remote;
};
struct Variable
{
    byte pad[104];
    float value;
};
extern "C" byte g_ZeroIP_14D40E728[16];
extern "C" double g_NetTime_14B37C838;
extern "C" Variable* g_Threshold_14173DF38;
extern "C" unsigned g_Slot_1666ED2D8;
extern "C" double g_Times_1666ECED0[10];
extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" void UpdateStats_140260320(Channel*, int, int);
extern "C" int ProcessHeader_140262540(Channel*, Packet*);
extern "C" bool ProcessReliable_140261090(Channel*, MessageReader*);
extern "C" bool ProcessMessages_1402623A0(Channel*, MessageReader*);

static FORCEINLINE bool IsSet(const Address& addr)
{
    const u64* empty = reinterpret_cast<const u64*>(g_ZeroIP_14D40E728);
    const u64* ip = reinterpret_cast<const u64*>(addr.ip);
    u64 diff = empty[0] - ip[0];
    if (!diff)
        diff = empty[1] - ip[1];
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(diff)) != 0;
}

// @decomp va=0x1402630c0 symbol=ProcessPacket_1402630C0 status=cleaned name=ProcessPacket subsys=engine_core
extern "C" void ProcessPacket_1402630C0(Channel* channel, Packet* packet)
{
    MessageReader& reader = packet->reader;
    Seek_140479E60(&reader, 0);
    Address& remote = channel->remote;
    Address& source = packet->source;
    if (remote.port && remote.type && IsSet(remote))
    {
        if (remote.type != source.type || source.channel != remote.channel)
            return;
        if (source.type != 1 && (source.type != 2 || source.port != remote.port || memcmp(source.ip, remote.ip, 16)))
            return;
    }
    UpdateStats_140260320(channel, 1, packet->wireSize + 28);
    int flags = ProcessHeader_140262540(channel, packet);
    if (flags == -1)
        return;
    double now = g_NetTime_14B37C838;
    if (channel->last != 0.0 && now - float(packet->wireSize) / channel->rate - channel->last > g_Threshold_14173DF38->value)
    {
        g_Times_1666ECED0[g_Slot_1666ED2D8] = now;
        g_Slot_1666ED2D8 = (g_Slot_1666ED2D8 + 1) % 10;
    }
    channel->last = now;
    channel->handler->PacketStart(channel->sequence, channel->acknowledged);
    if ((flags & 1) && !ProcessReliable_140261090(channel, &reader))
        return;
    if (reader.bitCount - reader.Position() > 0 && !ProcessMessages_1402623A0(channel, &reader))
        return;
    channel->handler->PacketEnd();
}
