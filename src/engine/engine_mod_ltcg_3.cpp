// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqec_jobs54.cpp ---
namespace src_m0 {
namespace
{
struct Job
{
    void *context;
    void (*callback)();
    u32 queue;
    u32 count, start, end;
    u64 state;
    void *next;
    byte pad[16];
};
using Callback = void (*)();
struct Buffer { void* head; byte* data; u32 offset; };
struct Unused {};
extern "C"
{
extern u32 g_State_1666ED434, g_Active_1666ED430, g_First_1666ED428, g_Last_1666ED42C, g_Prev_1666ED424, g_Index_1666ED410, g_Count_1666ED418;
extern u64 g_Frame_1666ED438, g_Time_14B37C4F0;
extern Job g_Jobs_167EE3E00[];
extern byte g_Queue_14B37CA3B;
u32 Allocate_14045CDF0();
void Wait_14045BF20(u32, int, u64);
void Signal_14045B310(u32, Job*);
void Finish_14022D1A0();
void Flush_14026AA50();
void Dispatch_14022D0B0();
extern void (*g_Call_14C1DF308)(Callback);
extern Buffer* (*g_Reserve_14C1DF318)(Callback, int, int);
extern void (*g_End_14C1DF328)(int);

u32 SubmitJob(byte, u32, void*, u32, int, u32*, u32, Job*, bool);
static DECOMP_NOINLINE u32 Submit_14045AB90(byte queue, u32 parent, void* data, u32 done, Unused,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return SubmitJob(queue, parent, data, done, count, handle, index, job, flag);
}
__declspec(dllexport) u32 Trace_SubmitJob(byte queue, u32 parent, void* data, u32 done,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return Submit_14045AB90(queue, parent, data, done, {}, count, handle, index, job, flag);
}
}
static FORCEINLINE u32 Create()
{
    u32 index = Allocate_14045CDF0();
    u32 id;
    _addcarry_u32(0, index, 0, &id);
    Job& job = g_Jobs_167EE3E00[index];
    job.context = nullptr;
    job.callback = nullptr;
    job.queue = 0;
    job.count = 1;
    job.start = job.end = 0;
    job.next = nullptr;
    return (u32(job.state >> 32) & 0xfffff000) | id | 0x3000;
}
}

// @decomp va=0x14022d290 symbol=TraceJobs_14022D290 status=cleaned name=sub_14022d290 subsys=engine_core
extern "C" DECOMP_NOINLINE void TraceJobs_14022D290(void* data, bool done)
{
    bool first = !g_State_1666ED434;
    if (first)
    {
        g_Frame_1666ED438 = g_Time_14B37C4F0;
        g_Active_1666ED430 = 1;
        g_State_1666ED434 = 1;
        g_Last_1666ED42C = Create();
        Wait_14045BF20(g_First_1666ED428, 0, ~0ULL);
        g_Index_1666ED410 = 0;
        Wait_14045BF20(g_Prev_1666ED424, 0, ~0ULL);
        g_Prev_1666ED424 = Create();
        ++g_Count_1666ED418;
    }
    if (done)
    {
        g_State_1666ED434 = 0;
        if (!g_Active_1666ED430)
            g_Call_14C1DF308(Finish_14022D1A0);
    }
    u32 parent = g_Last_1666ED42C;
    byte queue = g_Queue_14B37CA3B;
    u32 index = Allocate_14045CDF0();
    g_First_1666ED428 = Submit_14045AB90(queue, parent, data, done, {}, 1, &g_First_1666ED428, index, &g_Jobs_167EE3E00[index], false);
    if (done)
        Signal_14045B310(g_Last_1666ED42C, &g_Jobs_167EE3E00[g_Last_1666ED42C & 4095]);
    if (first)
    {
        Buffer* buffer = g_Reserve_14C1DF318(Flush_14026AA50, 8, 7);
        *(Callback*)(buffer->data + buffer->offset) = Dispatch_14022D0B0;
        g_End_14C1DF328(8);
    }
}
} // namespace src_m0

// --- Merged from zqec_lump40.cpp ---
namespace src_m1 {
namespace
{
struct Lump { int offset, size, version, id; };
struct Map { byte pad[12]; unsigned last; Lump lumps[128]; };
struct Entry { int id; u16 flags, version; int offset, size; };
struct Directory { int count; Entry entries[1]; };
struct Bytes { byte* data; s64 capacity, grow; };
struct Node { int id; u16 flags, version; Bytes buffer; u16 prev, next; };
struct List
{
    Node* nodes;
    s64 capacity, grow;
    u16 head, tail, free, count, total, last;
};
}
extern "C" List g_List_14172DD30;
extern "C" Map* g_Map_14832D538;
extern "C" bool g_Loaded_1481854B3;
extern "C" void GlobalLinkedBufList_PurgeAll();
extern "C" u16 UtlLinkedList40_AllocGlobal_14172DD30();
extern "C" void Resize_1401C78E0(Bytes*, s64);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static DECOMP_NOINLINE void Unlink_1401E0370(List*, u16 index)
{
    List& list = g_List_14172DD30;
    if (index >= (u16)list.capacity || index > list.last)
        return;
    Node& node = list.nodes[index];
    if (node.prev == index)
        return;
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}

static FORCEINLINE u16 Append(void*)
{
    List& list = g_List_14172DD30;
    u16 index = UtlLinkedList40_AllocGlobal_14172DD30();
    if (index == 0xffff)
        return 0xffff;
    Unlink_1401E0370(&list, index);
    Node& node = list.nodes[index];
    node.next = 0xffff;
    u16 tail = list.tail;
    node.prev = tail;
    list.tail = index;
    if (tail == 0xffff)
        list.head = index;
    else
        list.nodes[tail].next = index;
    ++list.count;
    Bytes& buffer = list.nodes[index].buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    return index;
}

// @decomp va=0x1401dbf40 symbol=LoadGameLumps_1401DBF40 status=cleaned name=sub_1401dbf40 subsys=engine_core
extern "C" void LoadGameLumps_1401DBF40(void*, void* data)
{
    void* saved = data;
    Map* map = g_Map_14832D538;
    GlobalLinkedBufList_PurgeAll();
    g_Loaded_1481854B3 = true;
    Lump* lump = map->last < 35 ? nullptr : &map->lumps[35];
    if (!lump || lump->size <= 0)
        return;
    Directory* directory = (Directory*)((byte*)map + lump->offset);
    for (int i = 0; i < directory->count; ++i)
    {
        Entry& entry = directory->entries[i];
        int size = entry.size;
        u16 version = entry.version;
        u16 flags = entry.flags;
        int id = entry.id;
        u16 index = Append(saved);
        g_List_14172DD30.nodes[index].id = id;
        g_List_14172DD30.nodes[index].flags = flags;
        g_List_14172DD30.nodes[index].version = version;
        Resize_1401C78E0(&g_List_14172DD30.nodes[index].buffer, size);
        Copy_14119E100(g_List_14172DD30.nodes[index].buffer.data, (byte*)map + entry.offset, size);
    }
}
} // namespace src_m1

// --- Merged from zqec_object42.cpp ---
namespace src_m2 {
namespace
{
struct Stream { const char* cursor; char* output; const char* start; };
struct Reader { byte pad[48]; int error; size_t offset; };
struct Value { u64 data; union { u64 bits; struct { u32 count; u16 high; u16 type; }; }; };
struct Stack { void* allocator; void* owner; Value* begin; Value* top; Value* end; };
struct Document { byte pad[32]; Stack stack; };
}
extern "C" void Grow_1401F33A0(Stack*);
extern "C" void ParseValue_1401F1EC0(Reader*, Stream*, Document*);
extern "C" bool FrameStack_Push32(Document*, unsigned);

extern "C" void ParseString_1401F20F0(Reader*, Stream*, Document*, bool);

static FORCEINLINE void SkipSpace(Stream& src)
{
    struct Local
    {
        Stream copy;
        Stream& original;
        ~Local() { original = copy; }
    } local = {src, src};
    Stream& copy = local.copy;
    while (*copy.cursor == ' ' || *copy.cursor == '\r' || *copy.cursor == '\n' || *copy.cursor == '\t')
        ++copy.cursor;
}

// @decomp va=0x1401f1e70 symbol=SkipSpace_1401F1E70 status=cleaned name=SkipSpace subsys=engine_core linkage=internal
static DECOMP_NOINLINE void SkipSpace_1401F1E70(Reader*, Stream* src)
{
    SkipSpace(*src);
}

// @decomp va=0x1401f2390 symbol=ParseObject_1401F2390 status=cleaned name=sub_1401f2390 subsys=engine_core
extern "C" void ParseObject_1401F2390(Reader* reader, Stream* src, Document* doc)
{
    ++src->cursor;
    Stack& stack = doc->stack;
    if (stack.top + 1 > stack.end)
        Grow_1401F33A0(&stack);
    Value* value = stack.top++;
    memset(value, 0, sizeof(*value));
    value->type = 3;
    SkipSpace(*src);
    if (reader->error)
        return;
    if (*src->cursor == '}')
    {
        ++src->cursor;
        Value& result = stack.top[-1];
        result.type = 3;
        result.bits &= 0xffff000000000000ull;
        result.data = 0;
        return;
    }
    unsigned count = 0;
    for (;;)
    {
        if (reader->error)
            return;
        if (*src->cursor != '"')
        {
            size_t offset = src->cursor - src->start;
            reader->error = 4;
            reader->offset = offset;
            return;
        }
        ParseString_1401F20F0(reader, src, doc, true);
        if (reader->error)
            return;
        SkipSpace(*src);
        if (reader->error)
            return;
        if (*src->cursor != ':')
        {
            size_t offset = src->cursor - src->start;
            reader->error = 5;
            reader->offset = offset;
            return;
        }
        ++src->cursor;
        SkipSpace(*src);
        if (reader->error)
            return;
        ParseValue_1401F1EC0(reader, src, doc);
        if (reader->error)
            return;
        SkipSpace(*src);
        if (reader->error)
            return;
        ++count;
        char delim = *src->cursor;
        if (delim == ',')
        {
            ++src->cursor;
            SkipSpace_1401F1E70(reader, src);
        }
        else if (delim != '}')
        {
            size_t offset = src->cursor - src->start;
            reader->error = 6;
            reader->offset = offset;
            return;
        }
        else
        {
            ++src->cursor;
            if (!FrameStack_Push32(doc, count))
            {
                size_t offset = src->cursor - src->start;
                reader->error = 16;
                reader->offset = offset;
            }
            return;
        }
    }
}
} // namespace src_m2

// --- Merged from zqec_offer23.cpp ---
namespace src_m3 {
// Engine networking: serializes a store offer purchase user message.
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

extern "C" u8 g_PlaylistOverrides_14B380100[];
extern "C" u64 g_PlaylistOverrideCount_14B383398;

static FORCEINLINE void WriteString_Playlist(Writer* buf, const char* s)
{
    size_t len = strlen(s);
    WriteCheckedBits_1401F9620(buf, static_cast<u32>(len), 8);
    if (static_cast<int>(len))
        WriteBits_14046D130(buf, s, 8LL * static_cast<int>(len));
}

// @decomp va=0x1402767f0 symbol=Playlist_WriteOverridesToBuffer status=cleaned name=Playlist_WriteOverridesToBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE void Playlist_WriteOverridesToBuffer(u8* playlist)
{
    u64 count = g_PlaylistOverrideCount_14B383398;
    Writer* buf = reinterpret_cast<Writer*>(playlist + 104);
    WriteCheckedBits_1401F9620(buf, static_cast<u32>(count), 8);

    if (count)
    {
        char* entry = reinterpret_cast<char*>(g_PlaylistOverrides_14B380100);
        do
        {
            WriteString_Playlist(buf, entry);
            WriteString_Playlist(buf, entry + 128);
            entry += 192;
            --count;
        } while (count);
    }

    if (playlist[124])
        Error_140464C60("Playlist_WriteOverridesToBuffer() overflowed on buffer of size %d.", *reinterpret_cast<int*>(playlist + 112));
}

struct U64Entry { u64 value; u64 state; };
struct U64Table { byte reserved[0x28]; int count; U64Entry* entries; };
static DECOMP_FORCEINLINE void WriteTableValue(Writer* w, const u64& v)
{
    const unsigned* words = reinterpret_cast<const unsigned*>(&v);
    WriteCheckedBits_1401F9620(w, words[0], 32);
    WriteCheckedBits_1401F9620(w, words[1], 32);
}

// @decomp va=0x14025b9b0 symbol=WriteU64Table_14025B9B0 status=cleaned name=CNetworkU64Table::vfunc_16 subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteU64Table_14025B9B0(const U64Table* table, Writer* writer)
{
    int count = table->count;
    WriteCheckedBits_1401F9620(writer, count, 16);
    for (int i = 0; i < count; ++i)
    {
        u64 v = table->entries[i].value;
        WriteTableValue(writer, v);
    }
}
} // namespace src_m3
