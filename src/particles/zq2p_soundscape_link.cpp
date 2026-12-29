#include <intrin.h>
#include "tier0/platform.h"

namespace
{
extern "C" bool g_InitSpecial_14172077A;
extern "C" byte g_Special_1694FE670[256];

extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" const char* ReadToken_140BBFA30(const char*, char*);

static FORCEINLINE const char* Scan(const char* data, char (&token)[2048], byte* special)
{
    s64 length = 0;
    unsigned length32 = 0;
    token[0] = 0;
    if (g_InitSpecial_14172077A)
    {
        g_InitSpecial_14172077A = false;
        Clear_14119FFD0(special, 0, 256);
        auto* delimiters = "{}()'";
        signed char ch = '{';
        do
        {
            special[ch] = 1;
            ch = *++delimiters;
        } while (ch);
    }
    byte ch;
    do
    {
        while ((ch = static_cast<byte>(*data)) <= ' ')
        {
            if (!ch)
                return nullptr;
            ++data;
        }
        if (ch != '/' || data[1] != '/')
            break;
        while (*data && *data != '\n')
            ++data;
    } while (true);
    if (ch == '"')
    {
        ++data;
        do
        {
            ch = *data++;
            if (ch == '"' || !ch)
            {
                token[length] = 0;
                return data;
            }
            token[length++] = ch;
            ++length32;
        } while (length < 2048);
        length32 = _mm_cvtsi128_si32(_mm_cvtsi32_si128(length32)) - 1;
        length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(length));
        token[--length] = 0;

    }
    if (special[ch])
    {
        token[length] = ch;
        token[length + 1] = 0;
        return data + 1;
    }
    do
    {
        ++data;
        s64 previous = length;
        unsigned previous32 = length32;
        token[length++] = ch;
        ++length32;
        ch = static_cast<byte>(*data);
        if (special[ch])
            break;
        if (length >= 2048)
        {
            length32 = previous32;
            token[previous] = 0;
            length = previous;
        }
    } while (ch > ' ');
    token[length] = 0;
    return data;
}
}

// @decomp va=0x140bbf590 symbol=ContainsSoundscapeLink_140BBF590 status=cleaned name=ContainsSoundscapeLink subsys=particles
extern "C" DECOMP_NOINLINE bool ContainsSoundscapeLink_140BBF590(const char* data)
{
    while (data)
    {
        char token[2048];
        data = Scan(data, token, g_Special_1694FE670);
        if (token[0] == '}')
            return false;
        if (!Compare_1411C3A50(token, "link_to_guid_0"))
            return true;
        token[0] = 0;
        if (data)
            data = ReadToken_140BBFA30(data, token);
    }
    return false;
}

// @decomp va=0x140bbf750 symbol=CountSoundscapeKeys_140BBF750 status=cleaned name=CountSoundscapeKeys subsys=particles
extern "C" DECOMP_NOINLINE int CountSoundscapeKeys_140BBF750(const char* data)
{
    int count = 0;
    while (data)
    {
        char token[2048];
        data = Scan(data, token, g_Special_1694FE670);
        if (token[0] == '}')
            break;
        ++count;
        if (!data)
            break;
        data = ReadToken_140BBFA30(data, token);
    }
    return count;
}
