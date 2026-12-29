// VPhysics locked/threaded storage destruction helpers
#include "tier0/platform.h"

namespace
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
struct Storage
{
    uintptr_t data;
    u8 reserved[40];
    u8 freeList[16];
    u8 lock[40];
};

extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void Clear_14059C400(Storage*);
extern "C" void Clear_140269310(Storage*);
extern "C" void (*DeleteCriticalSection_1412969A0)(void*);
extern "C" void* (*InterlockedFlushSList_1412969A8)(void*);

template<void (*Clear)(Storage*)>
static FORCEINLINE void Destroy(Storage* self)
{
    Clear(self);
    if (self->data)
    {
        void* allocation = reinterpret_cast<void**>(self->data & ~uintptr_t(7))[-1];
        if (!Allocator_14D40B538)
            Allocator_14D40B538 = GetAllocator_140462930();
        Allocator_14D40B538->methods->free(Allocator_14D40B538, allocation);
    }
    DeleteCriticalSection_1412969A0(self->lock);
    InterlockedFlushSList_1412969A8(self->freeList);
}
}

// @decomp va=0x14059c1c0 symbol=LockedStorage_Destroy_14059C1C0 status=cleaned name=LockedStorage_Destroy subsys=physics
extern "C" DECOMP_NOINLINE void LockedStorage_Destroy_14059C1C0(Storage* self)
{
    Destroy<Clear_14059C400>(self);
}

// @decomp va=0x14059c230 symbol=LockedStorage_Destroy_14059C230 status=cleaned name=LockedStorage_Destroy_2 subsys=physics
extern "C" DECOMP_NOINLINE void LockedStorage_Destroy_14059C230(Storage* self)
{
    Destroy<Clear_140269310>(self);
}
