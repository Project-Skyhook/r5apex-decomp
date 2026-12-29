// Source Engine: Frees aligned engine memory blocks and appends integers to dynamic vectors.
#include "tier0/platform.h"
#include <intrin.h>

extern void SizedDelete(void*, size_t);
extern "C" __declspec(noreturn) void InvalidAllocationParameter();

// @decomp va=0x1401e1610 symbol=Engine_FreeAlignedBlock status=cleaned name=Engine_FreeAlignedBlock subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_FreeAlignedBlock(void*, u8* ptr, size_t bytes)
{
    if (bytes >= 4096)
    {
        u8* raw = reinterpret_cast<u8**>(ptr)[-1];
        bytes += 39;
        // Exclude the saved pointer when checking the 32-byte alignment padding.
        u64 padding;
        _addcarry_u64(0, u64(ptr) - u64(raw), u64(-8), &padding);
        if (padding > 31)
            InvalidAllocationParameter();
        ptr = raw;
    }
    SizedDelete(ptr, bytes);
}

struct IntVector
{
    int* data;
    s64 capacity;
    s64 growSize;
    int size;
};

extern "C" void GrowIntVector_1401E9C50(IntVector*, s64);

// @decomp va=0x1401e9540 symbol=Engine_AppendInt status=cleaned name=Engine_AppendInt subsys=engine_core
extern "C" DECOMP_NOINLINE int Engine_AppendInt(IntVector* self, const int* value)
{
    int index = self->size;
    s64 required = s64(index + 1) - self->capacity;
    int current = index;
    if (required > 0)
    {
        GrowIntVector_1401E9C50(self, required);
        current = self->size;
    }
    self->size = current + 1;
    self->data[index] = *value;
    return index;
}
