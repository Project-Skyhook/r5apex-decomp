// @decomp-flags /EHa /d2FH4- /fp:precise
#include "tier0/platform.h"

// @decomp va=0x141052830 symbol=Miles_FillValues status=cleaned name=Miles_FillValues subsys=audio_and_miles
extern "C" DECOMP_NOINLINE u64* Miles_FillValues(u64* dest, u64 count, const u64* value, void* alloc)
{
    try
    {
        for (; count; --count, ++dest)
            *dest = *value;
    }
    catch (...)
    {
        throw;
    }
    return dest;
}

// @decomp va=0x141052870 symbol=Miles_CopyValues status=cleaned name=Miles_CopyValues subsys=audio_and_miles
extern "C" DECOMP_NOINLINE u64* Miles_CopyValues(u64* first, u64* last, u64* dest, void* alloc)
{
    try
    {
        for (; first != last; ++dest, ++first)
            *dest = *first;
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
