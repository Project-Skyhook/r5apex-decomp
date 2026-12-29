// @decomp-ltcg
// @decomp-flags /volatile:iso
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "game/shared/record_copy.h"
#include <cstring>
#include <algorithm>

// ---------------------------------------------------------------------------
// Source Engine client entities: std::_Partition_by_median_guess_unchecked<ClientRecords::Record>, OrderThreeClientRecords.
// ---------------------------------------------------------------------------

namespace ClientRecords
{
struct Record;
static DECOMP_NOINLINE Record* CopyRecord_1406B9F50(Record*, const Record*);
struct Record
{
    u64 fields[19];
    Record& operator=(const Record& other) { return *CopyRecord_1406B9F50(this, &other); }
};
static DECOMP_NOINLINE Record* CopyRecord_1406B9F50(Record* destination, const Record* source)
{
    using namespace RecordCopy;
    auto* to = reinterpret_cast<byte*>(destination);
    auto* from = reinterpret_cast<const byte*>(source);
    Copy<u32, 4>(to, from, 0);
    std::memcpy(to + 0x10, from + 0x10, 16);
    Copy<u32, 30>(to, from, 0x20);
    return destination;
}
using Compare = bool (*)(const Record&, const Record&);

// @decomp va=0x1406b9070 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@ClientRecords@@P6A_NAEBU12@0@Z@std@@YA?AU?$pair@PEAURecord@ClientRecords@@PEAU12@@0@PEAURecord@ClientRecords@@0P6A_NAEBU23@1@Z@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<ClientRecords::Record> subsys=client_entities
auto g_KeepRecordPartition = &std::_Partition_by_median_guess_unchecked<Record*,Compare>;

FORCEINLINE void SwapClientRecords(Record* first, Record* second)
{
    alignas(16) Record temporary = *second;
    CopyRecord_1406B9F50(second, first);
    CopyRecord_1406B9F50(first, &temporary);
}

// @decomp va=0x1406bcd20 symbol=OrderThreeClientRecords_1406BCD20 status=cleaned name=OrderThreeClientRecords subsys=client_entities
extern "C" void OrderThreeClientRecords_1406BCD20(Record* first, Record* middle,
    Record* last, bool (*less)(const Record*, const Record*))
{
    if (less(middle, first))
        SwapClientRecords(first, middle);
    if (less(last, middle)) {
        SwapClientRecords(middle, last);
        if (less(middle, first))
            SwapClientRecords(first, middle);
    }
}
}
