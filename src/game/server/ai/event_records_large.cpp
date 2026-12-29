// Server AI event record purge and target query helpers.
#include "tier0/platform.h"
#include <string.h>

namespace AIRecords
{
struct Entity;
extern void Update_140D00790(Entity*);
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = entries_14241F1A8[index()];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
};
struct Event
{
    unsigned type;
    Handle entity;
    byte pad[16];
    float expiration;
    byte pad2[8];
};
struct Events
{
    Event* records;
    byte pad[16];
    int count;
};
struct Globals { byte pad[16]; float time; };
extern Globals* globals_14D4EC368;
struct Entity
{
    void** methods;
    byte pad[0x6740 - 8];
    Handle target;
};
}
using namespace AIRecords;

// @decomp va=0x140e810d0 symbol=AI_PurgeEvents_140E810D0 status=cleaned name=AI_PurgeEvents subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_PurgeEvents_140E810D0(Events* self)
{
    for (int i = self->count - 1; i >= 0; --i)
    {
        const Event& e = self->records[i];
        if (e.expiration < globals_14D4EC368->time ||
            ((e.type == 1 || e.type == 2) && !e.entity.get()))
        {
            s64 tail = self->count - i - 1;
            if (tail > 0)
                memmove(self->records + i, self->records + (i + 1), tail * sizeof(Event));
            --self->count;
        }
    }
}

// @decomp va=0x140e82e60 symbol=AI_GetTarget_140E82E60 status=cleaned name=AI_GetTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Entity* AI_GetTarget_140E82E60(Entity* self)
{
    if (self->target.get())
    {
        Entity* target = self->target.get();
        using Invalid = bool (*)(Entity*);
        if (!reinterpret_cast<Invalid>(target->methods[70])(target))
            return self->target.get();
    }
    return nullptr;
}
