// @decomp-flags /fp:precise
// @decomp-ltcg
// Source Engine networksystem: SVC_ServerInfo bitstream deserialization (ReadFromBuffer).
#include "tier0/platform.h"

namespace
{

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }

    FORCEINLINE f32 ReadFloat()
    {
        union { u32 u; f32 f; } v;
        v.u = Read(32);
        return v.f;
    }
};

struct SVC_ServerInfo
{
    u8 pad00[32];
    s32 protocol;
    s32 serverCount;
    bool isDedicated;
    u8 pad29[3];
    s32 maxClasses;
    char cOS;
    u8 pad31[3];
    u32 mapCrc;
    s32 unk56;
    u32 playerSlot;
    s32 maxClients;
    f32 tickInterval;
    char* strPtr0;
    char* strPtr1;
    char* strPtr2;
    char* strPtr3;
    char* strPtr4;
    char* strPtr5;
    char* strPtr6;
    char* strPtr7;
    char buf0[260];
    char buf1[260];
    char buf2[260];
    char buf3[260];
    char buf4[260];
    char buf5[260];
    char buf6[260];
    char buf7[128];
};

static DECOMP_NOINLINE bool ReadString_140479FE0(MessageReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}

} // namespace

extern "C" __declspec(dllexport) bool __fastcall Keep_ReadString_140479FE0(MessageReader* r, char* out, s32 maxLen, int* outLen)
{
    if (!r || !out || maxLen <= 0)
        return false;
    return ReadString_140479FE0(r, out, maxLen, false, outLen);
}

// @decomp va=0x1403540c0 symbol=SVC_ServerInfo_ReadFromBuffer_1403540C0 status=cleaned name=SVC_ServerInfo::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_ServerInfo_ReadFromBuffer_1403540C0(SVC_ServerInfo* msg, MessageReader* reader)
{
    msg->strPtr0 = msg->buf0;
    msg->strPtr1 = msg->buf1;
    msg->strPtr2 = msg->buf2;
    msg->strPtr3 = msg->buf3;
    msg->strPtr4 = msg->buf4;
    msg->strPtr5 = msg->buf5;
    msg->strPtr6 = msg->buf6;
    msg->strPtr7 = msg->buf7;

    msg->protocol = static_cast<s16>(reader->Read(16));
    msg->serverCount = static_cast<s32>(reader->Read(32));
    msg->isDedicated = reader->One() != 0;
    reader->One();
    reader->One();
    msg->maxClasses = static_cast<s16>(reader->Read(16));
    msg->mapCrc = reader->Read(32);
    msg->playerSlot = reader->Read(16);
    msg->maxClients = static_cast<u8>(reader->Read(8));
    msg->unk56 = static_cast<u8>(reader->Read(8));
    msg->tickInterval = reader->ReadFloat();
    msg->cOS = static_cast<char>(reader->Read(8));

    ReadString_140479FE0(reader, msg->buf0, 260, false, nullptr);
    ReadString_140479FE0(reader, msg->buf1, 260, false, nullptr);
    ReadString_140479FE0(reader, msg->buf2, 260, false, nullptr);
    ReadString_140479FE0(reader, msg->buf3, 260, false, nullptr);
    ReadString_140479FE0(reader, msg->buf4, 260, false, nullptr);
    ReadString_140479FE0(reader, msg->buf5, 260, false, nullptr);
    ReadString_140479FE0(reader, msg->buf6, 260, false, nullptr);
    ReadString_140479FE0(reader, msg->buf7, 128, false, nullptr);

    if (static_cast<u8>(reader->Read(8)))
    {
        for (int i = 0; i < 64000; ++i)
            reader->Read(32);
    }

    return !reader->overflow;
}
