// Weapons and combat: initializes client-side checksum descriptor entries.
#include <intrin.h>
#include "tier0/platform.h"

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 ProcessName(const void* buffer, size_t length)
{
    u32 crc = ~0u;
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            _ReadWriteBarrier();
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}

#include <cstring>
#include <cstddef>

namespace
{
struct Record
{
    const char* name;
    byte reserved[12];
    u32 checksum;
};
}
extern "C" Record g_Records_141723E90[45];
extern "C" int g_Current_142346838;

// @decomp va=0x140a36140 symbol=InitializeChecksums_140A36140 status=cleaned name=InitializeChecksums subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeChecksums_140A36140()
{
    g_Current_142346838 = 0;
    byte* checksum = reinterpret_cast<byte*>(g_Records_141723E90) + offsetof(Record, checksum);
    for (size_t i = 0; i < 45; ++i)
    {
        const char* name = *reinterpret_cast<const char**>(checksum - offsetof(Record, checksum));
        u32 state = ProcessName(name, strlen(name));
        *reinterpret_cast<u32*>(checksum) = ~state;
        checksum += sizeof(Record);
    }
}

