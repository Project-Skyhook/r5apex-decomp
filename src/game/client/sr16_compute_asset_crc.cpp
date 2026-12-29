// Computes a CRC-32 key from a directory path, filename basename, and two 32-bit tags.
#include "tier0/platform.h"
#include <string.h>

extern "C" const u32 g_CrcTable_141314540[256];
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32* state, const void* buffer, size_t length);
extern "C" char* sub_1411BD6D0(char* dst, const char* src, size_t count); // strncpy
extern "C" char* sub_1411C1878(char* str);                                // _strlwr

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE void CRC32_ProcessBuffer_Inline(u32* state, const void* buffer, size_t length)
{
    u32 crc = *state;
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
            *state = crc;
            return;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            *state = crc;
            return;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        const u32* p = reinterpret_cast<const u32*>(data);
        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= p[0];
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= p[1];
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            p += 2;
        }
        data = reinterpret_cast<const u8*>(p);
        length &= 7;
    }
}

// @decomp va=0x140880560 symbol=ComputeAssetCRC status=cleaned name=sub_140880560 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 ComputeAssetCRC(const char* dir, const char* path, u32 valA, u32 valB)
{
    u32 crc = 0xFFFFFFFFu;
    char buf[512];

    sub_1411BD6D0(buf, dir, sizeof(buf));
    buf[sizeof(buf) - 1] = '\0';
    sub_1411C1878(buf);

    CRC32_ProcessBuffer_14046DEE0(&crc, buf, strlen(buf));

    sub_1411BD6D0(buf, path, sizeof(buf));
    buf[sizeof(buf) - 1] = '\0';
    sub_1411C1878(buf);

    const char* name = buf + strlen(buf);
    while (name > buf)
    {
        const char* prev = name;
        char c = *--name;
        if (c == '\\' || c == '/')
        {
            name = prev;
            break;
        }
    }

    CRC32_ProcessBuffer_14046DEE0(&crc, name, strlen(name));

    u32* pCrc = &crc;
    CRC32_ProcessBuffer_Inline(pCrc, &valA, 4);
    CRC32_ProcessBuffer_Inline(pCrc, &valB, 4);
    return ~crc;
}
