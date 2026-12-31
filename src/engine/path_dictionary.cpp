#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"

namespace
{
struct Entry
{
    const char* name;
    void* data;
};
struct Dictionary
{
    void* reserved;
    Entry* entries;
    int* indices;
    byte pad[16];
    u32 mask;
};
}

// @decomp va=0x14029f960 symbol=FindPathEntry_14029F960 status=cleaned name=FindPathEntry subsys=engine_core
extern "C" DECOMP_NOINLINE Entry* FindPathEntry_14029F960(Dictionary* table, u32* slot, const char* path)
{
    Entry* entries = table->entries;
    u32 first = 0;
    u32 mask = ~0u;
    for (u32 i = *slot; ; ++i)
    {
        i &= table->mask;
        _ReadBarrier();
        int idx = table->indices[i];
        if (idx >= 0)
        {
            Entry* entry = entries + idx;
            const auto delta = WideOps::ThroughCarry(reinterpret_cast<size_t>(entry->name) - reinterpret_cast<size_t>(path));
            const char* input = path;
            for (;;)
            {
                char ch = *reinterpret_cast<const char*>(reinterpret_cast<size_t>(input) + delta);
                char difference = *input++ ^ ch;
                if (!difference)
                {
                    if (ch)
                        continue;
                    *slot = i;
                    return entry;
                }
                if (difference == 0x20)
                {
                    if (unsigned((ch | 0x20) - 'a') < 26)
                        continue;
                }
                else if (difference == ('/' ^ '\\') && (ch == '/' || ch == '\\'))
                    continue;
                break;
            }
        }
        else
        {
            mask = IndexOps::ThroughCarry(mask) & i;
            first |= mask;
            if (idx == -1)
                break;
            mask = 0;
        }
    }
    *slot = first;
    return nullptr;
}
