#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/index_bits.h"
#include <stddef.h>

namespace
{
struct Collectable
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Collectable*);
        void (*Mark)(Collectable*, Collectable**);
        void (*Finalize)(Collectable*);
    }* methods;
    u32 refs;
    byte reserved[0x1c];
    Collectable* next;
    Collectable* previous;
};

struct Object
{
    int type;
    unsigned reserved;
    Collectable* ref;
};

struct RootGroup { Object values[7]; };
struct Reference { Object value; byte reserved[16]; };
struct SharedState
{
    byte first[0x4028];
    Object registry;
    byte pad4038[0x18];
    u32 count;
    Reference* references;
    byte pad4060[0x18];
    Object constants;
    byte pad4088[0x18];
    Object globals[2];
    byte pad40c0[0x18];
    Object handlers;
    RootGroup defaults;
    Object current;
    byte pad4168[8];
    RootGroup* groups;
    u32 groupCount;
    byte pad417c[0x44];
    Object hooks[3];
    byte pad41f0[0x50];
    Object environment;
    byte pad4250[0x28];
    Object delegates;
    Collectable* objects;
    Collectable* marked;
    byte pad4298[8];
    Collectable* root;
    Object types[13];
};
static_assert(offsetof(SharedState, root) == 0x42a0, "Root VM offset");
static_assert(offsetof(Collectable, next) == 0x28, "Collectable chain offset");
extern "C" void MarkObject_140B333B0(Object*, Collectable**);

static DECOMP_NOINLINE void MarkGroup_140B30000(SharedState*, RootGroup* group, Collectable** chain)
{
    MarkObject_140B333B0(&group->values[0], chain);
    MarkObject_140B333B0(&group->values[1], chain);
    MarkObject_140B333B0(&group->values[2], chain);
    MarkObject_140B333B0(&group->values[3], chain);
    MarkObject_140B333B0(&group->values[4], chain);
    MarkObject_140B333B0(&group->values[5], chain);
    MarkObject_140B333B0(&group->values[6], chain);
}

static FORCEINLINE void Mark(Object* value, Collectable** chain)
{
    const int type = PointerOps::ThroughSimd(value)->type;
    if (type <= 0x8100000)
    {
        if (type == 0x8100000)
            goto mark;
        if (type <= 0x8001000)
        {
            if (type != 0x8001000 && type != 0x8000040 && type != 0x8000100 && type != 0x8000200)
                return;
        }
        else if (IndexOps::ThroughSimd(type) != 0x8002000 && type != 0x8004000)
            return;
    }
    else
    {
        switch (type)
        {
        case 0x8200000:
        case 0xa000020:
        case 0xa000080:
        case 0xa008000:
        case 0xa400000:
            break;
        default:
            return;
        }
    }
mark:
    value->ref->methods->Mark(value->ref, chain);
}
}

// @decomp va=0x140b334a0 symbol=SQ_Collect_140B334A0 status=cleaned name=SQSharedState::CollectGarbage subsys=particles
extern "C" DECOMP_NOINLINE int SQ_Collect_140B334A0(SharedState* self)
{
    struct MarkRoots { Collectable** chain; } roots = { &self->marked };
    self->marked = nullptr;
    self->root->methods->Mark(self->root, roots.chain);
    Reference* entry = self->references;
    for (u32 i = 0; i < self->count; ++entry, ++i)
        if (entry->value.type != 0x01000001)
            MarkObject_140B333B0(&entry->value, roots.chain);
    MarkObject_140B333B0(&self->constants, roots.chain);
    MarkGroup_140B30000(self, &self->defaults, roots.chain);
    for (u32 i = 0; i < self->groupCount; ++i)
    {
        auto group = &self->groups[i];
        Mark(&group->values[0], roots.chain);
        Mark(&group->values[1], roots.chain);
        Mark(&group->values[2], roots.chain);
        Mark(&group->values[3], roots.chain);
        Mark(&group->values[4], roots.chain);
        Mark(&group->values[5], roots.chain);
        Mark(&group->values[6], roots.chain);
    }
    Mark(&self->current, roots.chain);
    Mark(&self->registry, roots.chain);
    Mark(&self->globals[0], roots.chain);
    Mark(&self->globals[1], roots.chain);
    Mark(&self->environment, roots.chain);
    Mark(&self->types[0], roots.chain);
    Mark(&self->types[1], roots.chain);
    Mark(&self->types[2], roots.chain);
    Mark(&self->types[3], roots.chain);
    Mark(&self->types[4], roots.chain);
    Mark(&self->types[5], roots.chain);
    Mark(&self->types[6], roots.chain);
    Mark(&self->types[8], roots.chain);
    Mark(&self->types[7], roots.chain);
    Mark(&self->types[9], roots.chain);
    Mark(&self->types[10], roots.chain);
    Mark(&self->types[11], roots.chain);
    Mark(&self->types[12], roots.chain);
    Mark(&self->delegates, roots.chain);
    Mark(&self->handlers, roots.chain);
    Mark(&self->hooks[0], roots.chain);
    Mark(&self->hooks[1], roots.chain);
    Mark(&self->hooks[2], roots.chain);

    int collected = 0;
    Collectable* object = self->objects;
    if (object)
    {
        ++object->refs;
        do
        {
            Collectable* next = object->next;
            if (next)
                ++next->refs;
            object->methods->Finalize(object);
            if (!--object->refs)
                object->methods->Release(object);
            ++collected;
            object = next;
        } while (object);
    }

    Collectable* last = self->marked;
    if (last)
    {
        last->refs &= 0x7fffffff;
        while (last->next)
        {
            last = last->next;
            last->refs &= 0x7fffffff;
        }
        if (self->objects)
        {
            last->next = self->objects;
            self->objects->previous = last;
        }
        self->objects = self->marked;
    }
    return collected;
}
