// Server AI delete assault task.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct AssaultTask
{
    byte pad[0x50];
    byte task[0x5a];
    unsigned short capacity;
    byte reserved[4];
    void* buffer;
};
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void ResetAssaultTask_140F37000(void*);
extern "C" void DestroyAssaultTask_1402DA030(void*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
static Allocator* g_Allocator;
}

// @decomp va=0x140ee1700 symbol=DeleteAssaultTask status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE AssaultTask* DeleteAssaultTask(AssaultTask* self)
{
    if (self->capacity > 1)
    {
        Allocator* allocator = g_Allocator;
        if (!allocator)
            g_Allocator = allocator = CreateGlobalMemAlloc_140462930();
        allocator->methods->Free(allocator, self->buffer);
    }
    self->buffer = nullptr;
    ResetAssaultTask_140F37000(self->task);
    DestroyAssaultTask_1402DA030(self->task);
    SizedDelete_14117FCF0(self, 0xc0);
    return self;
}
