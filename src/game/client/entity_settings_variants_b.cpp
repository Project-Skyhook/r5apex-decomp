// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace
{
struct Entity;
struct Methods
{
    void* reserved[22];
    int (*compareMode)(Entity*);
    void* slots[179 - 23];
    bool (*check)(Entity*);
};
struct Entity
{
    Methods* methods;
    u8 reserved[0x1a34 - sizeof(void*)];
    s32 settingsIndex;
};
struct Settings
{
    u8 reserved[0xa34];
    float threshold;
    float padding;
    float alternate;
    u8 pad[0xf8c - 0xa40];
    s32 type;
    u8 tail[0x1ac8 - 0xf90];
};
static_assert(sizeof(Settings) == 0x1ac8, "Settings stride");
}
extern "C" Settings* Settings_16570C5C0;

// @decomp va=0x1407be620 symbol=Client_CheckSettingsType_1407BE620 status=cleaned name=sub_1407be620 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_CheckSettingsType_1407BE620(Entity* self)
{
    if (!self->methods->check(self))
        return false;
    return static_cast<u32>(Settings_16570C5C0[self->settingsIndex].type - 9) <= 1u;
}

// @decomp va=0x1407be970 symbol=Client_GetThreshold_1407BE970 status=cleaned name=sub_1407be970 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_GetThreshold_1407BE970(const Entity* self, Entity* other)
{
    const Settings* settings = &Settings_16570C5C0[self->settingsIndex];
    if (other->methods->compareMode(other) == 1)
        return static_cast<s32>(settings->alternate);
    return static_cast<s32>(settings->threshold);
}
