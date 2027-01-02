#include "tier0/pointer_bits.h"
#include <cassert>

extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" const char* FindSubstring_14119E548(const char*, const char*);

// @decomp va=0x14032f220 size=223 symbol=Json_GetString status=cleaned subsys=network
extern "C" DECOMP_NOINLINE bool Json_GetString(const char* json, const char* key, char* out, s32 maxLen)
{
    assert(json && key && out && maxLen > 0);
    const char* p;
    {
        char needle[64];
        Format_14047CBE0(needle, sizeof(needle), "\"%s\"", key);
        p = FindSubstring_14119E548(json, needle);
    }
    if (!p)
        return false;

    s32 written = 0;
    s32 quotes = 0;
    char ch = *p;
    const char* current = p + 1;
    for (; ch != '\0'; ch = *current++)
    {
        quotes = ch == '"' ? quotes + 1 : quotes;
        if (quotes == 3)
        {
            p = current;
            goto value;
        }
    }
    return false;

value:
    const s64 capacity = maxLen - 1;
    if (capacity > 0)
    {
        char* destination = PointerOps::ThroughCarry(out);
        do
        {
            const char c = p[written];
            if (!c)
                return false;
            if (c == '"')
                break;
            *destination = c;
            ++written;
            ++destination;
        } while (PointerOps::ThroughCarry(destination) - out < capacity);
    }
    if (written == static_cast<s32>(capacity))
        return false;
    out[written] = '\0';
    return true;
}
