// Server CAI_DynamicLink object capabilities query.
namespace AICaps
{
struct Entity
{
    void** methods;
    char pad[0xde - 8];
    short model;
    char pad2[0x310 - 0xe0];
    unsigned parent;
    char pad3[0x624 - 0x314];
    int toggle;
    char pad4[0xb3b - 0x628];
    bool disabled;
};
struct Models { void** methods; };
struct Entry { Entity* entity; unsigned serial; char pad[36]; };
extern Models* models_14D4EC360;
extern Entry entries_14241F1A8[];

static __forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = entries_14241F1A8[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static __forceinline unsigned ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(Models*, int);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = unsigned (*)(Entity*);

    int modelIndex = self->model;
    unsigned caps = 0;
    if (self->toggle)
        caps |= 1;
    void* model = reinterpret_cast<GetModel>(models_14D4EC360->methods[1])(models_14D4EC360, modelIndex);
    bool brush = model && reinterpret_cast<ModelType>(models_14D4EC360->methods[12])(models_14D4EC360, model) == 1;
    if (!brush)
        caps |= 0x80;

    Entity* parent = Resolve(self->parent);
    if (parent && !reinterpret_cast<Check>(self->methods[93])(self))
    {
        unsigned inherited = reinterpret_cast<GetCaps>(parent->methods[32])(parent);
        if (!brush)
            inherited &= 0x8f;
        else
            inherited &= 0x0f;
        if (reinterpret_cast<Check>(parent->methods[93])(parent))
            inherited |= 0x80;
        caps |= inherited;
    }
    return caps;
}
}
using namespace AICaps;

// @decomp va=0x140efaac0 symbol=AI_DynamicLinkObjectCaps_140EFAAC0 status=cleaned name=CAI_DynamicLink::DynamicLinkObjectCaps subsys=ai_and_nav
extern "C" __declspec(noinline) unsigned AI_DynamicLinkObjectCaps_140EFAAC0(Entity* self)
{
    int caps = ObjectCaps(self) & ~0x80u;
    if (self->disabled)
        caps |= 0x80000000u;
    return caps;
}
