// Source Engine engine: InitIntVectorStorage and FastRemoveModelPointer helpers.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

template<class T> struct VectorStorage
{
    T* data;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;
};

FORCEINLINE int FindPointer(const VectorStorage<void*>& self, void* const& value)
{
    for (int i = 0; i < self.count; ++i)
    {
        if (self.data[i] == value)
            return i;
    }
    return -1;
}

}

// @decomp va=0x1401e9980 symbol=InitIntVectorStorage_1401E9980 status=cleaned name=InitIntVectorStorage subsys=engine_core
extern "C" DECOMP_NOINLINE VectorStorage<int>* InitIntVectorStorage_1401E9980(VectorStorage<int>* __restrict self, int grow, ptrdiff_t capacity)
{
    self->grow = grow;
    self->data = nullptr;
    self->capacity = capacity;
    if (capacity)
    {
        const size_t bytes = capacity * sizeof(int);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        self->data = static_cast<int*>(g_Allocator_14D40B538->Alloc(bytes));
    }
    return self;
}


// @decomp va=0x1401e9920 symbol=FastRemoveModelPointer_1401E9920 status=cleaned name=FastRemoveModelPointer subsys=engine_core
extern "C" DECOMP_NOINLINE bool FastRemoveModelPointer_1401E9920(VectorStorage<void*>* self, void* const& value)
{
    const int index = FindPointer(*self, value);
    if (index == -1)
        return false;
    if (self->count > 0)
    {
        if (index != self->count - 1)
            self->data[index] = self->data[self->count - 1];
        --self->count;
    }
    return true;
}

