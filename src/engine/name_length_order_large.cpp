// Source Engine: Case-insensitive name-length record heap construction and sift-down helpers.

#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace StringOrder
{
struct Record
{
    const char* name;
    byte data[24];
};

static int Compare_14047C3D0(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int x = *a++, y = *b++;
        if (x != y)
        {
            if (x >= 'a' && x <= 'z') x -= 32;
            if (y >= 'a' && y <= 'z') y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            return 0;
    }
    return 0;
}

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        size_t left = strlen(a.name);
        size_t right = strlen(b.name);
        if (left != right)
            return left < right;
        return Compare_14047C3D0(a.name, b.name, left) < 0;
    }
};
 }
using namespace StringOrder;

// @decomp va=0x14026deb0 symbol=??$_Make_heap_unchecked@PEAURecord@StringOrder@@ULess@2@@std@@YAXPEAURecord@StringOrder@@0ULess@2@@Z status=cleaned name=StringOrder::MakeHeapUnchecked subsys=engine_core
// @decomp va=0x14026eef0 symbol=??$_Pop_heap_hole_by_index@PEAURecord@StringOrder@@U12@ULess@2@@std@@YAXPEAURecord@StringOrder@@_J1$$QEAU12@ULess@2@@Z status=cleaned name=StringOrder::PopHeapHoleByIndex subsys=engine_core
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
