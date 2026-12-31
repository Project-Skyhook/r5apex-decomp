#include "tier0/pointer_bits.h"
#include "tier1/record_pool.h"

namespace
{
using Store = RecordPool<6>::Store;
using Record = RecordPool<6>::Record;
using Iterator = RecordPool<6>::Iterator;
}

extern "C" void Expand_140F41E50(Store*, int);
extern "C" int g_RecordFailures_16981D1FC;
extern "C" int g_BlockFailures_16981D208;

// @decomp va=0x140f400a0 symbol=AllocRecord_140F400A0 status=cleaned name=AllocRecord subsys=particles
extern "C" DECOMP_NOINLINE Record* AllocRecord_140F400A0(Store* self)
{
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_140F41E50(self, 1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_16981D208 < 10)
                    ++g_BlockFailures_16981D208;
                return nullptr;
            }
        }
        if (!&next.block->records[next.index])
        {
            if (g_RecordFailures_16981D1FC < 10)
                ++g_RecordFailures_16981D1FC;
            return nullptr;
        }
        self->end = next;
        record = (self->end.block && self->end.index >= 0 && self->end.index < self->end.block->count) ? &self->end.block->records[self->end.index] : nullptr;
        ++self->reserved;
    }
    else
    {
        self->free = PointerOps::ThroughSimd(record)->next;
    }
    record->next = record;
    struct LinkPrevious
    {
        Record* node;
        FORCEINLINE ~LinkPrevious()
        {
            node->prev = node;
            _ReadBarrier();
        }
    } link = {record};
    return PointerOps::ThroughCarry(link.node);
}
