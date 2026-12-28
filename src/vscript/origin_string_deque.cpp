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

// @decomp va=0x1410b2400 symbol=PopOriginString_1410B2400 status=cleaned name=sub_1410b2400 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void PopOriginString_1410B2400(OriginStringDeque* self)
{
    [self]() noexcept {
        OriginString* entry = self->blocks[(self->capacity - 1) & self->first];
        if (entry->capacity >= sizeof(entry->local))
            OriginFree_1410E8670(entry->text);
        // Keep the length reset in the accumulator for the empty-deque case.
        _addcarry_u64(0, 0, 0, &entry->length);
        entry->capacity = sizeof(entry->local) - 1;
        entry->local[0] = 0;
    }();
    if (--self->count == 0)
        self->first = 0;
    else
        ++self->first;
}
