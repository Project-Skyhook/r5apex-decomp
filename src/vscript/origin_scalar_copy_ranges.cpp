// @decomp-flags /EHsc /d2FH4- /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

// Preserve the count-up loop and the original exception boundary.
template<class T>
static FORCEINLINE T* CopyOriginRange(const T* first, const T* end, T* out)
{
    size_t i = 0;
    const size_t bytes = reinterpret_cast<size_t>(end) - reinterpret_cast<size_t>(first);
    size_t count = (bytes + sizeof(*first) - 1) / sizeof(*first);
    count = first > end ? 0 : count;
    for (; i != count; _addcarry_u64(0, i, 1, &i))
        *out++ = *first++;
    return out;
}

// @decomp va=0x1410a5440 symbol=CopyOriginValues_1410A5440 status=cleaned name=sub_1410a5440 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u64* CopyOriginValues_1410A5440(const u64* first, const u64* end, u64* out)
{
    try
    {
        out = CopyOriginRange(first, end, out);
    }
    catch (...)
    {
        throw;
    }
    return out;
}

// @decomp va=0x1410b4520 symbol=CopyOriginValues_1410B4520 status=cleaned name=sub_1410b4520 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32* CopyOriginValues_1410B4520(const u32* first, const u32* end, u32* out)
{
    try
    {
        out = CopyOriginRange(first, end, out);
    }
    catch (...)
    {
        throw;
    }
    return out;
}

// @decomp va=0x1410b4910 symbol=CopyOriginValues_1410B4910 status=cleaned name=sub_1410b4910 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE byte* CopyOriginValues_1410B4910(const byte* first, const byte* end, byte* out)
{
    try
    {
        out = CopyOriginRange(first, end, out);
    }
    catch (...)
    {
        throw;
    }
    return out;
}
