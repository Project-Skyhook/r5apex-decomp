#include "tier0/wide_bits.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct FlagName
{
    int mask;
    const char* name;
    const char* abbreviation;
};
extern "C" FlagName g_FlagNames_141716E60[16];
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" char* Lowercase_1411C1878(char*);

static FORCEINLINE bool StartsWithFlag(const char* name, const char* prefix, s64 length)
{
    if (!length) return true;
    const uintptr_t delta = reinterpret_cast<uintptr_t>(name) - reinterpret_cast<uintptr_t>(PointerOps::ThroughSimd(prefix));
    while (length)
    {
        int character = *reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(prefix) + WideOps::ThroughCarry(delta));
        int expected = *prefix;
        --length;
        ++prefix;
        if (character != expected)
        {
            if (unsigned(character - 'a') <= 'z' - 'a')
                character -= 'a' - 'A';
            if (unsigned(expected - 'a') <= 'z' - 'a')
                expected -= 'a' - 'A';
            if (character != expected)
                return false;
        }
        if (!character)
            break;
    }
    return true;
}

static FORCEINLINE void FormatFlag(char* output, const char* name)
{
    Format_14047CBE0(output, 128, "%s %s", "findflags ", name);
    Lowercase_1411C1878(PointerOps::ThroughCarry(output));
}
}

// @decomp va=0x1402139f0 symbol=CompleteFlagNames_1402139F0 status=cleaned name=CompleteFlagNames subsys=engine_core
extern "C" DECOMP_NOINLINE int CompleteFlagNames_1402139F0(const char* command, char (*results)[128])
{
    if (int(strlen(command)) < 10)
    {
        for (int n = 0; n < 16; ++n)
            FormatFlag(results[n], g_FlagNames_141716E60[n].name);
        return 16;
    }

    const int length = int(strlen(command + 10));
    int count = 0;
    for (int n = 0; n < 16; ++n)
    {
        const char* name = g_FlagNames_141716E60[n].name;
        if (StartsWithFlag(name, command + 10, length))
        {
            FormatFlag(results[count], name);
            if (++count >= 128)
                break;
        }
    }
    return count;
}
