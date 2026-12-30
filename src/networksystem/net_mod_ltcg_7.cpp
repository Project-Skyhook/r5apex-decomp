// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqnt_packed.cpp ---
namespace src_m0 {
// Write a packed snapshot value using the property's coordinate or normal encoding.

namespace
{
struct BitWriter
{
    byte *data;
    int bytes, bits, position;
    bool overflow;

    FORCEINLINE void Put(int value)
    {
        if (value)
            data[s64(position) >> 3] |= 1 << (position & 7);
        else
            data[s64(position) >> 3] &= ~(1 << (position & 7));
        ++position;
    }
};
extern "C" void BitWriter_WriteUBitLong_1403380C0(BitWriter *, unsigned, int);
// @decomp va=0x1401f95e0 symbol=WriteOneBit_1401F95E0 status=cleaned name=WriteOneBit subsys=engine_core linkage=internal
static DECOMP_NOINLINE void WriteOneBit_1401F95E0(BitWriter *out, unsigned value)
{
    out->Put(value);
}
extern "C" int WriteDelta_140338160(BitWriter *, const unsigned *, const unsigned *, int, int);
}

extern "C" __declspec(dllexport) void WriteSnapshotBit(BitWriter *out, unsigned value)
{
    WriteOneBit_1401F95E0(out, value);
}

// @decomp va=0x140338260 symbol=WritePackedValue_140338260 status=cleaned name=WritePackedValue subsys=network
extern "C" DECOMP_NOINLINE int WritePackedValue_140338260(BitWriter *out, const unsigned *src,
    const unsigned *base, int flags, int bits)
{
    if (flags & 512)
        return WriteDelta_140338160(out, src, base, flags, bits);
    unsigned value = *src;
    if (flags & 2)
    {
        unsigned whole = (value >> 8) & 0x7fffff;
        unsigned fraction = byte(value);
        out->Put(whole);
        out->Put(fraction);
        if (whole || fraction)
        {
            out->Put(value & 0x80000000);
            if (whole)
                BitWriter_WriteUBitLong_1403380C0(out, whole - 1, 16);
            if (fraction)
                BitWriter_WriteUBitLong_1403380C0(out, fraction, 5);
        }
    }
    else if (flags & 4)
    {
        unsigned small = value & 0x40000000;
        unsigned whole = value & 0x7fffff;
        out->Put(small);
        out->Put(whole);
        if (whole)
        {
            if (out->position + 1 > out->bits)
                out->overflow = true;
            else if (!out->overflow)
                out->Put(value & 0x80000000);
            if (small)
                BitWriter_WriteUBitLong_1403380C0(out, whole - 1, 11);
            else
                BitWriter_WriteUBitLong_1403380C0(out, whole - 1, 16);
        }
    }
    else if (flags & 8)
        BitWriter_WriteUBitLong_1403380C0(out, value, 32);
    else if (flags & 16)
    {
        WriteOneBit_1401F95E0(out, value & 0x80000000);
        BitWriter_WriteUBitLong_1403380C0(out, value & 0x7fffffff, 11);
    }
    else if (flags & 32)
    {
        BitWriter_WriteUBitLong_1403380C0(out, value >> 5, bits);
        BitWriter_WriteUBitLong_1403380C0(out, value & 31, 5);
    }
    else if (flags & 64)
        goto normal;
    else if ((signed char)flags < 0)
    {
        BitWriter_WriteUBitLong_1403380C0(out, value >> 3, bits);
        BitWriter_WriteUBitLong_1403380C0(out, value & 7, 3);
    }
    else
normal:
        BitWriter_WriteUBitLong_1403380C0(out, value, bits);
    return 1;
}
} // namespace src_m0

// --- Merged from zqnt_pairs.cpp ---
namespace src_m1 {
// Network: deserializes key/value pair entries from a network bitstream.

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
};

extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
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

}

namespace
{
template<class T> struct Entries
{
    T* entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        u64 result;
        _addcarry_u64(0, grow - previous % grow, previous, &result);
        return result;
    }
    if (!current)
        current = 1;
    while (current < needed)
        current *= 2;
    return current;
}

template<class T> static FORCEINLINE void Grow(Entries<T>& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;

    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* cached = g_Allocator_14D40B538;
    list.capacity = capacity;
    _ReadWriteBarrier();
    T* current = list.entries;

    if (current)
    {
        T* memory = current;
        long long size = capacity;
        Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)cached)));
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = (T*)allocator->Realloc(memory, size * sizeof(T));
    }
    else
    {
        unsigned long long size = capacity * sizeof(T);
        Allocator* allocator = cached;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.entries = (T*)allocator->Alloc(size);
    }
}

template<class T> static FORCEINLINE void Append(Entries<T>& list, const T& system)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, index + 1);
    ++list.count;
    list.entries[index] = system;
}

struct Pair { char key[260], value[260]; };
struct Pairs { byte header[32]; Entries<Pair> entries; };
}

// @decomp va=0x140359050 symbol=ReadPairs_140359050 status=cleaned name=ReadPairs subsys=network
extern "C" DECOMP_NOINLINE bool ReadPairs_140359050(Pairs* msg, MessageReader* reader)
{
    msg = reinterpret_cast<Pairs*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)msg)));
    msg = reinterpret_cast<Pairs*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)msg)));
    int count = byte(reader->Read(8));
    msg->entries.count = 0;
    for (int i = 0; i < count; ++i)
    {
        Pair entry;
        BitRead_ReadString(reader, entry.key, 260, false, nullptr);
        BitRead_ReadString(reader, entry.value, 260, false, nullptr);
        Append(msg->entries, entry);
    }
    return !reader->overflow;
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadPairString(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
} // namespace src_m1

// --- Merged from zqnt_payloads.cpp ---
namespace src_m2 {
// Network: WriteToBuffer serializers for voice, move, persistence def, and convar messages.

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

extern "C" void WriteSigned_14046D090(Writer*, int, int);

extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);


struct Voice
{
    byte header[32];
    int length;
    byte reserved[68];
    const void* data;
    int capacity, bits, position;
    byte padding[12];
    union
    {
        u64 id;
        struct
        {
            byte flagA, flagB;
            u16 reserved;
            unsigned channel;
        } options;
    };
    unsigned mode;
};

struct Move
{
    byte header[32];
    int backupCommands, newCommands, length;
    byte reserved[68];
    const void* data;
    int capacity, bits, position;
};

struct Definition
{
    byte header[32];
    u64 id;
    const void* data;
    size_t size;
};

struct ConVarPair
{
    char name[260], value[260];
};

struct ConVars
{
    byte header[32];
    ConVarPair* entries;
    byte reserved[16];
    int count;
};

static FORCEINLINE void WriteId(Writer* writer, u64 id)
{
    const volatile u32* words = reinterpret_cast<const u32*>(&id);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(id), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
}
}

// @decomp va=0x140351120 symbol=ClientVoice_Write_140351120 status=cleaned name=CLC_VoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClientVoice_Write_140351120(Voice* msg, Writer* writer)
{
    msg->length = msg->position;
    size_t bytes = msg->length / 8;
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(bytes), 16);
    WriteId(writer, msg->id);
    return WriteBits_14046D130(writer, msg->data, bytes * 8);
}

// @decomp va=0x140351360 symbol=ClientDurangoVoice_Write_140351360 status=cleaned name=CLC_DurangoVoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClientDurangoVoice_Write_140351360(Voice* msg, Writer* writer)
{
    msg->length = msg->position;
    size_t bytes = msg->length / 8;
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(bytes), 16);
    WriteBits_14046D130(writer, &msg->mode, 2);
    WriteBits_14046D130(writer, &msg->options.flagA, 1);
    WriteBits_14046D130(writer, &msg->options.flagB, 1);
    WriteBits_14046D130(writer, &msg->options.channel, 7);
    return WriteBits_14046D130(writer, msg->data, bytes * 8);
}

// @decomp va=0x1403519d0 symbol=ClientMove_Write_1403519D0 status=cleaned name=CLC_Move::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClientMove_Write_1403519D0(Move* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteCheckedBits_1401F9620(writer, msg->newCommands, 4);
    WriteCheckedBits_1401F9620(writer, msg->backupCommands, 3);
    WriteCheckedBits_1401F9620(writer, msg->length, 16);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}

// @decomp va=0x140354f00 symbol=PersistenceDef_Write_140354F00 status=cleaned name=SVC_PersistenceDefFile::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool PersistenceDef_Write_140354F00(Definition* msg, Writer* writer)
{
    WriteId(writer, msg->id);
    WriteSigned_14046D090(writer, static_cast<int>(msg->size), 16);
    WriteBits_14046D130(writer, msg->data, msg->size * 8);
    return true;
}

// @decomp va=0x140358fc0 symbol=ConVars_Write_140358FC0 status=cleaned name=NET_SetConVar::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ConVars_Write_140358FC0(ConVars* msg, Writer* writer)
{
    int count = msg->count;
    WriteCheckedBits_1401F9620(writer, count, 8);
    for (int i = 0; i < count; ++i)
    {
        const auto& pair = msg->entries[i];
        WriteString_14046DE30(writer, pair.name);
        WriteString_14046DE30(writer, pair.value);
    }
    return !writer->overflow;
}
} // namespace src_m2

// --- Merged from zqnt_restart.cpp ---
namespace src_m3 {
// Resets server signon state, cancels pending transfers, and rebuilds initial signon messages.

namespace
{
struct Writer;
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

struct Client
{
    byte pad[0x3b0];
    int state;
    byte gap[0x5a0-0x3b4];
    bool fake;
    byte gap2[0x487c0-0x5a1];
    byte sender[0x4a4c0-0x487c0];
};
struct Var
{
    byte pad[0x38];
    int flags;
    byte gap[12];
    Var* parent;
    byte rest[8];
    const char* text;
};
struct Interface { void** methods; };
extern "C" {
extern Interface g_Events_141741310;
extern Interface* g_Game_141732048;
extern Interface* g_Vars_14D40B348;
extern Interface g_Audio_14173B210;
extern byte g_Map_1634423C0[];
extern bool g_Reset_1634DE418;
extern int g_State_16073AE08;
extern char g_Sky_16073AE55[64];
extern int g_Count_16073B1BC;
extern Client g_Clients_16073B200[];
extern bool g_Active_162C61208;
void Reset_140309600();
void CancelTransfer_140263A00(void*);
void Notify_140312A90();
void FillSignon_140308020(int, Message*);
bool RecordMessage_140302BC0(Client*, Message*, bool, bool, bool);
char* Copy_1411BD6D0(char*, const char*, size_t);
extern byte g_ListFlag_14173EAE0;
extern int g_ListCount_14173EB00;
extern void* g_ListMgr_14173EAD0;

static DECOMP_NOINLINE byte MgrList_SetFlag(void* self, byte val)
{
    (void)self;
    byte prev = g_ListFlag_14173EAE0;
    g_ListFlag_14173EAE0 = val;
    for (int i = 0; i < g_ListCount_14173EB00; ++i)
    {
        void* item = ((void* (*)(void*, int))(*(void***)&g_ListMgr_14173EAD0)[0x20 / 8])(&g_ListMgr_14173EAD0, i);
        ((void (*)(void*, byte))(*(void***)item)[0xb8 / 8])(item, val);
    }
    return prev;
}

}
}

// @decomp va=0x140309ae0 symbol=RestartSignon_140309AE0 status=cleaned name=RestartSignon subsys=network
extern "C" DECOMP_NOINLINE bool RestartSignon_140309AE0()
{
    ((void (*)(Interface*, int, int))g_Events_141741310.methods[11])(&g_Events_141741310, 11, 0);
    byte previous = MgrList_SetFlag(nullptr, 0);
    ((void (*)(Interface*, byte*, int))g_Game_141732048->methods[4])(g_Game_141732048, g_Map_1634423C0, g_Count_16073B1BC);
    g_State_16073AE08 = 2;
    Reset_140309600();
    g_Reset_1634DE418 = false;
    Var* sky = ((Var* (*)(Interface*, const char*))g_Vars_14D40B348->methods[16])(g_Vars_14D40B348, "sv_skyname");
    const char* text;
    if (sky)
    {
        if (sky->flags & 0x1000)
            text = "FCVAR_NEVER_AS_STRING";
        else
            text = sky->parent->text ? sky->parent->text : "";
    }
    else
        text = "unknown";
    Copy_1411BD6D0(g_Sky_16073AE55, text, 64);
    g_Sky_16073AE55[63] = 0;
    for (int i = 0; i < g_Count_16073B1BC; ++i)
    {
        Client* client = &g_Clients_16073B200[i];
        if (client->state < 2)
            continue;
        CancelTransfer_140263A00(client->sender);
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
        msg.level[0] = 0;
        msg.map[0] = 0;
        msg.mode[0] = msg.mode[1] = 0;
        msg.id = 0;
        msg.state = client->state;
        msg.count = -1;
        FillSignon_140308020(msg.state, &msg);
        RecordMessage_140302BC0(client, &msg, false, false, false);
    }
    if (g_Active_162C61208)
        ((void (*)(Interface*, int))g_Audio_14173B210.methods[13])(&g_Audio_14173B210, 0);
    MgrList_SetFlag(nullptr, previous);
    return true;
}
} // namespace src_m3

// --- Merged from zqnt_signon.cpp ---
namespace src_m4 {
// Network: deserializes a NET_SignonState message from a bitstream reader.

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


extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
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

}
extern "C" u64 ReadLong_14047A230(MessageReader*);
struct NET_SignonState
{
    byte pad[32];
    int state, serverCount;
    char level[64], map[32];
    u64 id;
    char mode[32];
};

// @decomp va=0x140356810 symbol=NET_SignonState_Read status=cleaned name=NET_SignonState::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool NET_SignonState_Read(NET_SignonState* msg, MessageReader* reader)
{
    msg->state = byte(reader->Read(8));
    msg->serverCount = reader->Read(32);
    BitRead_ReadString(reader, msg->level, 64, false, nullptr);
    BitRead_ReadString(reader, msg->map, 32, false, nullptr);
    msg->id = ReadLong_14047A230(reader);
    BitRead_ReadString(reader, msg->mode, 32, false, nullptr);
    return !reader->overflow;
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadSignonString(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
} // namespace src_m4

// --- Merged from zqnt_status.cpp ---
namespace src_m5 {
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


extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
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

}

struct ClientState
{
    byte pad[40];
    MessageReader reader;
};
struct Status
{
    int index;
    char name[64];
    char fields[6][64];
};
struct Option { byte pad[108]; int value; };
extern "C" {
extern Status g_Status_14B37C530;
extern const char* g_StatusNames_1412FF5B0[256];
extern Option* g_Preload_141736478;
extern int g_State_14180A128, g_Ready_14180A380;
void Copy_1401F9C10(char*, const char*, size_t);
const char* Party_GetTargetMap_140245D50();
int Format_14047CBE0(char*, size_t, const char*, ...);
void Preload_140341700(const char*, const char*, bool);
void Update_140332360(Status*);
}

// @decomp va=0x140245f40 symbol=ClientState_UpdateStatusFromBuffer status=cleaned name=ClientState_UpdateStatusFromBuffer subsys=network
extern "C" DECOMP_NOINLINE void ClientState_UpdateStatusFromBuffer(ClientState* client)
{
    MessageReader& reader = client->reader;
    int index = byte(reader.Read(8));
    g_Status_14B37C530.index = index;
    Copy_1401F9C10(g_Status_14B37C530.name, g_StatusNames_1412FF5B0[index], 64);
    for (int i = 0; unsigned(i) < 6u; ++i)
        BitRead_ReadString(&reader, g_Status_14B37C530.fields[i], 64, false, nullptr);
    if (g_Preload_141736478->value &&
        (g_State_14180A128 < 2 || (g_State_14180A128 == 8 && g_Ready_14180A380 == 1)))
    {
        const char* name = Party_GetTargetMap_140245D50();
        if (*name)
        {
            char path[260];
            Format_14047CBE0(path, sizeof(path), "vpk/client_%s.bsp", name);
            Preload_140341700(path, name, true);
        }
    }
    Update_140332360(&g_Status_14B37C530);
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadStatusString(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
} // namespace src_m5

// --- Merged from zqnt_stringtable.cpp ---
namespace src_m6 {
// Network: deserializes an SVC_CreateStringTable message from a bitstream reader.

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


extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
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

}
extern "C" char Seek_140479E60(MessageReader*, s64);

struct CreateStringTable
{
    byte header[32];
    char* name;
    int maximum, entries;
    bool fixed;
    int userBytes, userBits, flags, bits;
    MessageReader payload;
    byte reserved[32];
    bool compressed;
    char storage[256];
};

// @decomp va=0x140359af0 symbol=CreateStringTable_Read_140359AF0 status=cleaned name=SVC_CreateStringTable::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CreateStringTable_Read_140359AF0(CreateStringTable* msg, MessageReader* reader)
{
    msg->name = msg->storage;
    BitRead_ReadString(reader, msg->storage, 256, false, nullptr);
    msg->maximum = reader->Read(16);
    int width = 0;
    for (unsigned n = msg->maximum; n >>= 1;)
        ++width;
    msg->entries = reader->Read(width + 1);
    msg->bits = reader->Read(22);
    msg->fixed = reader->One() != 0;
    if (msg->fixed)
    {
        msg->userBytes = reader->Read(12);
        msg->userBits = reader->Read(4);
    }
    else
    {
        msg->userBytes = 0;
        msg->userBits = 0;
    }
    msg->compressed = reader->One() != 0;
    msg->flags = reader->Read(2);
    s64 bits = static_cast<volatile CreateStringTable*>(msg)->bits;
    msg->payload = *reader;
    return Seek_140479E60(reader, reader->Position() + bits) != 0;
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadTableName(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
} // namespace src_m6

// --- Merged from zqnt_voice.cpp ---
namespace src_m7 {
// Network: implements WriteNetMessage, WriteToBuffer, WriteToBuffer.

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

extern "C" void WriteSigned_14046D090(Writer*, int, int);

extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);

struct Block
{
    byte header[32];
    int type, length;
    byte reserved[64];
    void* data;
    int capacity, bits, position;
};


struct ConsoleVoice
{
    byte header[32];
    int type, length;
    int channel;
    bool flag;
    byte reserved[67];
    void* data;
};

struct Message
{
    struct Methods
    {
        void* reserved[5];
        bool (*WriteToBuffer)(Message*, Writer*);
        void* unused[2];
        int (*GetType)(Message*);
        const char* (*GetName)(Message*);
    }* methods;
};

static FORCEINLINE bool WriteBytes(Writer* writer, const void* data, s64 count)
{
    return WriteBits_14046D130(writer, data, count * 8);
}
}

// @decomp va=0x140350f50 symbol=WriteNetMessage_140350F50 status=cleaned name=WriteNetMessage subsys=network
extern "C" DECOMP_NOINLINE bool WriteNetMessage_140350F50(Message* msg, Writer* writer)
{
    msg->methods->GetName(msg);
    WriteCheckedBits_1401F9620(writer, msg->methods->GetType(msg), 7);
    if (writer->overflow)
        return false;
    if (!msg->methods->WriteToBuffer(msg, writer))
        return false;
    return true;
}

// @decomp va=0x1403579c0 symbol=ServerConsoleVoice_Write_1403579C0 status=cleaned name=SVC_DurangoVoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ServerConsoleVoice_Write_1403579C0(ConsoleVoice* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->type, 8);
    WriteCheckedBits_1401F9620(writer, msg->length, 16);
    WriteBits_14046D130(writer, &msg->channel, 2);
    WriteBits_14046D130(writer, &msg->flag, 1);
    return WriteBytes(writer, msg->data, msg->length);
}

// @decomp va=0x140357640 symbol=SVC_VoiceData_Write_357640 status=cleaned name=SVC_VoiceData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_VoiceData_Write_357640(Block* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->type, 8);
    WriteCheckedBits_1401F9620(writer, msg->length, 16);
    return WriteBytes(writer, msg->data, msg->length);
}
} // namespace src_m7
