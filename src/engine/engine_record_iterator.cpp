#include "tier1/record_iterator.h"

namespace
{
using Records = Tier1::RecordBlockList<112>;
}

// @decomp va=0x1402a1720 symbol=EngineRecord_AfterIterator status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineRecord_AfterIterator(void*, const Records::Record* record, const Records::Iterator& iterator)
{
    return Records::IsAfter(record, iterator);
}
