
#include "tier0/platform.h"
#include <string.h>

extern "C" void CUtlString_SetDirect(void*, const char*, s64);

static __forceinline void SetString(void* dst, const char* value)
{
    if (value) CUtlString_SetDirect(dst, value, strlen(value) + 1);
    else CUtlString_SetDirect(dst, nullptr, 0);
}

// @decomp va=0x140bcbe10 symbol=SetStringPair_bcbe10 status=cleaned name=sub_140bcbe10 subsys=particles
extern "C" DECOMP_NOINLINE void SetStringPair_bcbe10(u8* self, const char* first, const char* second)
{
    SetString(self + 0x6a28, first);
    SetString(self + 0x6a48, second);
}

// @decomp va=0x140bcbe90 symbol=SetStringPair_bcbe90 status=cleaned name=sub_140bcbe90 subsys=particles
extern "C" DECOMP_NOINLINE void SetStringPair_bcbe90(u8* self, const char* first, const char* second)
{
    SetString(self + 0x6a68, first);
    SetString(self + 0x6a88, second);
}

// @decomp va=0x140bed380 symbol=SetStringPair_bed380 status=cleaned name=sub_140bed380 subsys=particles
extern "C" DECOMP_NOINLINE void SetStringPair_bed380(u8* self, const char* first, const char* second)
{
    SetString(self + 0x6aa8, first);
    SetString(self + 0x6ac8, second);
}


