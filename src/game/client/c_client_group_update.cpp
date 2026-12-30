#include "tier0/platform.h"

namespace
{
struct Value { float x, y, z, w; };
struct Source
{
    struct Methods
    {
        void* reserved[14];
        void (*Read)(Source*, Value*);
    }* methods;
};
struct Item
{
    byte reserved[0x6c];
    float scale;
    Value value;
    Source* source;
    byte reserved88[8];
    float first, second;
    byte reserved98[0x18];
};
struct Group { byte reserved[0x28]; int count; Item* items; byte reserved38[8]; };
}

// @decomp va=0x14072a580 symbol=UpdateClientGroups_14072A580 status=cleaned name=UpdateClientGroups subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientGroups_14072A580(void* self, int count, Group* groups)
{
    for (int i = 0; i < count; ++i)
    {
        Group& group = groups[i];
        if (!group.count)
            continue;
        for (int j = 0; j < group.count; ++j)
        {
            Item& item = group.items[j];
            item.source->methods->Read(item.source, &item.value);
            item.value.w = item.first;
            item.scale = item.second;
        }
    }
}
