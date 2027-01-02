#pragma once
#include "tier1/utlvector.h"
#include <new>
#include <string.h>

namespace StartupTrace
{
struct Entry
{
    const char* init;
    const char* shutdown;
    int active;
    int order;
    bool completed;
    int timing[2];
};
static_assert(sizeof(Entry) == 0x28, "Trace entry layout");
extern "C" CUtlVector<Entry*> g_TraceList_16069FA90;
extern "C" int g_TraceOrder_16069FA80;
}

static DECOMP_NOINLINE void TraceInit_14029A1D0(void*, const char* init, const char* shutdown)
{
    using namespace StartupTrace;
    void* storage = MemAlloc_Get()->AllocImpl(sizeof(Entry));
    Entry* entry = new (storage) Entry{init, shutdown, 1, g_TraceOrder_16069FA80, false, {0, 0}};
    auto& entries = g_TraceList_16069FA90;
    entries.GrowVector();
    if (entries.Count() > 1)
        memmove(entries.Base() + 1, entries.Base(), (entries.Count() - 1) * sizeof(Entry*));
    entries[0] = entry;
    ++g_TraceOrder_16069FA80;
}
