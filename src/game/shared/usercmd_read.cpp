// @decomp-ltcg
// Source Engine shared: delta-decodes server and client CUserCmd packets from a bit reader.
#include "tier0/platform.h"
#include <intrin.h>

namespace ReadUserCmd_AG2 {

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReader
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
            if (immediate)
                overflow = true;
        }
        else if (next > end)
        {
            if (!overflow)
                overflow = true;
            word = 0;
        }
        else
        {
            word = *next++;
        }
    }

    FORCEINLINE int ReadOneBit()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
        {
            word >>= 1;
        }
        return result;
    }

    FORCEINLINE u32 ReadUBitLong(int bits)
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

    FORCEINLINE s32 ReadSBitLong(int bits)
    {
        return (s32)(ReadUBitLong(bits) << (32 - bits)) >> (32 - bits);
    }

    FORCEINLINE float ReadBitFloat()
    {
        u32 bits = ReadUBitLong(32);
        return *reinterpret_cast<float*>(&bits);
    }
};

static FORCEINLINE bool IsFiniteFloat(float v)
{
    return (*reinterpret_cast<u32*>(&v) & 0x7f800000u) != 0x7f800000u;
}

static FORCEINLINE void ReadFiniteFloat(BitReader* buf, float* dst, const float* src)
{
    float v = buf->ReadBitFloat();
    *dst = v;
    if (!IsFiniteFloat(v))
        *dst = *src;
}

static FORCEINLINE void ReadFiniteVec3(BitReader* buf, float* dst, const float* src)
{
    for (int i = 0; i < 3; ++i)
        ReadFiniteFloat(buf, &dst[i], &src[i]);
}

struct SubBlock48
{
    u32 m_00;
    u32 m_04;
    u32 m_a[8];
    u32 m_b[8];
};

struct Block1C
{
    u32 m_00;
    u32 m_04;
    u32 m_08;
    u32 m_0c;
    float m_vec[3];
};

struct ServerCmd
{
    u32 m_00;
    u32 m_04;
    float m_08;
    float m_0c[3];
    float m_18[3];
    float m_24;
    float m_28;
    float m_2c;
    u32 m_30;
    u8 m_34;
    u8 m_35;
    u8 m_36;
    u8 m_37;
    u8 m_38;
    u8 m_39;
    u16 m_3a;
    u32 m_3c;
    u8 m_40;
    u8 m_41;
    u8 m_42;
    u8 m_43;
    u8 m_44;
    u8 m_45;
    u8 m_pad46[2];
    SubBlock48 m_48[2];
    u8 m_d8;
    u8 m_pd9[3];
    u32 m_dc;
    float m_e0[3];
    float m_ec[3];
    float m_f8;
    float m_fc[3];
    float m_108[3];
    Block1C m_114[4];
    u32 m_184;
    u8 m_188;
    u8 m_189;
    u8 m_18a;
    u8 m_18b;
    u8 m_18c;
    u8 m_18d;
    u8 m_p18e[2];
    float m_190[3];
    float m_19c[3];
    u8 m_1a8;
    u8 m_p1a9[3];
    float m_1ac[3];
    u8 m_1b8;
    u8 m_p1b9[3];
    float m_1bc[3];
    u32 m_1c8;
    u32 m_1cc;
    u32 m_1d0;
    u32 m_1d4;
    float m_1d8;
};

struct ClientCmd
{
    u32 m_00;
    u32 m_04;
    float m_08;
    float m_0c[3];
    float m_18[3];
    float m_24;
    float m_28;
    float m_2c;
    u32 m_30;
    u8 m_34;
    u8 m_35;
    u8 m_36;
    u8 m_37;
    u8 m_38;
    u8 m_39;
    u16 m_3a;
    u32 m_3c;
    u8 m_40;
    u8 m_41;
    u8 m_42;
    u8 m_43;
    u8 m_44;
    u8 m_45;
    u8 m_pad46[2];
    SubBlock48 m_48[2];
    u8 m_d8;
    u8 m_pd9[3];
    u32 m_dc;
    float m_e0[3];
    float m_ec[3];
    float m_f8;
    float m_fc[3];
    float m_108[3];
    Block1C m_114[4];
    u32 m_184;
    u8 m_188;
    u8 m_189;
    u8 m_18a;
    u8 m_18b;
    u8 m_18c;
    u8 m_18d;
    u8 m_p18e[0x9a];
    float m_190[3];
    float m_19c[3];
    u8 m_1a8;
    u8 m_p1a9[3];
    float m_1ac[3];
    u8 m_1b8;
    u8 m_p1b9[3];
    float m_1bc[3];
    u32 m_1c8;
    u32 m_1cc;
    u32 m_1d0;
    u32 m_1d4;
    float m_1d8;
};

} // namespace ReadUserCmd_AG2

namespace ServerCommandAssign {
struct ServerCommandRecord;
struct ServerCommandRecord {
    ServerCommandRecord* Assign(const ServerCommandRecord& rhs);
};
}
namespace ClientStateAssign {
struct ClientStateRecord;
struct ClientStateRecord {
    ClientStateRecord* Assign(const ClientStateRecord& rhs);
};
}

extern "C" void MD5_ComputeEntityHash_140C40B30(u8* self);
extern "C" void sub_1408ac6d0(u8* self);
extern "C" void BitRead_ReadVec3Coord(ReadUserCmd_AG2::BitReader*, float*);

namespace ReadUserCmd_AG2 {

static FORCEINLINE void ServerCmd_Assign_Call(ServerCmd* dst, const ServerCmd* src)
{
    reinterpret_cast<ServerCommandAssign::ServerCommandRecord*>(dst)->Assign(
        *reinterpret_cast<const ServerCommandAssign::ServerCommandRecord*>(src));
}

static FORCEINLINE void ServerCmd_Finalize_Call(ServerCmd* cmd)
{
    MD5_ComputeEntityHash_140C40B30(reinterpret_cast<u8*>(cmd));
}

static FORCEINLINE void ClientCmd_Assign_Call(ClientCmd* dst, const ClientCmd* src)
{
    reinterpret_cast<ClientStateAssign::ClientStateRecord*>(dst)->Assign(
        *reinterpret_cast<const ClientStateAssign::ClientStateRecord*>(src));
}

static FORCEINLINE void ClientCmd_Finalize_Call(ClientCmd* cmd)
{
    sub_1408ac6d0(reinterpret_cast<u8*>(cmd));
}

template <typename Cmd>
static FORCEINLINE void ReadUserCmdBody(BitReader* buf, Cmd* move, const Cmd* from,
    void (*assign)(Cmd*, const Cmd*),
    void (*finalize)(Cmd*))
{
    assign(move, from);

    if (buf->ReadOneBit())
        move->m_00 = buf->ReadUBitLong(32);
    else
        move->m_00 = from->m_00 + 1;

    if (buf->ReadOneBit())
        move->m_04 = buf->ReadUBitLong(32);
    else
        move->m_04 = from->m_04 + 1;

    if (buf->ReadOneBit())
        ReadFiniteFloat(buf, &move->m_08, &from->m_08);

    for (int i = 0; i < 3; ++i)
    {
        if (buf->ReadOneBit())
            ReadFiniteFloat(buf, &move->m_0c[i], &from->m_0c[i]);
    }

    for (int i = 0; i < 3; ++i)
    {
        if (buf->ReadOneBit())
            ReadFiniteFloat(buf, &move->m_18[i], &from->m_18[i]);
    }

    if (buf->ReadOneBit()) { move->m_24 = buf->ReadBitFloat(); if (!IsFiniteFloat(move->m_24)) move->m_24 = from->m_24; _ReadBarrier(); }
    if (buf->ReadOneBit()) { move->m_28 = buf->ReadBitFloat(); if (!IsFiniteFloat(move->m_28)) move->m_28 = from->m_28; _ReadBarrier(); }
    if (buf->ReadOneBit()) { move->m_2c = buf->ReadBitFloat(); if (!IsFiniteFloat(move->m_2c)) move->m_2c = from->m_2c; _ReadBarrier(); }

    if (buf->ReadOneBit())
        move->m_30 = buf->ReadUBitLong(32);

    if (buf->ReadOneBit())
        move->m_34 = (u8)buf->ReadUBitLong(8);

    if (buf->ReadOneBit())
        move->m_35 = (u8)buf->ReadSBitLong(5);

    if (buf->ReadOneBit())
        move->m_36 = (u8)buf->ReadSBitLong(3);

    if (buf->ReadOneBit())
        *reinterpret_cast<u16*>(&move->m_37) = (u16)buf->ReadUBitLong(16);

    if (buf->ReadOneBit())
        move->m_3a = (u16)buf->ReadSBitLong(11);

    if (buf->ReadOneBit())
        move->m_3c = buf->ReadUBitLong(32);

    move->m_40 = (u8)buf->ReadOneBit();
    move->m_41 = (u8)buf->ReadOneBit();
    move->m_42 = (u8)buf->ReadOneBit();

    for (u32 i = 0; i < 2; ++i)
    {
        SubBlock48* sub = &move->m_48[i];
        if (buf->ReadOneBit())
            sub->m_00 = buf->ReadUBitLong(32);
        if (buf->ReadOneBit())
            sub->m_04 = buf->ReadUBitLong(32);
        for (u32 j = 0; j < 8; ++j)
        {
            if (buf->ReadOneBit())
                sub->m_a[j] = buf->ReadUBitLong(32);
        }
        for (u32 j = 0; j < 8; ++j)
        {
            if (buf->ReadOneBit())
                sub->m_b[j] = buf->ReadUBitLong(32);
        }
    }

    if (buf->ReadOneBit())
    {
        move->m_d8 = 1;
        move->m_dc = buf->ReadUBitLong(32);
        ReadFiniteVec3(buf, move->m_e0, from->m_e0);
        ReadFiniteVec3(buf, move->m_ec, from->m_ec);
        move->m_f8 = buf->ReadBitFloat();
        ReadFiniteVec3(buf, move->m_fc, from->m_fc);
        ReadFiniteVec3(buf, move->m_108, from->m_108);
    }
    else
    {
        move->m_d8 = 0;
    }

    for (int i = 0; i < 4; ++i)
    {
        Block1C* it = &move->m_114[i];
        if (!buf->ReadOneBit())
        {
            it->m_00 = 0;
            continue;
        }
        it->m_00 = buf->ReadUBitLong(32);
        it->m_04 = buf->ReadUBitLong(32);
        it->m_08 = buf->ReadUBitLong(32);
        it->m_0c = buf->ReadUBitLong(32);
        BitRead_ReadVec3Coord(buf, it->m_vec);
    }

    move->m_188 = (u8)buf->ReadOneBit();
    move->m_189 = (u8)buf->ReadOneBit();
    move->m_18a = (u8)buf->ReadOneBit();
    if (move->m_18a)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (buf->ReadOneBit())
                ReadFiniteFloat(buf, &move->m_190[i], &from->m_190[i]);
        }
        for (int i = 0; i < 3; ++i)
        {
            if (buf->ReadOneBit())
                ReadFiniteFloat(buf, &move->m_19c[i], &from->m_19c[i]);
        }
    }

    move->m_1a8 = (u8)buf->ReadOneBit();
    if (move->m_1a8)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (buf->ReadOneBit())
                ReadFiniteFloat(buf, &move->m_1ac[i], &from->m_1ac[i]);
        }
    }

    move->m_1b8 = (u8)buf->ReadOneBit();
    if (move->m_1b8)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (buf->ReadOneBit())
                ReadFiniteFloat(buf, &move->m_1bc[i], &from->m_1bc[i]);
        }
    }

    move->m_18b = (u8)buf->ReadOneBit();
    move->m_18c = (u8)buf->ReadOneBit();

    if (buf->ReadOneBit())
    {
        if (buf->ReadOneBit())
            move->m_1c8 = buf->ReadUBitLong(32);
        else
            move->m_1c8++;
    }

    if (buf->ReadOneBit())
    {
        if (buf->ReadOneBit())
            move->m_1cc = buf->ReadUBitLong(32);
        else
            move->m_1cc++;
    }

    if (buf->ReadOneBit())
        move->m_1d0 = buf->ReadUBitLong(32);

    (void)buf->ReadOneBit();

    if (buf->ReadOneBit())
        ReadFiniteFloat(buf, &move->m_1d8, &from->m_1d8);

    finalize(move);
}

} // namespace ReadUserCmd_AG2

// @decomp va=0x140c3c550 symbol=Server_ReadUsercmd_140C3C550 status=cleaned name=sub_140c3c550 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_ReadUsercmd_140C3C550(
    ReadUserCmd_AG2::BitReader* buf,
    ReadUserCmd_AG2::ServerCmd* move,
    const ReadUserCmd_AG2::ServerCmd* from)
{
    ReadUserCmd_AG2::ReadUserCmdBody(buf, move, from, ReadUserCmd_AG2::ServerCmd_Assign_Call, ReadUserCmd_AG2::ServerCmd_Finalize_Call);
}

// @decomp va=0x1408a80f0 symbol=Client_ReadUsercmd_1408A80F0 status=cleaned name=sub_1408a80f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ReadUsercmd_1408A80F0(
    ReadUserCmd_AG2::BitReader* buf,
    ReadUserCmd_AG2::ClientCmd* move,
    const ReadUserCmd_AG2::ClientCmd* from)
{
    ReadUserCmd_AG2::ReadUserCmdBody(buf, move, from, ReadUserCmd_AG2::ClientCmd_Assign_Call, ReadUserCmd_AG2::ClientCmd_Finalize_Call);
}
