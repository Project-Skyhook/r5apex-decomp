// Engine core: destructors for heap-allocated owner objects.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void *pad[5];
        void (*Free)(Allocator *, void *);
    } *methods;
};

struct Owner
{
    void *vtable;
    void *data;
    int count;
};
extern "C" byte g_Vtable_141369C78[], g_Vtable_14136B480[], g_Vtable_14136B420[];
extern "C" Allocator *g_Allocator_14D40B538;
extern "C" Allocator *GetAllocator_140462930();
extern "C" void OpDelete_14117FCF0(void *, size_t);
extern "C" void Release_14045E030(Owner *);

static FORCEINLINE void Free(void *ptr)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, ptr);
}
}

// @decomp va=0x14045d340 symbol=DeleteOwner_14045D340 status=cleaned name=DeleteOwner_45D340 subsys=engine_core
extern "C" NOINLINE Owner *DeleteOwner_14045D340(Owner *self, u32 flags)
{
    self->vtable = g_Vtable_141369C78;
    Release_14045E030(self);
    Free(self->data);
    if (flags & 1)
        OpDelete_14117FCF0(self, 0x830);
    return self;
}

// @decomp va=0x140464110 symbol=DeleteOwner_140464110 status=cleaned name=DeleteOwner_464110 subsys=engine_core
extern "C" NOINLINE Owner *DeleteOwner_140464110(Owner *self, u32 flags)
{
    self->vtable = g_Vtable_14136B480;
    Free(self->data);
    self->data = nullptr;
    self->count = 0;
    self->vtable = g_Vtable_14136B420;
    if (flags & 1)
        OpDelete_14117FCF0(self, 0x18);
    return self;
}
