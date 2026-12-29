// Network: implements ReadMessageFields, ReadVariant.
// @decomp-ltcg
#include "tier0/platform.h"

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

struct MessageFields
{
    byte header[32];
    int fields[4];
    char text[256];
};

// @decomp va=0x140351eb0 symbol=ReadMessageFields_140351EB0 status=cleaned name=ReadMessageFields subsys=network
extern "C" DECOMP_NOINLINE bool ReadMessageFields_140351EB0(MessageFields* msg, MessageReader* reader)
{
    msg->fields[2] = reader->Read(32);
    msg->fields[0] = reader->Read(32);
    msg->fields[1] = reader->Read(32);
    msg->fields[3] = reader->Read(32);
    BitRead_ReadString(reader, msg->text, 256, false, nullptr);
    return !reader->overflow;
}

struct VariantMessage
{
    byte header[32];
    s64 index;
    int type;
    union
    {
        bool flag;
        int number;
        float real;
        const char* string;
        byte character;
    } value;
    char text[256];
};

// @decomp va=0x140355c50 symbol=ReadVariant_140355C50 status=cleaned name=ReadVariant subsys=network
extern "C" DECOMP_NOINLINE bool ReadVariant_140355C50(VariantMessage* msg, MessageReader* reader)
{
    msg->index = short(reader->Read(16));
    msg->type = byte(reader->Read(8));
    switch (msg->type)
    {
    case 0:
        msg->value.flag = reader->One() != 0;
        break;
    case 1:
        msg->value.number = reader->Read(32);
        break;
    case 2:
    {
        unsigned bits = reader->Read(32);
        msg->value.real = *reinterpret_cast<float*>(&bits);
        break;
    }
    case 3:
        BitRead_ReadString(reader, msg->text, 256, false, nullptr);
        msg->value.string = msg->text;
        break;
    case 4:
        msg->value.character = byte(reader->Read(8));
        break;
    default:
        return false;
    }
    return true;
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadFieldString(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
