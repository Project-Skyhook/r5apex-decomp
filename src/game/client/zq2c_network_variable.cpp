// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct NetworkVariable
{
    u64 key;
    int category;
    byte reserved[0x2c];
};

extern "C" NetworkVariable g_NetworkVariables_1685A01A0[250];
extern "C" const char* const g_NetworkVariableCategories_14131A440[];
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1408894e0 symbol=FindNetworkVariable_1408894E0 status=cleaned name=FindNetworkVariable subsys=client_entities
extern "C" DECOMP_NOINLINE int FindNetworkVariable_1408894E0(const char* name, u64 key, int category, int alternateCategory, bool* primary)
{
    auto* entry = &g_NetworkVariables_1685A01A0[key % 250];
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
            entry = &g_NetworkVariables_1685A01A0[++probe % 250];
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
        const char* const* categories = g_NetworkVariableCategories_14131A440;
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
    return static_cast<int>(entry - g_NetworkVariables_1685A01A0);
}
