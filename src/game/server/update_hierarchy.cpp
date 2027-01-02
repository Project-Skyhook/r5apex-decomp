#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace EntityHierarchy
{
struct Entity;
struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    FORCEINLINE Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        int index = int(value & 65535);
        const Entry& entry = g_Entries_14241F1A8[index];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Entity
{
    struct Methods { void* reserved[0x6f8 / 8]; void (*Changed)(Entity*, unsigned*); }* methods;
    Handle handle;
    char pad[0xe8 - 12];
    int local, inherited, total;
    char gap[0x234 - 0xf4];
    unsigned flags;
    char reserved[0x310 - 0x238];
    Handle parent, child, next;
};
static FORCEINLINE void Set(unsigned* flags, unsigned value)
{
    if (*flags != value)
    {
        auto* self = reinterpret_cast<Entity*>(reinterpret_cast<uintp>(flags) - offsetof(Entity, flags));
        self->methods->Changed(self, flags);
        *flags = value;
    }
}

extern "C" void Notify_140D646B0(Entity*);
extern "C" void Queue_140D649B0(Entity*);
}
using namespace EntityHierarchy;

// @decomp va=0x140d64860 symbol=UpdateHierarchy_140D64860 status=cleaned name=UpdateHierarchy subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateHierarchy_140D64860(Entity* self)
{
    if (self->flags & 0x20000000)
    {
        int total = self->local > self->inherited ? self->local : self->inherited;

        Entity* child = self->child.Get();
        while (child)
        {
            UpdateHierarchy_140D64860(child);
            total = child->total > total ? child->total : total;
            if (child->next.value == ~0u)
                break;
            child = PointerOps::ThroughCarry(child->next.Get());
        }
        Set(&self->flags, self->flags & ~0x20000000);
        if (total != self->total)
        {
            self->total = total;
            Notify_140D646B0(self);
            if (Entity* parent = self->parent.Get())
                Queue_140D649B0(parent);
        }
    }
}
