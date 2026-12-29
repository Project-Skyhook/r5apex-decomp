// Engine core: parses playlist override entries and marks the playlist state dirty.
#include <string.h>
#include "tier0/platform.h"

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


struct PlaylistMessage
{
    byte header[40];
    MessageReader reader;
};
struct PlaylistOverride
{
    char name[128];
    char value[64];
};
extern "C" PlaylistOverride g_Overrides_14B380100[64];
extern "C" bool g_PlaylistDirty_14B3800D5;
extern "C" size_t g_OverrideCount_14B383398;
extern "C" void Error_140464C60(const char*, ...);
extern "C" void ReadBits_14047A470(MessageReader*, void*, int);

// @decomp va=0x140276910 symbol=ReadPlaylistOverrides_140276910 status=cleaned name=ReadPlaylistOverrides subsys=engine_core
extern "C" void ReadPlaylistOverrides_140276910(PlaylistMessage* message)
{
    MessageReader& reader = message->reader;
    unsigned count = (byte)reader.Read(8);
    if (count > 64)
        Error_140464C60("Received invalid playlist override count from server: %d", count);
    for (unsigned i = 0; i < count; ++i)
    {
        PlaylistOverride& entry = g_Overrides_14B380100[i];
        unsigned nameLength = (byte)reader.Read(8);
        if (nameLength >= sizeof(entry.name))
            Error_140464C60("Received invalid playlist override name length: %d", nameLength);
        if (nameLength)
            ReadBits_14047A470(&reader, entry.name, nameLength * 8);
        entry.name[nameLength] = 0;
        unsigned valueLength = (byte)reader.Read(8);
        if (valueLength >= sizeof(entry.value))
            Error_140464C60("Received invalid playlist override value length: %d", valueLength);
        if (valueLength)
            ReadBits_14047A470(&reader, entry.value, valueLength * 8);
        entry.value[valueLength] = 0;
    }
    g_OverrideCount_14B383398 = count;
    g_PlaylistDirty_14B3800D5 = false;
}
