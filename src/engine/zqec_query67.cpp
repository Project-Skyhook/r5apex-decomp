// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow, assertOverflow;
    const char* name;

    FORCEINLINE void WriteBit(bool bit)
    {
        if (position + 1 > bits)
        {
            overflow = true;
            return;
        }
        if (overflow)
            return;
        auto* target = reinterpret_cast<byte*>(data) + (position >> 3);
        unsigned short mask = 1u << (position & 7);
        unsigned old = *target;
        if (bit)
            old |= mask;
        else
            old &= ~mask;
        *target = byte(old);
        ++position;
    }
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteUnsigned(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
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
static FORCEINLINE void WritePart(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    writer->position += bits;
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
}
extern "C" __declspec(noalias) void WriteBits_14046D130(BitWriter*, const void*, s64);
extern "C" __declspec(noalias) double Plat_FloatTime_140466C00();
extern "C" int g_Challenge_160692748;
struct Server
{
    byte data[180];
};
extern "C" Server g_Servers_16068CD48[];

static FORCEINLINE void WriteSigned(BitWriter* writer, int value, int bits)
{
    if (value < 0)
    {
        WriteUnsigned(writer, value + (1u << (bits - 1)), bits - 1);
        writer->WriteBit(true);
    }
    else
    {
        writer->position = _mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position));
        WritePart(writer, value, bits - 1);
        writer->WriteBit(false);
    }
}

extern "C" int SendRaw(void*, int, Server*, void*, int, bool, bool);
static DECOMP_NOINLINE int SendPacket_140266CE0(void* channel, int socket, Server* server,
    void* data, int size, void*, bool compress, int, bool encrypt)
{
    return SendRaw(channel, socket, server, data, size, compress, encrypt);
}
}
__declspec(dllexport) int SendQueryPacket(void* channel, int socket, Server* server,
    void* data, int size, bool compress, bool encrypt)
{
    return SendPacket_140266CE0(channel, socket, server, data, size, nullptr, compress, 0, encrypt);
}

// @decomp va=0x140246590 symbol=QueryServer_140246590 status=matched name=sub_140246590 subsys=engine_core
extern "C" void QueryServer_140246590(int index)
{
    BitWriter writer;
    unsigned storage[128];
    writer.data = storage;
    writer.position = 0;
    writer.overflow = false;
    writer.assertOverflow = true;
    writer.name = nullptr;
    writer.bytes = sizeof(storage);
    writer.bits = sizeof(storage) * 8;
    float time = float(Plat_FloatTime_140466C00());
    WriteUnsigned(&writer, 0x7fffffff, 31);
    writer.WriteBit(true);
    WriteUnsigned(&writer, 0x4c, 8);
    WriteUnsigned(&writer, index, 8);
    WriteBits_14046D130(&writer, &time, 32);
    WriteSigned(&writer, g_Challenge_160692748, 32);
    SendPacket_140266CE0(nullptr, 3, &g_Servers_16068CD48[index], writer.data,
        (writer.position + 7) >> 3, nullptr, false, 0, false);
}
