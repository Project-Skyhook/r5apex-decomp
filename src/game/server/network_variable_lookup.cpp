// @decomp-flags /d2SSAOptimizer-
// Server network variable lookup by hash key and category validation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct NetworkVariable
{
    u64 key;
    int category;
    u8 reserved[0x14];
};
static_assert(sizeof(NetworkVariable) == 0x20, "NetworkVariable size");

extern "C" NetworkVariable g_NetworkVariables_169509820[250];
extern "C" const char* const g_NetworkVariableCategories_14131B428[];
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE u64 ProbeIndex(u64 value)
{
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(value));
}
}

// @decomp va=0x140c18a70 size=390 symbol=FindNetworkVariable_140C18A70 status=cleaned name=FindNetworkVariable subsys=server_and_world
extern "C" DECOMP_NOINLINE int FindNetworkVariable_140C18A70(const char* name, u64 key, int category, int alternateCategory, bool* primary)
{
    auto* entry = &g_NetworkVariables_169509820[key % 250];
    if (entry->key != key)
    {
        u64 probe = key;
        do
        {
            if (!entry->key)
            {
                Warning_1408DDB70("Network var \"%s\" was not registered", name);
                return -1;
            }
            ++probe;
            entry = &g_NetworkVariables_169509820[ProbeIndex(probe) % 250];
        } while (entry->key != key);
    }

    const s64 actual = entry->category;
    if (int(actual) == category || category == -1)
    {
        if (primary)
            *primary = true;
    }
    else if (int(actual) == alternateCategory)
    {
        if (primary)
            *primary = false;
    }
    else
    {
        s64 offset = s64(category) << 3;
        const char* const* categories = g_NetworkVariableCategories_14131B428;
        if (alternateCategory < 0)
        {
            Warning_1408DDB70("Network var \"%s\" was registered for network var category \"%s\", and this function may only get variables in category \"%s\"",
                name, categories[actual], *reinterpret_cast<const char* const*>(offset + u64(categories)));
            return -1;
        }
        Warning_1408DDB70("Network var \"%s\" was registered for network var category \"%s\" and this function may only get variables in category \"%s\" or \"%s\"",
            name, categories[actual], *reinterpret_cast<const char* const*>(offset + u64(categories)), categories[alternateCategory]);
        return -1;
    }
    return static_cast<int>(entry - g_NetworkVariables_169509820);
}
