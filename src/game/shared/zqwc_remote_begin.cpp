// Weapons and combat: begins remote script function registration and resets checksum state.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" int g_Registration_1656057D8;
extern "C" u32 g_Checksum_1656057E0;
extern "C" u64 g_Entries_1656DD268;
extern "C" const byte g_Version_141492618[];
extern "C" const u32 g_CrcTable_141314540[256];
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer)
{
    size_t length = 1;
    u32 crc = ~u32(0);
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

}

// @decomp va=0x14098f980 symbol=Remote_Begin_14098F980 status=cleaned name=Script_Remote_BeginRegisteringFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Remote_Begin_14098F980()
{
    if (g_Registration_1656057D8)
    {
        Warning_1408DDB70("Already called this function.");
        return;
    }
    g_Registration_1656057D8 = 1;
    *static_cast<volatile u32*>(&g_Checksum_1656057E0) = ~0u;
    g_Entries_1656DD268 = 0;
    g_Checksum_1656057E0 = HashKey(g_Version_141492618);
}


