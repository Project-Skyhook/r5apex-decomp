// Server entity capabilities and parent inheritance.
namespace ServerObjectCaps
{
struct Entity
{
    void** methods;
    char pad[0xde - 8];
    short model;
    char pad2[0x310 - 0xe0];
    unsigned parent;
    char pad3[0x5b4 - 0x314];
    unsigned flags;
    char gap[0x624 - 0x5b8];
    int toggle;
};
struct Models { void** methods; };
struct Entry { Entity* entity; unsigned serial; char pad[36]; };
extern "C" bool Check_140BEEF90(Entity*, float, float);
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
using namespace ServerObjectCaps;

// @decomp va=0x140cf87f0 symbol=ObjectCaps_140CF87F0 status=cleaned name=ObjectCaps_CF87F0 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140CF87F0(Entity* self)
{
    return ObjectCaps(self);
}

// @decomp va=0x140d2abe0 symbol=ObjectCaps_140D2ABE0 status=cleaned name=ObjectCaps_D2ABE0 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D2ABE0(Entity* self)
{
    return (ObjectCaps(self) & ~0x80u) | 0x80000001u;
}

// @decomp va=0x140d8d630 symbol=ObjectCaps_140D8D630 status=cleaned name=ObjectCaps_D8D630 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D8D630(Entity* self)
{
    unsigned caps = ObjectCaps(self) | 0x40000000u;
    if (Check_140BEEF90(self, 35.0f, 128.0f))
        caps |= 1;
    return caps;
}

// @decomp va=0x140d8b650 symbol=ObjectCaps_140D8B650 status=cleaned name=ObjectCaps_D8B650 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D8B650(Entity* self)
{
    unsigned caps = ObjectCaps(self) | 0x40000000u;
    if ((static_cast<unsigned char>(self->flags >> 13) & 1) && Check_140BEEF90(self, 35.0f, 128.0f))
        caps |= 1;
    return caps;
}
