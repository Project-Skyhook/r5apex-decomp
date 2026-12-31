#include "tier0/pointer_bits.h"
#include "tier1/record_pool.h"

namespace PhysicsPairPool
{
using Store = RecordPool<2>::Store;
using Record = RecordPool<2>::Record;
using Iterator = RecordPool<2>::Iterator;

extern "C" void Expand_14059AD90(Store*, int);
extern "C" int g_RecordFailures_1696CCD88;
extern "C" int g_BlockFailures_1696CCD84;

// @decomp va=0x14059c7e0 symbol=AllocRecord_14059C7E0 status=cleaned name=AllocRecord subsys=physics
extern "C" DECOMP_NOINLINE Record* AllocRecord_14059C7E0(Store* self)
{
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_14059AD90(self, 1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696CCD84 < 10)
                    ++g_BlockFailures_1696CCD84;
                return nullptr;
            }
        }
        if (!&next.block->records[next.index])
        {
            if (g_RecordFailures_1696CCD88 < 10)
                ++g_RecordFailures_1696CCD88;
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
}

namespace PhysicsSinglePool
{
using Store = RecordPool<1>::Store;
using Record = RecordPool<1>::Record;
using Iterator = RecordPool<1>::Iterator;

extern "C" void Expand_14059FE60(Store*, int);
extern "C" int g_RecordFailures_1696CCDA8;
extern "C" int g_BlockFailures_1696CCDAC;

// @decomp va=0x14059fba0 symbol=AllocRecord_14059FBA0 status=cleaned name=AllocRecord subsys=physics
extern "C" DECOMP_NOINLINE Record* AllocRecord_14059FBA0(Store* self)
{
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_14059FE60(self, 1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696CCDAC < 10)
                    ++g_BlockFailures_1696CCDAC;
                return nullptr;
            }
        }
        if (!&next.block->records[next.index])
        {
            if (g_RecordFailures_1696CCDA8 < 10)
                ++g_RecordFailures_1696CCDA8;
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
}
