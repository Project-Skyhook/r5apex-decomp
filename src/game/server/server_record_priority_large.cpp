// std::stable_sort helper template instantiations for sorting server records by priority.
#include <algorithm>

namespace ServerRecordSort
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

using namespace ServerRecordSort;

template void std::stable_sort(Record*, Record*, ByPriority);

// @decomp va=0x140d87900 symbol=??$_Insertion_sort_unchecked@PEAURecord@ServerRecordSort@@UByPriority@2@@std@@YAXPEAURecord@ServerRecordSort@@0UByPriority@2@@Z status=cleaned name=ServerRecordSort::InsertionSortByPriority subsys=server_and_world
// @decomp va=0x140d88130 symbol=??$_Buffered_inplace_merge_unchecked@PEAURecord@ServerRecordSort@@U12@UByPriority@2@@std@@YAXPEAURecord@ServerRecordSort@@00_J1AEAU?$_Temporary_buffer@URecord@ServerRecordSort@@@0@UByPriority@2@@Z status=cleaned name=ServerRecordSort::BufferedInplaceMergeByPriority subsys=server_and_world
// @decomp va=0x140d88400 symbol=??$_Buffered_inplace_merge_unchecked_impl@PEAURecord@ServerRecordSort@@U12@UByPriority@2@@std@@YAXPEAURecord@ServerRecordSort@@00_J1AEAU?$_Temporary_buffer@URecord@ServerRecordSort@@@0@UByPriority@2@@Z status=cleaned name=ServerRecordSort::BufferedInplaceMergeImplByPriority subsys=server_and_world
// @decomp va=0x140d88700 symbol=??$_Buffered_merge_unchecked@PEAURecord@ServerRecordSort@@PEAU12@V?$back_insert_iterator@U?$_Temporary_range@URecord@ServerRecordSort@@@std@@@std@@UByPriority@2@@std@@YA?AV?$back_insert_iterator@U?$_Temporary_range@URecord@ServerRecordSort@@@std@@@0@PEAURecord@ServerRecordSort@@000V10@UByPriority@3@@Z status=cleaned name=ServerRecordSort::BufferedMergeToTempByPriority subsys=server_and_world
// @decomp va=0x140d887e0 symbol=??$_Buffered_merge_unchecked@PEAURecord@ServerRecordSort@@PEAU12@PEAU12@UByPriority@2@@std@@YAPEAURecord@ServerRecordSort@@PEAU12@0000UByPriority@2@@Z status=cleaned name=ServerRecordSort::BufferedMergeByPriority subsys=server_and_world
// @decomp va=0x140d888c0 symbol=??$_Buffered_inplace_merge_divide_and_conquer2@PEAURecord@ServerRecordSort@@U12@UByPriority@2@@std@@YAXPEAURecord@ServerRecordSort@@00_J1AEAU?$_Temporary_buffer@URecord@ServerRecordSort@@@0@UByPriority@2@0011@Z status=cleaned name=ServerRecordSort::BufferedInplaceMergeDivideAndConquer2 subsys=server_and_world
// @decomp va=0x140d889a0 symbol=??$_Buffered_rotate_unchecked@PEAURecord@ServerRecordSort@@U12@@std@@YAPEAURecord@ServerRecordSort@@QEAU12@00_J1AEAU?$_Temporary_buffer@URecord@ServerRecordSort@@@0@@Z status=cleaned name=ServerRecordSort::BufferedRotate subsys=server_and_world
