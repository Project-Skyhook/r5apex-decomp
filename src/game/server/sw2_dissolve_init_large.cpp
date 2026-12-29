// Server init server entity.
// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityDissolveInit
{
struct Entity
{
    void* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    float values[7];
    int first, second, third;
    byte reserved[8];
    float origin[3];
    int magnitude;
};
extern void Finish_140D35C90(Entity*);
extern void Construct_140CE3770(Entity*, int);
extern byte methods_141521878[];
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, const T& value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityDissolveInit;

// @decomp va=0x140d35aa0 symbol=InitServerEntity_140D35AA0 status=cleaned name=InitServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* InitServerEntity_140D35AA0(Entity* entity)
{
    Construct_140CE3770(entity, 0);
    entity->methods = methods_141521878;
    for (int i = 0; i < 7; ++i)
        entity->values[i] = 0;
    entity->origin[0] = entity->origin[1] = entity->origin[2] = 0;
    Set(entity, entity->values[0], 0.0f);
    Set(entity, entity->magnitude, 250);
    Set(entity, entity->third, 0);
    Set(entity, entity->second, entity->third);
    Set(entity, entity->first, entity->second);
    Finish_140D35C90(entity);
    return entity;
}
