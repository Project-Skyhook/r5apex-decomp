// @decomp-flags /d2SSAOptimizer-
// Source Engine filesystem: CZip::GetActiveCount returns active zip entry count when initialized.
#include "tier0/platform.h"

// @decomp va=0x140392740 symbol=Zip_GetActiveCount status=cleaned name=CZip::GetActiveCount subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int Zip_GetActiveCount(const u8* self)
{
    if (self[0x10])
    {
        int count = *reinterpret_cast<const int*>(self + 12);
        if (count)
            return count;
    }
    return 0;
}
