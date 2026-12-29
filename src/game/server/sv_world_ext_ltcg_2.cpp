// Server ??$ buffered merge sort unchecked@peau record@world record sort@@u12@u by priority@2@@std@@yaxpeau record@world record sort@@0 jaeau?$ temporary buffer@u record@world record sort@@@0@u by priority@2@@z.
// @decomp-ltcg
#include <algorithm>

namespace WorldRecordSort
{
struct Record
{
    int id;
    int priority;
    void* data;
};

struct ByPriority
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.priority < b.priority;
    }
};
}

using namespace WorldRecordSort;

template void std::stable_sort(Record*, Record*, ByPriority);

// @decomp va=0x140d87d80 symbol=??$_Buffered_merge_sort_unchecked@PEAURecord@WorldRecordSort@@U12@UByPriority@2@@std@@YAXPEAURecord@WorldRecordSort@@0_JAEAU?$_Temporary_buffer@URecord@WorldRecordSort@@@0@UByPriority@2@@Z status=cleaned name=??$_Buffered_merge_sort_unchecked@PEAURecord@WorldRecordSort@@U12@UByPriority@2@@std@@YAXPEAURecord@WorldRecordSort@@0_JAEAU?$_Temporary_buffer@URecord@WorldRecordSort@@@0@UByPriority@2@@Z subsys=server_and_world
