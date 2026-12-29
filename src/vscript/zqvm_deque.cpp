// @decomp-flags /EHsc /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern void OriginFree_1410E8670(void*);

struct OriginString
{
    union { char* text; char local[16]; };
    size_t length;
    size_t capacity;
};

struct OriginStringDeque
{
    void* proxy;
    OriginString** blocks;
    size_t capacity;
    size_t first;
    size_t count;
};

// @decomp va=0x1410a7680 symbol=DestroyOriginStringDeque_1410A7680 status=cleaned name=sub_1410a7680 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyOriginStringDeque_1410A7680(OriginStringDeque* self) noexcept
{
    while (size_t count = static_cast<volatile OriginStringDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile OriginStringDeque*>(self)->capacity - 1;
        const size_t slot = last & mask;
        u64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(static_cast<volatile OriginStringDeque*>(self)->blocks)));
        u64 ptr;
        _addcarry_u64(0, reinterpret_cast<u64>(reinterpret_cast<OriginString**>(address)[slot]), 0, &ptr);
        OriginString* entry = reinterpret_cast<OriginString*>(ptr);
        [=]() noexcept {
            if (entry->capacity >= sizeof(entry->local))
                OriginFree_1410E8670(entry->text);
            entry->length = 0;
            entry->capacity = sizeof(entry->local) - 1;
            entry->local[0] = 0;
        }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [=]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [=]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [=]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}
