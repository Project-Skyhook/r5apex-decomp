#include "tier0/pointer_bits.h"
#include "tier1/record_pool.h"

namespace
{
using Store = RecordPool<12>::Store;
using Block = RecordPool<12>::Block;
using Record = RecordPool<12>::Record;
using Iterator = RecordPool<12>::Iterator;
}

extern "C" void Expand_1402A1150(Store*, int);
extern "C" int g_RecordFailures_1696A9D68;
extern "C" int g_BlockFailures_1696A9D1C;

// @decomp va=0x1402a0a00 symbol=AllocRecord_1402A0A00 status=cleaned name=AllocRecord subsys=engine_core
extern "C" DECOMP_NOINLINE Record* AllocRecord_1402A0A00(Store* self)
{
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_1402A1150(self, 1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696A9D1C < 10)
                    ++g_BlockFailures_1696A9D1C;
                return nullptr;
            }
        }
        if (!&next.block->records[next.index])
        {
            if (g_RecordFailures_1696A9D68 < 10)
                ++g_RecordFailures_1696A9D68;
            return nullptr;
        }
        self->end = next;
        record = self->end.Valid() ? &self->end.block->records[self->end.index] : nullptr;
        self = PointerOps::ThroughSimd(self);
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
