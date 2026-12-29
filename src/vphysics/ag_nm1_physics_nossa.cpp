// @decomp-flags /d2SSAOptimizer-
// Physics container cleanup destructor.
#include "tier0/platform.h"

namespace AgNm1Physics
{
struct PhysChild_54d7e0
{
    void* pad0;
    PhysChild_54d7e0** items; // 0x08
};

struct PhysBaseObj_54d7e0
{
    struct Vtbl
    {
        void* pad0;
        void (*Destroy)(PhysBaseObj_54d7e0*, s32); // +0x08
    }* vtbl;
};

struct PhysContainer_54d7e0
{
    PhysBaseObj_54d7e0* obj; // 0x00
    u8 subA[0x10];           // 0x08
    u8 subB[0x08];           // 0x18
    void** rawItems;         // 0x20
    u8 pad28[0x08];          // 0x28
    s32 count;               // 0x30
    u32 pad34;
    void* extra;             // 0x38
    u8 pad40[0x08];          // 0x40
    PhysChild_54d7e0* child; // 0x48
};
} // namespace AgNm1Physics

extern "C" void Phys_CleanupItem(void* item);
extern "C" void Phys_CleanupSub(void* sub);
extern "C" void Phys_DestroyExtra(void* extra);
extern "C" void Phys_FreeSized(void* ptr, size_t size);

// @decomp va=0x14054d7e0 symbol=PhysContainer_Destroy status=cleaned name=sub_14054d7e0 subsys=physics
extern "C" DECOMP_NOINLINE void PhysContainer_Destroy(AgNm1Physics::PhysContainer_54d7e0* self)
{
    for (s32 i = 0; i < self->count; ++i)
        Phys_CleanupItem(self->child->items[i]);

    Phys_CleanupSub(self->subA);

    if (self->obj)
        self->obj->vtbl->Destroy(self->obj, 1);
    void* extra = self->extra;
    self->obj = nullptr;
    if (extra)
    {
        Phys_DestroyExtra(extra);
        Phys_FreeSized(extra, 0x18);
    }
    self->extra = nullptr;

    for (s32 i = 0; i < self->count; ++i)
    {
        u64 off = (u64)i * sizeof(void*);
        Phys_FreeSized(*(void**)(off + (u8*)self->rawItems), 0x10);
    }

    Phys_CleanupSub(self->subB);
    Phys_CleanupSub(self->subB);
    Phys_CleanupSub(self->subA);
}
