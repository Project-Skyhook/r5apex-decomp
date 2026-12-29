// Client entities: resets a client timer record with a new key.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[(crc & size_t(255)) ^ size_t(value)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer)
{
    size_t length = 8;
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
            return ~crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return ~crc;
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

extern "C" int g_Reset_14D4D96E4;
struct ClientTimer
{
    byte pad[12];
    bool active;
    float phase;
    byte reserved[12];
    u64 key;
};

// @decomp va=0x14086d740 symbol=ResetClientTimer_14086D740 status=cleaned name=ResetClientTimer subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetClientTimer_14086D740(ClientTimer* timer, u64 key)
{
    timer->key = key;
    timer->active = false;
    u32 hash = HashKey(&key);
    g_Reset_14D4D96E4 = 0;
    timer->phase = float((hash % 60) * 0.2 / 60.0);
}
