#include "tier0/platform.h"
#include <cstring>

namespace
{
struct EngineString
{
    union
    {
        char local[16];
        char* ptr;
    };
    size_t length;
    size_t capacity;
};
struct ParsedRange
{
    u32 first;
    u32 last;
    EngineString name;
    EngineString description;
};
extern "C"
{
    extern char g_ParseBuffer_16A3039F0[];
    u32 ParseUnsigned_1411ADE6C(const char*, char**, int);
    int LowerCase_1411BC5AC(int);
    EngineString* EngineString_Assign(EngineString*, const char*, size_t);
}
}

// @decomp va=0x140b277b0 symbol=ParseRangeString_140B277B0 status=cleaned name=ParseRangeString subsys=particles
extern "C" DECOMP_NOINLINE bool ParseRangeString_140B277B0(char* end, const char* str, ParsedRange* out)
{
    end = nullptr;
    u32 value = ParseUnsigned_1411ADE6C(str, &end, 16);
    out->first = value;
    out->last = value;
    if (end == str || *end != ':')
        return false;
    ++end;
    char* dst = g_ParseBuffer_16A3039F0;
    while (*end != '\n' && *end && *end != ':')
    {
        *dst++ = static_cast<char>(LowerCase_1411BC5AC(*end));
        ++end;
    }
    dst[0] = dst[1] = 0;
    EngineString_Assign(&out->name, g_ParseBuffer_16A3039F0, strlen(g_ParseBuffer_16A3039F0));
    if (*end == ':')
    {
        ++end;
        dst = g_ParseBuffer_16A3039F0;
        while (*end != '\n' && *end)
            *dst++ = *end++;
        dst[0] = dst[1] = 0;
        EngineString_Assign(&out->description, g_ParseBuffer_16A3039F0, strlen(g_ParseBuffer_16A3039F0));
    }
    return true;
}
