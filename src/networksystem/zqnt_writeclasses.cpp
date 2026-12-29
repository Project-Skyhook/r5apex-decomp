// Network: serializes server class descriptors to a bit writer.
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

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

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 1;
    while (current < needed)
        current *= 2;
    return current;
}

template<class T> static FORCEINLINE void Grow(Entries<T>& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;

    s64 increment = _mm_cvtsi128_si64(_mm_cvtsi64_si128(extra));
    s64 needed = list.capacity + increment;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<T*>(Memory()->Realloc(list.entries, list.capacity * sizeof(T)));
    else
    {
        size_t bytes = list.capacity * sizeof(T);
        list.entries = static_cast<T*>(Memory()->Alloc(bytes));
    }
}

template<class T> static FORCEINLINE void Append(Entries<T>& list, const T& system)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = system;
}


struct ClassInfo { int index; char table[256], name[256]; };
struct Table { byte pad[0x4b8]; const char* name; };
struct ServerClass
{
    const char* name;
    Table* table;
    ServerClass* next;
    int index;
};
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


struct Message;
struct Methods
{
    void* reserved[5];
    bool (*Write)(Message*, Writer*);
    void* gap[2];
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
    bool local;
    Entries<ClassInfo> entries;
    int total;
};

extern "C" Methods g_ClassTable_14133F940;
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

extern "C" void DestroyClasses_1402BD570(Message*);
}

// @decomp va=0x14030bed0 symbol=WriteServerClasses_14030BED0 status=cleaned name=WriteServerClasses subsys=network
extern "C" DECOMP_NOINLINE void WriteServerClasses_14030BED0(ServerClass* item, Writer* writer)
{
    __declspec(align(16)) Message msg;
    msg.reliable = true;
    msg.methods = &g_ClassTable_14133F940;
    msg.group = 0;
    msg.channel = nullptr;
    msg.entries.entries = nullptr;
    msg.entries.capacity = 0;
    msg.entries.growSize = 0;
    msg.entries.count = 0;
    msg.local = false;
    for (; item; item = item->next)
    {
        ClassInfo entry;
        entry.index = item->index;
        Strncpy_1411BD6D0(entry.table, item->table->name, 256);
        entry.table[255] = 0;
        Strncpy_1411BD6D0(entry.name, item->name, 256);
        entry.name[255] = 0;
        Append(msg.entries, entry);
    }
    msg.methods->Name(&msg);
    WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
    if (!writer->overflow)
        msg.methods->Write(&msg, writer);
    DestroyClasses_1402BD570(&msg);
}

extern "C" __declspec(dllexport) void WriteClassField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}

