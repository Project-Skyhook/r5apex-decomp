// Server weapon entity ObjectCaps override and parent capability inheritance.
#include "tier0/platform.h"

namespace ServerWeaponObjectCaps
{
struct Entity
{
    void** methods;
    u8 pad[0xde - 8];
    s16 model;
    u8 pad2[0x310 - 0xe0];
    u32 parent;
    u8 pad3[0x5b4 - 0x314];
    u32 flags;
    u8 gap[0x624 - 0x5b8];
    int toggle;
    u8 gap2[0x11f0 - 0x628];
    u32 owner;
};
struct Models { void** methods; };
struct Entry { Entity* entity; u32 serial; u8 pad[36]; };
extern "C" Models* models_14D4EC360;
extern "C" Entry entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = entries_14241F1A8[(u16)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static FORCEINLINE u32 ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(Models*, int);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = u32 (*)(Entity*);

    int modelIndex = self->model;
    u32 caps = 0;
    if (self->toggle)
        caps |= 1;
    void* model = reinterpret_cast<GetModel>(models_14D4EC360->methods[1])(models_14D4EC360, modelIndex);
    bool brush = model && reinterpret_cast<ModelType>(models_14D4EC360->methods[12])(models_14D4EC360, model) == 1;
    if (!brush)
        caps |= 0x80;

    Entity* parent = Resolve(self->parent);
    if (parent && !reinterpret_cast<Check>(self->methods[93])(self))
    {
        u32 inherited = reinterpret_cast<GetCaps>(parent->methods[32])(parent);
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
using namespace ServerWeaponObjectCaps;

// @decomp va=0x140ffeda0 symbol=CWeaponX_ObjectCaps_140FFEDA0 status=cleaned name=CWeaponX::vfunc_32 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CWeaponX_ObjectCaps_140FFEDA0(Entity* self)
{
    u32 caps = ObjectCaps(self);
    if (!Resolve(self->owner) && !(static_cast<u8>(self->flags >> 1) & 1))
        caps |= 1;
    return caps | 0x20u;
}
