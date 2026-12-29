#include <intrin.h>
namespace LinkedTarget
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        unsigned serial = value >> 16;
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == serial ? entry.entity : nullptr;
    }
};
struct Entity
{
    struct Methods { void* pad[93]; bool (*CanLink)(Entity*); };
    Methods* methods;
    unsigned handle;
    char pad[0x58 - 0xc];
    short index;
    char gap[0xec0 - 0x5a];
    Handle owner;
    char gap2[0x6124 - 0xec4];
    Handle target;
    void Set(Handle& field, Entity* entity)
    {
        if (field.Get() != entity)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            if (entity)
                field.value = entity->handle;
            else
                field.value = ~0u;
        }
    }
};
}
using namespace LinkedTarget;

// @decomp va=0x140dd7410 symbol=LinkPlayerTarget status=cleaned name=LinkPlayerTarget subsys=server_and_world
extern "C" void LinkPlayerTarget(Entity* self, Entity* target)
{
    Entity* old = self->target.Get();
    if (old && old->methods->CanLink(old))
        old->Set(old->owner, nullptr);
    self->Set(self->target, target);
    if (target && target->methods->CanLink(target))
    {
        auto address = _mm_cvtsi64_si128(reinterpret_cast<size_t>(target));
        Entity* linked = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(address));
        target->Set(linked->owner, self);
    }
}
