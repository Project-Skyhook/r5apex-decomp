#include <cassert>
// @decomp-flags /Oi- /fp:precise
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

static DECOMP_NOINLINE size_t Copy_1401F9C10(char* output, const char* name, size_t capacity)
{
    if (!capacity)
        return 0;
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == capacity)
        {
            output[--i] = 0;
            if (!i)
                return 0;
            char* last = output + i - 1;
            u32 continuation = 0;
            while (continuation < i - 1 && (static_cast<u8>(last[-static_cast<ptrdiff_t>(continuation)]) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
            {
                *lead = 0;
                i -= continuation;
            }
            break;
        }
    }
    return i;
}

#pragma intrinsic(strcmp)
namespace
{
struct SoundParam
{
    char name[32];
    float value;
    bool changed, locked;
};
extern "C" SoundParam g_SoundParams_1655B9BD4[32];
extern "C" u32 g_NumParams_1655BA0D4;
}

// @decomp va=0x14095b8d0 symbol=SetSoundParameter_14095B8D0 status=cleaned name=SetSoundParameter subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetSoundParameter_14095B8D0(const char* name, float value)
{
    SoundParam* entry = g_SoundParams_1655B9BD4;
    u32 i = 0;
    for (; i != g_NumParams_1655BA0D4; ++i, entry = &g_SoundParams_1655B9BD4[i])
    {
        if (!strcmp(entry->name, name))
            goto found;
    }
    {
        assert(i < 32);
        ++g_NumParams_1655BA0D4;
        Copy_1401F9C10(entry->name, name, sizeof(entry->name));
        entry->value = 0.0f;
        entry->changed = true;
    }
found:
    if (!entry->locked && entry->value != value)
    {
        entry->value = value;
        entry->changed = true;
    }
}
