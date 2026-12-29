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

// @decomp va=0x140d87d80 symbol=??$_Buffered_merge_sort_unchecked@PEAURecord@WorldRecordSort@@U12@UByPriority@2@@std@@YAXPEAURecord@WorldRecordSort@@0_JAEAU?$_Temporary_buffer@URecord@WorldRecordSort@@@0@UByPriority@2@@Z status=matched name=sub_140d87d80 subsys=server_and_world
