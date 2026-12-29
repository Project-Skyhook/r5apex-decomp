// Network: deserializes key/value pair entries from a network bitstream.
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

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
