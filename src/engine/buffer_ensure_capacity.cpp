#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}

extern "C" void ConvertMemory_140269550(Buffer*, ptrdiff_t);
extern "C" void EnsureCapacity_1401C78E0(Buffer*, ptrdiff_t);

// @decomp va=0x14047dbf0 symbol=BufferEnsureCapacity status=cleaned name=CUtlBuffer__EnsureCapacity subsys=engine_core
extern "C" DECOMP_NOINLINE void BufferEnsureCapacity(Buffer* b, ptrdiff_t count)
{
    ptrdiff_t total = count + 1;
    Buffer* memory = reinterpret_cast<Buffer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(b))));
    if (memory->grow < 0)
    {
        if ((b->flags & 2) && b->capacity < total)
            ConvertMemory_140269550(b, 0);
        else
            total = count;
    }
    EnsureCapacity_1401C78E0(memory, total);
}
