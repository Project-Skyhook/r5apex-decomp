// Server init server entity.
// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerEntityInit
{
struct Entity
{
    void* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    float start, end;
    void* first;
    void* second;
    float scale;
    byte mode;
    bool active, flag1, flag2, flag3;
    float minimum, maximum, offset;
    char name[0x108];
    void* owner;
};
extern void Construct_140CE3770(Entity*, int);
extern byte methods_141531568[];
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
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
using namespace ServerEntityInit;

// @decomp va=0x140d324f0 symbol=InitServerEntity_140D324F0 status=cleaned name=InitServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* InitServerEntity_140D324F0(Entity* entity)
{
    Construct_140CE3770(entity, 0);
    entity->methods = methods_141531568;
    entity->start = entity->end = 0.0f;
    entity->scale = 0.0f;
    entity->minimum = 0.0f;
    entity->maximum = 0.0f;
    entity->offset = 0.0f;
    Set(entity, entity->active, true);
    Set(entity, entity->minimum, 0.0f);
    Set(entity, entity->maximum, 1000.0f);
    Set(entity, entity->scale, 1.0f);
    Set(entity, entity->offset, 0.0f);
    Set(entity, entity->start, 0.0f);
    Set(entity, entity->end, 0.0f);
    entity->first = nullptr;
    entity->second = nullptr;
    _ReadWriteBarrier();
    short index = entity->index;
    if (index != -1)
        _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
    entity->name[0] = 0;
    entity->owner = nullptr;
    Set(entity, entity->flag1, false);
    Set(entity, entity->flag2, false);
    Set(entity, entity->flag3, false);
    return entity;
}
