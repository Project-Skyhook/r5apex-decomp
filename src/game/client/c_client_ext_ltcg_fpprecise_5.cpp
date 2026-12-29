// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include <algorithm>

// ---------------------------------------------------------------------------
// Source Engine client entities: std::_Sort_unchecked<ClientEntrySort::Key>.
// ---------------------------------------------------------------------------

namespace ClientEntrySort
{
struct Storage { unsigned long long data[8]; };
struct Key
{
    Storage value;
    Key& operator=(const Key& other)
    {
        value = other.value;
        return *this;
    }
};
using Less = bool (*)(const Key&, const Key&);
}

// @decomp va=0x1407b2a30 symbol=??$_Sort_unchecked@PEAUKey@ClientEntrySort@@P6A_NAEBU12@0@Z@std@@YAXPEAUKey@ClientEntrySort@@0_JP6A_NAEBU12@2@Z@Z status=cleaned name=std::_Sort_unchecked<ClientEntrySort::Key> subsys=client_entities
template void std::_Sort_unchecked(ClientEntrySort::Key*, ClientEntrySort::Key*, ptrdiff_t, ClientEntrySort::Less);
