// Source Engine vscript (codecs/miles): Miles_RemoveEntityPairs implementation.
#include <string.h>

namespace
{
struct EntityEntry
{
    void* entity;
    unsigned serial;
    char pad[36];
};

struct Pair
{
    unsigned first, second;
    char data[8];
};

extern "C" Pair g_ScriptPairs[];
extern "C" __int64 g_ScriptPairCount;
extern "C" EntityEntry g_EntityEntries[];

inline void* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    {
        const auto& entry = g_EntityEntries[handle & 0xffff];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}
}

// @decomp va=0x141045910 symbol=Miles_RemoveEntityPairs_141045910 status=cleaned name=Miles_RemoveEntityPairs subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_RemoveEntityPairs_141045910(void* first, void* second)
{
    for (int i = int(g_ScriptPairCount) - 1; i >= 0; --i)
    {
        Pair& pair = g_ScriptPairs[i];
        void* entity = Resolve(pair.first);
        if (entity && entity == first && (!second || Resolve(pair.second) == second))
        {
            __int64 remaining = g_ScriptPairCount - i - 1;
            if (remaining > 0)
                memmove(&g_ScriptPairs[i], &g_ScriptPairs[i] + 1, remaining * sizeof(Pair));
            --g_ScriptPairCount;
        }
    }
}
