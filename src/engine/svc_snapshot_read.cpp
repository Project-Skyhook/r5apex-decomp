// @decomp-flags /fp:precise
// @decomp-ltcg
// Source Engine networksystem: SVC_Snapshot bitstream deserialization (ReadFromBuffer).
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

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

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
};

struct TickData
{
    int tick, command;
    float frameTime, deviation;
    byte paused, flags;
    int sequence;
};

static DECOMP_NOINLINE void __fastcall ReadTickData_140358150(MessageReader* reader, TickData* msg)
{
    msg->tick = reader->Read(32);
    msg->command = reader->Read(32);
    msg->frameTime = reader->Read(16) / 100000.0f;
    msg->deviation = reader->Read(16) / 100000.0f;
    msg->paused = reader->One();
    msg->flags = byte(reader->Read(8));
    msg->sequence = reader->Read(32);
}

extern "C" bool Seek_140479E60(MessageReader* reader, s64 bit);

static FORCEINLINE bool SkipBits(MessageReader* reader, s64 bits)
{
    return Seek_140479E60(reader, reader->Position() + bits);
}

struct SVC_Snapshot
{
    u8 pad00[32];
    s32 tick;
    u32 d36;
    u32 d40;
    bool b44;
    bool b45;
    u8 pad2E[2];
    s32 d48;
    s32 d52;
    u32 d56;
    s32 d60;
    bool b64;
    u8 pad41[3];
    u32 d68;
    u32 d72;
    bool b76;
    u8 pad4D[3];
    u32 d80;
    s32 d84;
    bool b88;
    bool b89;
    u8 pad5A[2];
    TickData tickData;
    u8 pad74[4];
    MessageReader payload;
};
static_assert(offsetof(SVC_Snapshot, payload) == 120, "payload offset");

} // namespace

extern "C" __declspec(dllexport) void __fastcall Keep_ReadTickData_140358150(MessageReader* reader, TickData* dst)
{
    ReadTickData_140358150(reader, dst);
}

// @decomp va=0x14035b440 symbol=SVC_Snapshot_ReadFromBuffer_14035B440 status=cleaned name=SVC_Snapshot::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_Snapshot_ReadFromBuffer_14035B440(SVC_Snapshot* msg, MessageReader* reader)
{
    msg->tick = static_cast<s32>(reader->Read(32));
    ReadTickData_140358150(reader, &msg->tickData);
    msg->d36 = reader->Read(15);
    msg->b44 = reader->One() != 0;
    if (msg->b44)
    {
        msg->d48 = static_cast<s32>(reader->Read(32));
        if (!reader->One())
            msg->d52 = msg->d48;
        else
            msg->d52 = static_cast<s32>(reader->Read(32));
    }
    else
    {
        msg->d48 = -1;
        msg->d52 = -1;
    }
    msg->b45 = reader->One() != 0;
    msg->d56 = reader->Read(14);
    msg->d60 = reader->One();
    msg->b64 = reader->One() != 0;
    msg->d68 = reader->Read(14);
    msg->d72 = reader->Read(32);
    msg->b76 = reader->One() != 0;
    msg->d80 = reader->Read(32);
    msg->b88 = reader->One() != 0;
    msg->b89 = reader->One() != 0;
    msg->d40 = reader->Read(14);
    msg->d84 = static_cast<s32>(reader->Read(22));
    msg->payload = *reader;
    return SkipBits(reader, msg->d84);
}
