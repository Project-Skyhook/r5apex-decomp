#include "tier0/platform.h"
#include <string.h>

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer, u32 crc)
{
    size_t length = 1;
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

namespace
{
extern "C" int g_Stage_1656057D8;
extern "C" u32 g_Crc_1656057E0;
extern "C" size_t g_Registered_1656DD268;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Update_14046DEE0(u32*, const void*, size_t);
extern "C" void Register_14098F880(void*, int, int, bool, bool, void*);
extern "C" byte g_Entries_1656037D0[];
struct Registration
{
    char* names[256];
    char buffer[8192];
    unsigned count, used;
};
extern "C" Registration g_Registration_165600FC8;
}

// @decomp va=0x14098fc20 symbol=RegisterClientFunction_14098FC20 status=matched name=RegisterClientFunction subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RegisterClientFunction_14098FC20(void* context, const char* name)
{
    if (g_Stage_1656057D8 < 1)
    {
        Error_1408DDB70("Can't register '%s' - Haven't called BeginRegisteringFunctions().", name);
        return;
    }
    if (g_Stage_1656057D8 >= 4)
    {
        Error_1408DDB70("Can't register '%s' - Already called BeginRegisteringFunctions().", name);
        return;
    }
    unsigned length = static_cast<unsigned>(strlen(name)) + 1;
    if (length <= 8192 - g_Registration_165600FC8.used && g_Registration_165600FC8.count != 256)
    {
        char* dest = g_Registration_165600FC8.buffer + g_Registration_165600FC8.used;
        ptrdiff_t d = dest - name; const char* s = name; char c; do { c = *s; *const_cast<char*>(s + d) = c; ++s; } while (c);
        g_Registration_165600FC8.used += length;
        g_Registration_165600FC8.names[g_Registration_165600FC8.count++] = dest;
    }
    else
        Error_1408DDB70("Out of room to register client function \"%s\" - Usage: %d/%d entries, %d/%d buffer.",
            name, g_Registration_165600FC8.count, 256, g_Registration_165600FC8.used, 8192);
    Register_14098F880(g_Entries_1656037D0, 0, 0, true, false, nullptr);
    byte& type = *reinterpret_cast<byte*>(&context);
    type = 0;
    g_Crc_1656057E0 = HashKey(&type, g_Crc_1656057E0);
    Update_14046DEE0(&g_Crc_1656057E0, name, strlen(name));
    ++g_Registered_1656DD268;
}

