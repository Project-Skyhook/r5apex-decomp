// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"
#include <string.h>

// --- Merged from zqec_shutdown27.cpp ---
namespace src_m0 {
// Sends an optional disconnect reason, notifies the handler, removes the socket, and closes the net channel.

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
} // namespace src_m0

// --- Merged from zqec_stats78.cpp ---
namespace src_m1 {
// Collect current and peak usage for small, medium and large heap allocations.


struct PageBucket
{
    byte pad[20];
    int count;
    byte reserved[72];
};

struct PagePools
{
    byte pad[0x420];
    PageBucket buckets[34];
};

extern "C" DECOMP_NOINLINE void CountPagedBytes_14045F3C0(const PagePools* pools, s64* total, s64* __restrict unused)
{
    *unused = 0;
    s64 size = 0;
    for (unsigned i = 0; i < 34; ++i)
        size += pools->buckets[i].count << 16;
    *total = size;
}

struct Segment
{
    char* base;
    size_t size;
    Segment* next;
    unsigned flags;
};

struct Chunk
{
    size_t prevSize, head;
    Chunk *next, *prev, *child[2], *parent;
    unsigned index;
};

struct Heap
{
    unsigned smallMap, treeMap;
    size_t victimSize, topSize;
    void* least;
    Chunk* victim;
    Chunk* top;
    size_t trim;
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    size_t peak;
    unsigned flags;
    char padding[4];
    char lock[24];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" size_t g_Magic_167F4F510;

struct Info { size_t values[10]; };
struct Stat { const char* name; int value; };

extern "C" {
extern Stat g_Stats_14D40B540[64];
extern int g_Count_14D40B950;
extern size_t g_SmallPeak_1696CC5B0, g_MediumPeak_1696CC5A8;
extern Heap *g_Medium_14D40B948, *g_Large_14D40B940;
void CountSmall_14045F9C0(char*, s64*, s64*);
Info* Report_1404697F0(Info*, Heap*);
}
static FORCEINLINE void Push(const char* name, size_t bytes)
{
    if (g_Count_14D40B950 < 64)
    {
        g_Stats_14D40B540[g_Count_14D40B950].name = name;
        g_Stats_14D40B540[g_Count_14D40B950].value = int(bytes);
        ++g_Count_14D40B950;
    }
}
static FORCEINLINE Heap* Validate(Heap* heap)
{
    if (heap->magic != g_Magic_167F4F510)
        Fatal_1411BEAF0();
    return heap;
}

// @decomp va=0x1404623f0 symbol=GetFreePoolBytes status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u64 GetFreePoolBytes(char* self)
{
    s64 used, unused;
    CountSmall_14045F9C0(self + 16, &used, &unused);
    size_t bytes = used;
    size_t free = unused;
    CountPagedBytes_14045F3C0(reinterpret_cast<PagePools*>(self + 0x10e0), &used, &unused);
    bytes += used;
    if (bytes > 0xf000000)
        return 0;
    u64 result = 0xf000000 - unused;
    _ReadBarrier();
    return result - free;
}

// @decomp va=0x1404624d0 symbol=GetStats_1404624D0 status=cleaned name=GetStats_1404624D0 subsys=engine_core
extern "C" DECOMP_NOINLINE int GetStats_1404624D0(char* self, Stat** out)
{
    if (!out)
        return 0;
    s64 used, unused;
    CountSmall_14045F9C0(self + 16, &used, &unused);
    size_t bytes = used;
    CountPagedBytes_14045F3C0(reinterpret_cast<PagePools*>(self + 0x10e0), &used, &unused);
    bytes += used;
    g_SmallPeak_1696CC5B0 = g_SmallPeak_1696CC5B0 > bytes ? g_SmallPeak_1696CC5B0 : bytes;
    g_Count_14D40B950 = 0;
    Push("SBH_cur", bytes);
    Push("SBH_max", g_SmallPeak_1696CC5B0);
    Info info, snapshot;
    info = *Report_1404697F0(&snapshot, Validate(g_Medium_14D40B948));
    bytes = info.values[7];
    g_MediumPeak_1696CC5A8 = g_MediumPeak_1696CC5A8 > bytes ? g_MediumPeak_1696CC5A8 : bytes;
    Push("MBH_cur", bytes);
    Push("MBH_max", g_MediumPeak_1696CC5A8);
    info = *Report_1404697F0(&snapshot, Validate(g_Large_14D40B940));
    Heap* heap = g_Large_14D40B940;
    if (heap->magic != g_Magic_167F4F510)
        Fatal_1411BEAF0();
    size_t current = heap->footprint;
    size_t peak = heap->peak;
    Push("LBH_cur", current);
    Push("LBH_max", peak);
    Push("LBH_arena", info.values[0]);
    Push("LBH_free", info.values[8]);
    *out = g_Stats_14D40B540;
    return g_Count_14D40B950;
}
} // namespace src_m1

// --- Merged from zqec_sys75.cpp ---
namespace src_m2 {
struct Segment
{
    char* base;
    size_t size;
    Segment* next;
    unsigned flags;
};

struct Chunk
{
    size_t prevSize, head;
    Chunk *next, *prev, *child[2], *parent;
    unsigned index;
};

struct Heap
{
    unsigned smallMap, treeMap;
    size_t victimSize, topSize;
    void* least;
    Chunk* victim;
    Chunk* top;
    size_t trim;
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    size_t peak;
    unsigned flags;
    char padding[4];
    char lock[24];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" size_t g_Magic_167F4F510;
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}

extern "C" int Init_1404696E0();
extern "C" void InitTop_140469990(Heap*, void*, size_t);
extern "C" void AddSegment_140469FD0(Heap*, char*, size_t, unsigned);
extern "C" void* PrependAlloc_140469BB0(Heap*, char*, char*, size_t);
extern "C" size_t g_Threshold_167F4F528;
extern "C" size_t g_Granularity_167F4F520;
extern "C" Heap g_Heap_1641E4A00;
extern "C" __declspec(dllimport) void* VirtualAlloc(void*, size_t, unsigned, unsigned);
extern "C" __declspec(noinline) void InitBins_1404699D0(Heap* heap)
{
    for (int i = 0; i < 32; ++i)
    {
        Chunk* bin = reinterpret_cast<Chunk*>(&heap->bins[i * 2]);
        bin->next = bin->prev = bin;
    }
}
static FORCEINLINE void Grow(Heap* heap, size_t length)
{
    size_t total = heap->footprint + length;
    heap->footprint = total;
    if (total > heap->peak)
        heap->peak = total;
}

// @decomp va=0x14046a2b0 symbol=SystemAlloc_14046A2B0 status=cleaned name=sub_14046a2b0 subsys=engine_core
extern "C" void* SystemAlloc_14046A2B0(Heap* heap, size_t size)
{
    Init_1404696E0();
    if ((heap->flags & 1) && size >= g_Threshold_167F4F528)
    {
        size_t length = (size + 62 + g_Granularity_167F4F520) & ~(g_Granularity_167F4F520 - 1);
        if (length > size)
        {
            char* base = static_cast<char*>(VirtualAlloc(nullptr, length, 0x3000, 4));
            if (base && base != reinterpret_cast<char*>(-1))
            {
                size_t low = size_t(base) & 15;
                size_t skip = low == 0 ? 0 : (-low & 15);
                size_t span = length - skip - 32;
                Chunk* p = reinterpret_cast<Chunk*>(size_t(base) + _mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)(skip))));
                p->prevSize = skip | 1;
                p->head = span | 2;
                Offset(p, span)->prevSize = g_Magic_167F4F510 ^ size_t(heap);
                Offset(p, span)->head = 11;
                Offset(p, span)->next = nullptr;
                if (base < heap->least)
                    heap->least = base;
                Grow(heap, length);
                if (&p->next)
                    return &p->next;
            }
        }
    }
    size_t length = (size + 80 + g_Granularity_167F4F520) & ~(g_Granularity_167F4F520 - 1);
    if (length <= size)
        return nullptr;
    char* base = static_cast<char*>(VirtualAlloc(nullptr, length, 0x3000, 4));
    if (!base || base == reinterpret_cast<char*>(-1))
        return nullptr;
    Grow(heap, length);
    if (!heap->top)
    {
        heap->segment.base = base;
        heap->magic = g_Magic_167F4F510;
        heap->least = base;
        heap->segment.size = length;
        heap->segment.flags = 1;
        heap->checks = 255;
        InitBins_1404699D0(heap);
        if (heap == &g_Heap_1641E4A00)
            InitTop_140469990(heap, base, length - 80);
        else
        {
            Chunk* self = reinterpret_cast<Chunk*>(reinterpret_cast<char*>(heap) - 16);
            char* start = reinterpret_cast<char*>(Offset(self, self->head & ~size_t(7)));
            InitTop_140469990(heap, start, length - (start - base) - 80);
        }
    }
    else
    {
        Segment* seg = &heap->segment;
        while (seg && base != seg->base + seg->size)
            seg = seg->next;
        if (seg && !(seg->flags & 8) && (seg->flags & 1) && reinterpret_cast<char*>(heap->top) >= seg->base && reinterpret_cast<char*>(heap->top) < seg->base + seg->size)
        {
            seg->size += length;
            InitTop_140469990(heap, heap->top, heap->topSize + length);
        }
        else
        {
            if (base < heap->least)
                heap->least = base;
            seg = &heap->segment;
            while (seg && seg->base != base + length)
                seg = seg->next;
            if (seg && !(seg->flags & 8) && (seg->flags & 1))
            {
                char* old = seg->base;
                seg->size += length;
                seg->base = base;
                return PrependAlloc_140469BB0(heap, base, old, size);
            }
            AddSegment_140469FD0(heap, base, length, 1);
        }
    }
    if (size >= heap->topSize)
        return nullptr;
    Chunk* p = heap->top;
    size_t remainder = heap->topSize -= size;
    Chunk* rest = heap->top = Offset(p, size);
    rest->head = remainder | 1;
    p->head = size | 3;
    rest->prevSize = g_Magic_167F4F510 ^ size_t(heap);
    return &p->next;
}
} // namespace src_m2

// --- Merged from zqec_table19.cpp ---
namespace src_m3 {
// Engine networking: parses a string-table update message from a bitstream.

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

    FORCEINLINE u32 ReadBit()
    {
        u32 result = word & 1;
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


extern "C" void Host_Error_14022FAB0(const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void ReadBits_14047A470(MessageReader*, void*, int);
static DECOMP_NOINLINE bool ReadTableString(MessageReader* reader, char* output, int capacity, bool, int* length)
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
extern "C" __declspec(dllexport) bool ReadTableStringWithLength(MessageReader* reader, char* output, int capacity, bool line, int* length)
{
    return ReadTableString(reader, output, capacity, line, length);
}
extern "C" byte g_MessageReaderTable_1413329A0[];
struct Entry;
struct Dictionary
{
    virtual void Slot0() = 0;
    virtual int Count() = 0;
    virtual void Slot2() = 0;
    virtual const char* Name(int) = 0;
    virtual bool IsValid(int) = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual Entry* Get(int) = 0;
};
struct Table
{
    byte pad[16];
    const char* name;
    int limit, bits, tick, reserved, flags, spare, size, dataBits;
    byte pad2[16];
    Dictionary* server;
    Dictionary* client;
};
extern "C" bool SetData_14025EE70(Entry*, int, int, const void*);
extern "C" void Changed_14025D1E0(Table*, int, Entry*);
extern "C" int AddString_14025CF30(Table*, bool, const char*, int, const void*);

// @decomp va=0x14025c8e0 symbol=ParseUpdate_14025C8E0 status=cleaned name=ParseUpdate subsys=engine_core
extern "C" void ParseUpdate_14025C8E0(Table* table, MessageReader* reader, int count)
{
    reader->vtable = g_MessageReaderTable_1413329A0;
    int index = -1;
    for (int i = 0; i < count; ++i)
    {
        ++index;
        if (!reader->ReadBit())
            index = reader->Read(table->bits);
        index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(index));
        if (index < 0 || index >= table->limit)
            Host_Error_14022FAB0("Server sent bogus string index %i for table %s\n", index, table->name);
        char name[1024];
        ReadTableString(reader, name, sizeof(name), false, nullptr);
        byte storage[16384] = {};
        byte* data = nullptr;
        int length = 0;
        if (reader->ReadBit())
        {
            int bits;
            if (table->flags & 4)
            {
                length = table->size;
                bits = table->dataBits;
                storage[length - 1] = 0;
            }
            else
            {
                length = reader->Read(14);
                if (length > 16384)
                    Error_140464C60("CNetworkStringTableClient::ParseUpdate: message too large (%d bytes).", length);
                bits = length * 8;
            }
            ReadBits_14047A470(reader, storage, bits);
            data = storage;
        }
        if (index < table->server->Count())
        {
            Dictionary* dict = table->server;
            int n = index;
            if (table->client && index < -1)
            {
                dict = table->client;
                n = -index;
            }
            Entry* item = dict->Get(n);
            if (SetData_14025EE70(item, table->tick, length, data))
                Changed_14025D1E0(table, index, item);
            dict = table->server;
            n = index;
            if (table->client && index < -1)
            {
                dict = table->client;
                n = -index;
            }
            if (dict->IsValid(n))
                dict->Name(n);
        }
        else
            AddString_14025CF30(table, true, name, length, data);
    }
}
} // namespace src_m3

// --- Merged from zqec_var68.cpp ---
namespace src_m4 {
#pragma float_control(precise, on)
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
    byte storage[32];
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
__declspec(dllexport) DECOMP_NOINLINE void WriteChangedBits(Writer* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}


struct State
{
    struct Methods
    {
        void* slots[5];
        int (*GetIndex)(State*);
    }* methods;
    byte reserved[0x68];
    Channel* channel;
    byte pad[0x30];
    int signon;
    byte tail[0x34a28 - 0xac];
};
struct Variable
{
    struct Methods
    {
        void* slots[5];
        const char* (*Name)(Variable*);
        bool (*Flag)(Variable*, int);
        int (*Slot)(Variable*);
    }* methods;
    byte pad[16];
    const char* text;
    byte reserved[8];
    float value;
};
struct CommandBase
{
    struct Methods
    {
        void* slots[6];
        const char* (*Name)(CommandBase*);
    }* methods;
    byte pad[56];
    Variable var;
};
struct Server
{
    void* methods;
    int state;
};
extern "C"
{
extern Variable g_Default_141F0A3A0;
extern State g_Clients_14180A080[];
extern Server g_Server_16073AE00;
extern void (*Acquire_141296960)(void*);
extern void (*Release_141296968)(void*);
void CreateMessage_1401FB160(Message*, const char*, const char*);
void DestroyMessage_1401FB290(Message*);
const char* Clean_140230190(const char*);
void Broadcast_140312470(Server*, Message*, bool, bool);
}

// @decomp va=0x140211730 symbol=VariableChanged_140211730 status=cleaned name=sub_140211730 subsys=engine_core
extern "C" void VariableChanged_140211730(Variable* variable, const char* oldText, float oldValue)
{
    Variable* var = variable == nullptr ? &g_Default_141F0A3A0 : variable;
    if (!oldText)
    {
        if (var->value == oldValue) return;
    }
    else if (!strcmp(var->text, oldText)) return;
    State* clients = g_Clients_14180A080;
    if (var->methods->Flag(var, 0x200))
    {
        var->methods->Slot(var);
        if (clients[clients->methods->GetIndex(clients)].signon >= 2)
        {
            Message msg;
            const char* value = var->text;
            CreateMessage_1401FB160(&msg, var->methods->Name(var), value);
            Channel* channel = clients[clients->methods->GetIndex(clients)].channel;
            if (channel->type)
            {
                Writer* writer = &channel->unreliable;
                if (msg.methods->Reliable(&msg))
                    writer = &channel->reliable;
                writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(writer))));
                if (writer != &channel->unreliable || ((writer->bits - writer->pos) & ~7) >= 2048)
                {
                    channel = reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(channel))));
                    writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(writer))));
                    Acquire_141296960(&channel->lock);
                    msg.methods->Group(&msg);
                    WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
                    if (!writer->overflow)
                        msg.methods->Write(&msg, writer);
                    Release_141296968(&channel->lock);
                }
            }
            DestroyMessage_1401FB290(&msg);
        }
    }
    if (var->methods->Flag(var, 0x2000) && g_Server_16073AE00.state >= 2)
    {
        CommandBase* base = variable ? reinterpret_cast<CommandBase*>(reinterpret_cast<byte*>(variable) - 64) : nullptr;
        Message msg;
        CreateMessage_1401FB160(&msg, base->methods->Name(base), Clean_140230190(var->text));
        Broadcast_140312470(&g_Server_16073AE00, &msg, false, false);
        DestroyMessage_1401FB290(&msg);
    }
}
} // namespace src_m4

// --- Merged from zqec_write21.cpp ---
namespace src_m5 {
// Engine networking: serializes a string table payload to a bit writer.

namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow;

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
        unsigned mask = 1u << (position & 7);
        if (bit)
            *target |= mask;
        else
            *target &= ~mask;
        ++position;
    }
};

struct Entry
{
    const void* data;
    int length;
};
struct Dictionary
{
    virtual void Slot0() = 0;
    virtual int Count() = 0;
    virtual void Slot2() = 0;
    virtual const char* Name(int) = 0;
    virtual bool IsValid(int) = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual Entry* Get(int) = 0;
};
struct Table
{
    byte pad[16];
    const char* name;
    int limit, bits, tick, reserved, flags, spare, size, dataBits;
    byte pad2[16];
    Dictionary* server;
    Dictionary* client;
};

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
extern "C" void WriteBits_14046D130(BitWriter*, const void*, s64);
extern "C" void WriteString_14046DE30(BitWriter*, const char*);

static FORCEINLINE void WriteData(BitWriter* writer, Entry* entry)
{
    int length = entry->length;
    const void* data = entry->data;
    if (length > 0)
    {
        writer->WriteBit(true);
        WriteCheckedBits_1401F9620(writer, short(length), 16);
        WriteBits_14046D130(writer, data, s64(length) * 8);
    }
    else
        writer->WriteBit(false);
}
}

__declspec(dllexport) DECOMP_NOINLINE void WriteTableBits(BitWriter* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}

// @decomp va=0x14025d260 symbol=WriteTable_14025D260 status=cleaned name=WriteTable subsys=engine_core
extern "C" void WriteTable_14025D260(Table* table, BitWriter* writer)
{
    int count = table->server->Count();
    WriteCheckedBits_1401F9620(writer, count, 16);
    for (int i = 0; i < count; ++i)
    {
        Dictionary* dict = table->server;
        int n = i;
        if (table->client && i < -1)
        {
            dict = table->client;
            n = -i;
        }
        WriteString_14046DE30(writer, dict->IsValid(n) ? dict->Name(n) : nullptr);
        dict = table->server;
        n = i;
        if (table->client && i < -1)
        {
            dict = table->client;
            n = -i;
        }
        WriteData(writer, dict->Get(n));
    }
    if (table->client)
    {
        writer->WriteBit(true);
        int clients = table->client->Count();
        WriteCheckedBits_1401F9620(writer, clients, 16);
        for (int i = 0; i < clients; ++i)
        {
            WriteString_14046DE30(writer, table->client->Name(i));
            WriteData(writer, table->client->Get(i));
        }
    }
    else
        writer->WriteBit(false);
}
} // namespace src_m5

// --- Merged from zqec_write70.cpp ---
namespace src_m6 {
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteUnsigned(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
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
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    WriteUnsigned(writer, value, bits);
}


// @decomp va=0x14046d130 symbol=WriteBits_14046D130 status=cleaned name=sub_14046d130 subsys=engine_core
extern "C" DECOMP_NOINLINE bool WriteBits_14046D130(Writer* writer, const void* data, s64 bitCount)
{
    if (writer->pos + bitCount > writer->bits)
    {
        writer->overflow = true;
        return false;
    }
    int remaining = int(bitCount);
    const byte* src = static_cast<const byte*>(data);
    while ((uintptr_t(src) & 3) && remaining >= 8)
    {
        WriteUnsigned(writer, *src++, 8);
        remaining -= 8;
    }

    if (remaining >= 32)
    {
        if (!(writer->pos & 7))
        {
            unsigned* start = writer->data;
            int bytes = remaining >> 3;
            int bulk = bytes * 8;
            memcpy(reinterpret_cast<byte*>(start) + (writer->pos >> 3), src, bytes);
            src += bytes;
            remaining -= bulk;
            writer->pos += bulk;
        }
        else
        {
            unsigned offset = writer->pos & 31;
            unsigned word = writer->pos >> 5;
            int available = 32 - offset;
            int stop = _mm_cvtsi128_si32(_mm_cvtsi32_si128(available + 32));
            unsigned pending = writer->data[word] & g_WriteMasks_14D40D6A0[offset][32];
            while (remaining >= stop)
            {
                unsigned val = *reinterpret_cast<const unsigned*>(src);
                writer->data[word++] = pending | (val << offset);
                pending = val >> available;
                writer->pos += 32;
                src += 4;
                remaining -= 32;
            }
            writer->data[word] = pending;
            if (remaining >= 32)
            {
                WriteCheckedBits_1401F9620(writer, *reinterpret_cast<const unsigned*>(src), 32);
                src += 4;
                remaining -= 32;
            }
        }
    }
    while (remaining >= 8)
    {
        WriteUnsigned(writer, *src++, 8);
        remaining -= 8;
    }
    if (remaining)
        WriteCheckedBits_1401F9620(writer, *src, remaining);
    return !writer->overflow;
}
} // namespace src_m6

// --- Merged from zqsl_flags.cpp ---
namespace src_m7 {
namespace
{
struct Buffer
{
    ~Buffer();
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0 && data)
        Memory()->Free(data);
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Field
{
    const char* name;
    int type;
    unsigned count;
    union { Field* first; u64 enabled; };
    Field* next;
};
struct Root { int type; unsigned count; Field* first; };
struct Pool
{
    void* allocate;
    void (*release)(Pool*, Root*);
};
extern "C" {
extern Pool g_Pool_14171C180;
extern FileSystem* g_FS_14D40B390;
void FreeValue_140444890(Root*, Pool*);
void Error_140464C60(const char*, ...);
Root* ParseDocument(const char*, byte*, int, unsigned**);
size_t FormatCount_260_140362AA0(char*, const char*, ...);
unsigned HashAligned_14046CD60(const char*);
unsigned HashUnaligned_14046CD70(const char*);
void InitSharedString_140270470(char**, const char*);
struct Setting { char* name; int value; };
Setting* InsertFlag(unsigned*, char**);
}
static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    return ParseDocument(name, data, type, indices);
}

static DECOMP_NOINLINE Setting* SetFlag_140459940(void*, unsigned* hash, char** name)
{
    return InsertFlag(hash, name);
}
}

extern "C" __declspec(dllexport) Root* ParseFlagDocument(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

// @decomp va=0x140458d50 symbol=LoadFlagSet_140458D50 status=cleaned name=LoadFlagSet subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadFlagSet_140458D50(const char* file)
{
    char filename[260];
    FormatCount_260_140362AA0(filename, "%s%s%s", "resource\\dfs\\", file, ".flagset");
    alignas(16) Buffer buffer;
    buffer.grow = 0;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    auto* methods = fs->table;
    if (!methods->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
    {
        Error_140464C60("DFS_SetFlagsFromFlagsetFile: Could not load file '%s'.\n", filename);
        return;
    }

    Root* root = ReadManifest_140446F20("resource\\dfs\\featureFlags.rson", buffer.data, 8, nullptr, nullptr);
    if (!root)
    {
        Error_140464C60("DFS_SetFlagsFromFlagsetFile: Failure parsing file '%s'.\n", filename);
        return;
    }

    for (Field* entry = root->first->first; entry; entry = entry->next)
    {
        const char* key = entry->name;
        auto hashFn = ((u64)key & 3) ? HashUnaligned_14046CD70 : HashAligned_14046CD60;
        unsigned hash = hashFn(key);
        char* name;
        InitSharedString_140270470(&name, key);
        Setting* setting = SetFlag_140459940(nullptr, &hash, &name);
        setting->value = entry->enabled ? 1 : 2;
    }
    FreeValue_140444890(root, &g_Pool_14171C180);
    g_Pool_14171C180.release(&g_Pool_14171C180, root);
}
} // namespace src_m7
