#include <intrin.h>
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    byte pad[0x141c];
    float current;
    byte pad2[0x16f4 - 0x1420];
    u32 target;
    byte pad3[0x227c - 0x16f8];
    int changingIndex;
    int stableIndex;
    byte pad4[0x24a0 - 0x2284];
    float goal;
};

struct Entry
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};

struct Setting
{
    byte pad[0x6c];
    int value;
};

struct Option
{
    Setting* setting;
    byte pad[0xa0 - 8];
};

extern "C" Entry g_ClientEntities_141F33F58[];
extern "C" Setting* g_UseOverrides_141F2F868;
extern "C" Setting* g_DefaultSetting_141F2E7B8;
extern "C" Option g_Options_141F28478[];
}

// @decomp va=0x1405acf10 symbol=GetTargetSetting_1405ACF10 status=cleaned name=GetTargetSetting subsys=physics
extern "C" DECOMP_NOINLINE int GetTargetSetting_1405ACF10(Entity* self, bool useTarget)
{
    if (useTarget)
    {
        u32 handle = self->target;
        Entity* target;
        if (handle != ~0u)
        {
            Entry& entry = g_ClientEntities_141F33F58[static_cast<u16>(handle)];
            target = entry.serial == (handle >> 16) ? entry.entity : nullptr;
        }
        else
            target = nullptr;
        Setting* setting;
        if (!g_UseOverrides_141F2F868->value)
            setting = g_Options_141F28478[0].setting;
        else
        {
            // Overrides require a live target in the client entity list.
            int indexInput = target->current == target->goal ? target->stableIndex : target->changingIndex;
            unsigned indexBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(indexInput)));
            int index = static_cast<int>(indexBits);
            setting = g_Options_141F28478[index].setting;
        }
        if (setting->value >= 0)
            return setting->value;
    }
    return g_DefaultSetting_141F2E7B8->value;
}
