#include "tier1/record_iterator.h"

namespace
{
using Records = Tier1::RecordBlockList<48>;
}

// @decomp va=0x140482070 symbol=PanelRecord_AfterIterator status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool PanelRecord_AfterIterator(void*, const Records::Record* record, const Records::Iterator& iterator)
{
    return Records::IsAfter(record, iterator);
}
