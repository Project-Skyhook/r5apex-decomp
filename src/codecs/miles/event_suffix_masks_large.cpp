// Source Engine codecs/miles audio runtime: builds sound event suffix bitmasks.
#include "tier0/platform.h"


namespace
{
struct Entry
{
    u32 next;
    u64 hash;
    u64 reserved;
    u64 mask;
    u64 data[2];
};

extern "C" Entry* Events_14D4E4AE8;
extern "C" u64 Count_14D4DF258;
extern "C" u64 SuffixCount_14D4DF248;
extern "C" char Suffixes_14D4DF2E8[][64];
extern "C" u32 Heads_14D4E0AE8[4096];
extern "C" bool Flag_1655B9609;
extern "C" void* Interface_14D415040;

static FORCEINLINE bool HasHash(u64 hash)
{
    Entry* current = &Events_14D4E4AE8[Heads_14D4E0AE8[hash & 4095]];
    while (current->hash != hash)
    {
        if (!current->next)
            return false;
        current = &Events_14D4E4AE8[current->next];
    }
    return true;
}
}

// @decomp va=0x1409af9c0 symbol=Miles_BuildEventSuffixMasks_1409AF9C0 status=cleaned name=CSOM_BuildEventSuffixMasks subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_BuildEventSuffixMasks_1409AF9C0()
{
    for (u64 i = 1; i != Count_14D4DF258; ++i)
    {
        if ((i & 127) == 1 && !Flag_1655B9609)
        {
            using Pump = void (*)(void*);
            (*reinterpret_cast<Pump**>(Interface_14D415040))[0x9b0 / 8](Interface_14D415040);
        }
        Entry& event = Events_14D4E4AE8[i];
        event.mask = 0;
        for (u64 j = 0; j != SuffixCount_14D4DF248; ++j)
        {
            const char* suffix = Suffixes_14D4DF2E8[j];
            u64 hash = event.hash;
            for (; *suffix; ++suffix)
            {
                char c = *suffix;
                if (c >= 'A' && c <= 'Z')
                    c += 'a' - 'A';
                else if (c == '.')
                    c = '_';
                hash = hash * 0x100000001b3ULL ^ static_cast<u8>(c);
            }
            if (!*Suffixes_14D4DF2E8[j] || HasHash(hash))
                event.mask |= 1ULL << j;
        }
    }
}
