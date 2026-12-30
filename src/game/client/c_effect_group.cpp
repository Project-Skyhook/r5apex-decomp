#include "tier0/platform.h"

#include <float.h>

namespace
{
struct Sound { byte pad[0x28]; char name[0x44]; };
struct SoundList { byte pad[0x28]; Sound* items; byte gap[0x10]; int count; };
struct Descriptor { byte pad[0x18]; SoundList* sounds; };
struct Definition { byte pad[0x10]; Descriptor* entries; };
struct Active
{
    int sound, first, second, third;
    float deadline, scale;
    bool active;
};
struct Group { Definition* def; Active* entries; u32 count; bool active; };
struct EffectSet { byte pad[0x18]; Group* groups; };
struct Entity { byte pad[0x448]; EffectSet* effects; };

extern "C" void SetEffectFlags_1407FA3A0(int, bool, bool);
extern "C" void Stop_1409A7690(Entity*, const char*);

static FORCEINLINE void StopEffect(int& handle)
{
    if (handle >= 0)
    {
        SetEffectFlags_1407FA3A0(handle, true, false);
        handle = -1;
    }
}
}

// @decomp va=0x1406ee060 symbol=StopEffectGroup_1406EE060 status=cleaned name=StopEffectGroup subsys=client_entities
extern "C" DECOMP_NOINLINE void StopEffectGroup_1406EE060(Entity* entity, int index)
{
    Group& group = entity->effects->groups[index];
    if (!group.active)
        return;
    group.active = false;
    for (u32 i = 0; i < group.count; ++i)
    {
        Active& entry = group.entries[i];
        StopEffect(entry.first);
        StopEffect(entry.second);
        if (entry.sound >= 0)
        {
            SoundList* sounds = group.def->entries[static_cast<int>(i)].sounds;
            if (entry.sound < sounds->count)
            {
                const char* name = sounds->items[entry.sound].name;
                if (name[0])
                    Stop_1409A7690(entity, name);
            }
        }
        StopEffect(entry.third);
        entry.sound = -1;
        entry.first = -1;
        entry.second = -1;
        entry.third = -1;
        entry.deadline = FLT_MAX;
        entry.scale = 1.0f;
        entry.active = false;
    }
}
