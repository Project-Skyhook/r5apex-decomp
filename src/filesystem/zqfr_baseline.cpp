// Persistence: reads persistence baseline data fields from a network bit reader.
// @decomp-ltcg
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct PersistenceBitReader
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
                word = bits == 32 ? 0 : word >> bits;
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
static DECOMP_NOINLINE bool BitRead_ReadString(PersistenceBitReader* reader, char* output, int capacity, bool, int* length)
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
// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadPersistenceString(PersistenceBitReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}

namespace
{
struct Field
{
    const char* name;
    int type;
    byte pad[0x1c];
    int length;
};
struct Entry
{
    Field* field;
    size_t offset;
    size_t index;
    size_t flags;
};
struct Schema { Entry entries[16000]; size_t count; };
extern "C" Schema g_Schema_1635172E8;
extern "C" byte g_ReaderTable_141354010[];
extern "C" void Error_140464C60(const char*, ...);
}

// @decomp va=0x140361300 symbol=ReceivePersistenceBaseline_140361300 status=cleaned name=ReceivePersistenceBaseline subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ReceivePersistenceBaseline_140361300(PersistenceBitReader* reader, byte* data)
{
    reader->vtable = g_ReaderTable_141354010;
    for (size_t i = 0; i < g_Schema_1635172E8.count; ++i)
    {
        auto& entry = g_Schema_1635172E8.entries[i];
        auto field = entry.field;
        switch (field->type)
        {
        case 0:
            data[entry.offset] = byte(reader->One());
            break;
        case 1:
            *reinterpret_cast<u32*>(data + entry.offset) = reader->Read(32);
            break;
        case 2:
        {
            union { u32 bits; float value; } number;
            number.bits = reader->Read(32);
            *reinterpret_cast<float*>(data + entry.offset) = number.value;
            break;
        }
        case 3:
            if (!BitRead_ReadString(reader, reinterpret_cast<char*>(data + entry.offset), field->length, false, nullptr))
            {
                Error_140464C60("PersistenceRecieveBaseline() error receiving string for item #%llu (\"%s\").", i, entry.field->name);
                return false;
            }
            break;
        case 4:
            data[entry.offset] = byte(reader->Read(8));
            break;
        default:
            return false;
        }
    }
    return true;
}
