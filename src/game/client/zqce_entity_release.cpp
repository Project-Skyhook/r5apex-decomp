#include "tier0/platform.h"

namespace
{
struct Entity;
struct EntityList
{
    Entity** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(Entity* entity)
    {
        int i = 0;
        if (i >= count)
            return -1;
        Entity** current = entries;
        for (; i < count; ++i, ++current)
            if (*current == entity)
                return i;
        return -1;
    }
};
extern "C" EntityList g_Entities_16447CB48;
extern "C" EntityList g_Entities_16447CA40;
extern "C" void ReleaseBase_1406179B0(byte*);
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1406c8810 symbol=ReleaseEntity_1406c8810 status=cleaned name=sub_1406c8810 subsys=client_entities
extern "C" void ReleaseEntity_1406c8810(byte* networkable)
{
    auto self = reinterpret_cast<Entity*>(networkable - 0x18);
    auto& entities = g_Entities_16447CB48;
    int index = entities.Find(self);
    if (index != -1)
    {
        s64 remaining = entities.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&entities.entries[index], &entities.entries[index + 1], remaining * sizeof(Entity*));
        --entities.count;
    }
    ReleaseBase_1406179B0(networkable);
}

// @decomp va=0x1406da710 symbol=ReleaseEntity_1406da710 status=cleaned name=sub_1406da710 subsys=client_entities
extern "C" void ReleaseEntity_1406da710(byte* networkable)
{
    auto self = reinterpret_cast<Entity*>(networkable - 0x18);
    auto& entities = g_Entities_16447CA40;
    int index = entities.Find(self);
    if (index != -1)
    {
        s64 remaining = entities.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&entities.entries[index], &entities.entries[index + 1], remaining * sizeof(Entity*));
        --entities.count;
    }
    ReleaseBase_1406179B0(networkable);
}
