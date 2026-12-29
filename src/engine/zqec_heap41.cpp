#include "tier0/platform.h"
#include <algorithm>

namespace
{
struct Record
{
    void* resource;
    u64 key;
};

struct Greater
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.key > b.key;
    }
};
}

// @decomp va=0x140454440 symbol=SortResourceKeys_140454440 status=matched name=sub_140454440 subsys=engine_core
extern "C" void SortResourceKeys_140454440(void*, void*, Record* first, int count)
{
    std::make_heap(first, first + count, Greater());
    std::sort_heap(first, first + count, Greater());
}
