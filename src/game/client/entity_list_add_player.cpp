#include "tier0/platform.h"
namespace {
struct Entities {
    int* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct EntityList {
    byte pad[0x10];
    Entities entries;
    bool filtered;
};
struct Entity {
    struct Methods {
        void* pad[0x4b8/8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x38-8];
    int id;
    byte gap[0x3a92-0x3c];
    bool active;
};
extern "C" int g_Count_141807EDC;
extern "C" byte g_Flag_141807EC8;
extern "C" void Grow_1401E9C50(Entities*, s64);

static FORCEINLINE int Find(const Entities& list, int id)
{
    int n = list.count;
    for (int i = 0; i < n; ++i)
        if (list.data[i] == id)
            return i;
    return -1;
}
static FORCEINLINE void Append(Entities& list, int id)
{
    int index = list.count;
    s64 grow = s64(index + 1) - list.capacity;
    if (grow > 0)
        Grow_1401E9C50(&list, grow);
    ++list.count;
    list.data[index] = id;
}
}

// @decomp va=0x1406bdce0 symbol=EntityListAddPlayer_1406BDCE0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void EntityListAddPlayer_1406BDCE0(EntityList* self, Entity* ent)
{
    if (!ent)
        return;
    int id = ent->id;
    if (self->filtered && (g_Count_141807EDC > 0 || g_Flag_141807EC8))
        return;
    Entities& list = self->entries;
    if (Find(list, id) == -1 && ent->methods->IsPlayer(ent) && ent->active)
        Append(list, id);
}
