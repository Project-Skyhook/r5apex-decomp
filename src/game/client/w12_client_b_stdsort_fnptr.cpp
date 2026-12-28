// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace StdSortFnPtr_W12ClientB
{

struct Elem64
{
    u64 data[8];
};
static_assert(sizeof(Elem64) == 0x40, "Elem64 must be 0x40 bytes");

typedef bool (*Cmp64)(const Elem64&, const Elem64&);

// @decomp va=0x1407b5100 symbol=??$_Partition_by_median_guess_unchecked@PEAUElem64@StdSortFnPtr_W12ClientB@@P6A_NAEBU12@0@Z@std@@YA?AU?$pair@PEAUElem64@StdSortFnPtr_W12ClientB@@PEAU12@@0@PEAUElem64@StdSortFnPtr_W12ClientB@@0P6A_NAEBU23@1@Z@Z status=matched name=sub_1407b5100 subsys=client_entities

static void Instantiate(Elem64* a0, Elem64* a1, Cmp64 c64)
{
    std::sort(a0, a1, c64);
}

} // namespace StdSortFnPtr_W12ClientB

void* g_W12ClientBStdSortFnPtrKeep = (void*)&StdSortFnPtr_W12ClientB::Instantiate;
