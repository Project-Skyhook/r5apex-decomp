#include "tier0/platform.h"
#include <cstring>

namespace
{
struct MessageReader
{
    const char* debugName;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    s64 byteCount;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + ((reinterpret_cast<intptr_t>(next) - reinterpret_cast<intptr_t>(start)) >> 2) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE u32 FetchWord(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            u32 result = 0;
            next = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(next) + 4);
            if (immediate) overflow = true;
            return result;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            return 0;
        }
        else
        {
            u32 result;
            memcpy(&result, next, 4);
            next = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(next) + 4);
            return result;
        }
    }

    FORCEINLINE u32 ReadFirstBit()
    {
        u32 result = word & 1;
        if (--available == 0)
        {
            available = 32;
            word = FetchWord(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            next = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(next) + 4);
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
        {
            memcpy(&word, next, 4);
            next = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(next) + 4);
        }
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

};
extern "C" bool BitRead_Seek(MessageReader*, s64);
static FORCEINLINE void Skip(MessageReader* reader, s64 bits)
{
    BitRead_Seek(reader, reader->Position() + bits);
}

struct Property
{
    int type;
    int bits;
    byte pad[80];
    unsigned flags;
};

}

// @decomp va=0x140218ee0 symbol=SkipDeltaFloat_140218EE0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void SkipDeltaFloat_140218EE0(const Property* property, MessageReader* reader)
{
    if (reader->ReadFirstBit())
        Skip(reader, 3);
    else if (!reader->ReadBit())
        Skip(reader, property->bits);
}
