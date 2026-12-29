#include "tier0/platform.h"
#include <algorithm>

namespace ClientSort
{
struct Item { u64 value; };
struct GreaterKey
{
    bool operator()(Item a, Item b) const { return a.value > b.value; }
};
}
using namespace ClientSort;
extern template void std::_Sort_unchecked(Item*, Item*, ptrdiff_t, GreaterKey);

namespace
{
struct Model { byte pad[40]; bool active; };
struct Models;
struct ModelMethods { void* pad[36]; u16 (*Index)(Models*, const char*); };
struct Models { ModelMethods* methods; };
struct Cache;
struct CacheMethods { void* pad[18]; Model* (*Get)(Cache*, u16); };
struct Cache { CacheMethods* methods; };
struct Renderable;
struct RenderMethods { void* pad[98]; u32 (*Flags)(Renderable*, int); };
struct Renderable { RenderMethods* methods; };
struct Entity;
struct EntityMethods { void* pad[6]; Renderable* (*GetRenderable)(Entity*); };
struct Entity { EntityMethods* methods; };
struct Object;
struct ObjectMethods
{
    void* pad;
    Entity* (*GetEntity)(Object*);
    const float* (*Position)(Object*);
    void* pad2[8];
    const char* (*Name)(Object*);
};
struct Object { ObjectMethods* methods; };
struct List { byte pad[0x10040]; byte view[0x68]; u32 count; u32 reserved; Item items[1]; };
struct Context { byte pad[16]; List* list; byte reserved[0x8000]; Object* objects[4096]; u16 indices[1]; };
extern "C" Models* g_Models_14D413E20;
extern "C" Cache* g_ModelCache_14D40B328;
extern "C" void UpdateList_1405B3E70(List*);
extern "C" int SelectLOD_1407290D0(void*, const float*, Model*, bool);

static FORCEINLINE Model* Lookup(Object* obj)
{
    const char* name = obj->methods->Name(obj);
    if (!name)
        return nullptr;
    u16 index = g_Models_14D413E20->methods->Index(g_Models_14D413E20, name);
    if (index == 0xffff)
        return nullptr;
    return g_ModelCache_14D40B328->methods->Get(g_ModelCache_14D40B328, index);
}
}

// @decomp va=0x1405b40a0 symbol=FilterModels_1405B40A0 status=cleaned name=FilterModels subsys=physics
extern "C" DECOMP_NOINLINE void FilterModels_1405B40A0(Context* self)
{
    List* list = self->list;
    UpdateList_1405B3E70(list);
    u32 count = list->count;
    if (!count)
        return;

    u16* indices = self->indices;
    Object** objects = self->objects;
    u32 removed = 0;
    Item* items = list->items;
    for (u32 i = 0; i < count; ++i)
    {
        u32 key = u32(items[i].value);
        if ((key & 0x30000000) != 0x30000000)
            continue;
        Object* obj = objects[indices[u32(items[i].value) & 0xfffff]];
        Model* model = Lookup(obj);
        if (!model || !model->active)
            continue;
        model = Lookup(obj);
        int lod = model ? SelectLOD_1407290D0(list->view, obj->methods->Position(obj), model, false) : 0;
        Entity* entity = obj->methods->GetEntity(obj);
        Renderable* renderable = entity->methods->GetRenderable(entity);
        if (!(renderable->methods->Flags(renderable, lod) & 2))
        {
            items[i].value = 0;
            ++removed;
        }
    }
    GreaterKey compare;
    std::sort(items, items + count, compare);
    list->count -= removed;
}
