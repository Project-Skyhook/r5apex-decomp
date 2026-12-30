#include "tier0/pointer_bits.h"
#include "tier1/record_pool.h"

namespace
{
using Store = RecordPool<4>::Store;
using Block = RecordPool<4>::Block;
using Record = RecordPool<4>::Record;
using Iterator = RecordPool<4>::Iterator;
}

extern "C" void Expand_140481920(Store*, int);
extern "C" int g_RecordFailures_1696CC5E8;
extern "C" int g_BlockFailures_1696CC5D0;

// @decomp va=0x140481430 symbol=AllocRecord_140481430 status=cleaned name=AllocRecord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Record* AllocRecord_140481430(Store* self)
{
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_140481920(self, 1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696CC5D0 < 10)
                    ++g_BlockFailures_1696CC5D0;
                return nullptr;
            }
        }
        if (!&next.block->records[next.index])
        {
            if (g_RecordFailures_1696CC5E8 < 10)
                ++g_RecordFailures_1696CC5E8;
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
