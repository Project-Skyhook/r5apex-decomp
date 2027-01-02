// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct SequenceHeader { byte reserved[0xc0]; int count; };
struct VirtualSequence { byte reserved[8]; SequenceHeader* header; byte rest[8]; };
struct Group { byte reserved[8]; VirtualSequence* sequences; byte rest[16]; int count; };
struct Studio { byte reserved[8]; SequenceHeader* header; Group* group; };
struct Renderable
{
    struct Methods
    {
        void* slots[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};
struct Entity
{
    byte reserved[16];
    Renderable renderable;
    byte rest[0x10e0 - 24];
    Studio* studio;
};
extern "C" void AttachInstance_1407CA870(Entity*);
extern "C" float ComputeSequenceRate_1407C88D0(Entity*, Studio*, int);
static FORCEINLINE Studio* GetStudio(Entity* self)
{
    if (!self->studio && self->renderable.methods->GetModel(&self->renderable))
        AttachInstance_1407CA870(self);
    return self->studio;
}
}

// @decomp va=0x1407c8930 symbol=AnimationSequenceRate_1407C8930 status=cleaned name=AnimationSequenceRate subsys=animation
extern "C" DECOMP_NOINLINE float AnimationSequenceRate_1407C8930(Entity* self, int index)
{
    Studio* studio = GetStudio(self);
    if (studio)
    {
        Studio* lookup = GetStudio(self);
        if (lookup && index >= 0)
        {
            bool valid;
            if (!lookup->group)
                valid = index < lookup->header->count;
            else if (index < lookup->group->count)
                valid = lookup->group->sequences[index].header != nullptr;
            else
                return 0.0f;
            if (valid)
                return ComputeSequenceRate_1407C88D0(self, studio, index);
        }
    }
    return 0.0f;
}
