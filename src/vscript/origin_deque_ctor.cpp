// @decomp-flags /EHs /fp:precise
// Origin deque container constructor.

#include "tier0/platform.h"
#include <intrin.h>

// Origin SDK deque header constructor


namespace SqEasyW12
{
    extern void* OriginAlloc_1410e8660(size_t n);

    struct OriginDequeHeader
    {
        void** proxy;
        void** blocks;
        size_t capacity;
        size_t first;
        size_t count;
    };
}

using namespace SqEasyW12;

// @decomp va=0x1410b8d10 symbol=W12_OriginDeque_Ctor status=cleaned name=OriginDeque_Ctor_b8d10 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE OriginDequeHeader* W12_OriginDeque_Ctor(OriginDequeHeader* self)
{
    self->proxy = nullptr;
    self->blocks = nullptr;
    self->capacity = 0;
    self->first = 0;
    self->count = 0;
    void** p = static_cast<void**>(OriginAlloc_1410e8660(0x10));
    self->proxy = p;
    _mm_storeu_ps(reinterpret_cast<float*>(p), _mm_setzero_ps());
    *self->proxy = self;
    return self;
}
