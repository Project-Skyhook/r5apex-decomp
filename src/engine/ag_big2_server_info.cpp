// Engine Core: Parse server/session info payload from bitstream (6,512 B)
#include "tier0/platform.h"
#include <string.h>

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader_SI
{
    u8 pad[8];
    bool overflow;
    u8 reserved[7];
    s64 bitCount;
    s32 byteCount;
    s32 reserved2;
    u32 word;
    s32 available;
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

    FORCEINLINE u32 Read(s32 bits)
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

    FORCEINLINE u8 ReadByte() { return (u8)Read(8); }
    FORCEINLINE u16 ReadWord() { return (u16)Read(16); }
    FORCEINLINE s16 ReadShort() { return (s16)Read(16); }
    FORCEINLINE u32 ReadLong() { return Read(32); }
    FORCEINLINE float ReadFloat()
    {
        u32 v = Read(32);
        return *(float*)&v;
    }
};

struct ServerInfoPayload_SI
{
    char addr[0x80];        // +0x000
    s32 field80;            // +0x080
    bool version;           // +0x084
    u8 pad85[3];
    u32 field88;            // +0x088
    s32 field8c;            // +0x08c
    u64 field90;            // +0x090
    char str98[0x80];       // +0x098
    char str118[0x40];      // +0x118
    char str158[0x20];      // +0x158
    char str178[0x20];      // +0x178
    char str198[0x20];      // +0x198
    char str1b8[0x20];      // +0x1b8
    u16 field1d8;           // +0x1d8
    u8 pad1da[2];
    u32 field1dc;           // +0x1dc
    s32 field1e0;           // +0x1e0
    s32 field1e4;           // +0x1e4
    s32 field1e8;           // +0x1e8
    s32 field1ec;           // +0x1ec
    s32 field1f0;           // +0x1f0
    s32 field1f4;           // +0x1f4
    s32 field1f8;           // +0x1f8
    s32 field1fc;           // +0x1fc
    s32 field200;           // +0x200
    s32 field204;           // +0x204
    float f208;             // +0x208
    float f20c;             // +0x20c
    float f210;             // +0x210
    float f214;             // +0x214
    u8 pad218[0xb400];
    s32 table[0x80];        // +0xb618 (0x200 bytes -> total 0xb818)
};

struct IClientVtbl_SI
{
    u8 pad00[0x4b8];
    void (__fastcall *OnInfoComplete)(void* self); // +0x4b8
};

struct IClient_SI { IClientVtbl_SI* vtbl; };

extern "C"
{
    extern IClient_SI* g_pClient_14b37c3c0; // 0x14b37c3c0
    extern const char* __fastcall NetAdr_ToString_140479A80(const void* adr, bool onlyBase, bool bThird); // 0x140479a80
    extern void __fastcall BitRead_ReadString_140479FE0(MessageReader_SI* r, char* buf, s32 bufSize, bool bLine, s32* outLen); // 0x140479fe0
    extern u64 __fastcall BitRead_ReadLongLong_14047A230(MessageReader_SI* r); // 0x14047a230
}

// @decomp va=0x140289480 symbol=ParseServerInfo_SI status=cleaned name=sub_140289480 subsys=engine_core
extern "C" DECOMP_NOINLINE void ParseServerInfo_SI(u8* self, const void* netAdr, MessageReader_SI* reader)
{
    ServerInfoPayload_SI* info = (ServerInfoPayload_SI*)(self + 0x18d68);
    memset(info, 0, sizeof(ServerInfoPayload_SI));
    const char* addrStr = NetAdr_ToString_140479A80(netAdr, false, false);
    strncpy(info->addr, addrStr, sizeof(info->addr));
    info->addr[sizeof(info->addr) - 1] = 0;

    u8 ver = reader->ReadByte();
    if (ver > 1)
    {
        info->version = reader->ReadByte() != 0;
        info->field80 = reader->ReadByte();
        info->field88 = reader->ReadLong();
        info->field8c = reader->ReadShort();
        info->field90 = BitRead_ReadLongLong_14047A230(reader);
        BitRead_ReadString_140479FE0(reader, info->str98, sizeof(info->str98), false, nullptr);
        BitRead_ReadString_140479FE0(reader, info->str118, sizeof(info->str118), false, nullptr);
        BitRead_ReadString_140479FE0(reader, info->str158, sizeof(info->str158), false, nullptr);
    }

    info->field1d8 = reader->ReadWord();
    BitRead_ReadString_140479FE0(reader, info->str178, sizeof(info->str178), false, nullptr);

    char tmp[0x10];
    BitRead_ReadString_140479FE0(reader, tmp, sizeof(tmp), false, nullptr);

    info->field1dc = reader->ReadLong();
    BitRead_ReadString_140479FE0(reader, info->str198, sizeof(info->str198), false, nullptr);
    info->field1e4 = reader->ReadByte();
    info->field1e0 = reader->ReadByte();
    BitRead_ReadString_140479FE0(reader, info->str1b8, sizeof(info->str1b8), false, nullptr);

    if (ver > 4)
    {
        info->f208 = reader->ReadFloat();
        info->f20c = reader->ReadFloat();
        info->f210 = reader->ReadFloat();
        info->f214 = reader->ReadFloat();
    }

    if (ver > 2)
    {
        info->field1e8 = reader->ReadByte();
        info->field1ec = reader->ReadByte();
        info->field1f0 = reader->ReadByte();
        info->field1f4 = reader->ReadByte();
        info->field1f8 = reader->ReadShort();
        info->field1fc = reader->ReadShort();
        info->field200 = reader->ReadShort();
        if (ver > 5)
            info->field204 = reader->ReadShort();

        u8 idx = reader->ReadByte();
        while (idx != 0xff && !reader->overflow)
        {
            s32 val = reader->ReadShort();
            if (idx < 0x80)
                info->table[idx] = val;
            idx = reader->ReadByte();
        }
    }

    if (!BitRead_ReadLongLong_14047A230(reader) && info->field80 == 2)
        g_pClient_14b37c3c0->vtbl->OnInfoComplete(g_pClient_14b37c3c0);
}
