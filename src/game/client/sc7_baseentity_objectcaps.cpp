#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    void** methods;
    char pad[0x118 - 8];
    unsigned parent;
    char pad2[0x520 - 0x11c];
    bool flag520;
    char pad3[0x8c4 - 0x521];
    int toggle;
};
struct Models { void** methods; };
struct Entry { Entity* entity; unsigned serial; char pad[20]; };
extern "C" Models* g_Global_14D413E20;
extern "C" Entry g_Global_141F33F58[];

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Global_141F33F58[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static FORCEINLINE unsigned ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(char*);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = unsigned (*)(Entity*);

    unsigned caps = 0;
    if (self->toggle)
        caps |= 1;
    void* model = (*reinterpret_cast<GetModel**>(reinterpret_cast<char*>(self) + 0x10))[11](reinterpret_cast<char*>(self) + 0x10);
    bool brush = model && reinterpret_cast<ModelType>(g_Global_14D413E20->methods[12])(g_Global_14D413E20, model) == 1;
    if (!brush)
        caps |= 0x80;
    if (self->flag520)
        caps |= 0x400;

    Entity* parent = Resolve(self->parent);
    if (parent && !reinterpret_cast<Check>(self->methods[151])(self))
    {
        unsigned inherited = reinterpret_cast<GetCaps>(parent->methods[62])(parent);
        if (!brush)
            inherited &= 0x8f;
        else
            inherited &= 0x0f;
        if (reinterpret_cast<Check>(parent->methods[151])(parent))
            inherited |= 0x80;
        caps |= inherited;
    }
    return caps;
}
}

// @decomp va=0x140623800 symbol=CBaseEntity_ObjectCaps_140623800 status=cleaned name=shared_vfunc_623800 subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned CBaseEntity_ObjectCaps_140623800(Entity* self)
{
    return ObjectCaps(self);
}
