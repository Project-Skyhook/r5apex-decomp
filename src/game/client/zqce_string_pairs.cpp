#include "tier0/platform.h"
#include <string.h>

extern "C" void CUtlString_SetDirect(void*, const char*, s64);

static __forceinline void SetString(void* dst, const char* value)
{
    if (value) CUtlString_SetDirect(dst, value, strlen(value) + 1);
    else CUtlString_SetDirect(dst, nullptr, 0);
}

// @decomp va=0x14084c130 symbol=SetStringPair_84c130 status=cleaned name=sub_14084c130 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetStringPair_84c130(u8* self, const char* first, const char* second)
{
    SetString(self + 0x2b48, first);
    SetString(self + 0x2b68, second);
}

// @decomp va=0x14084c1b0 symbol=SetStringPair_84c1b0 status=cleaned name=sub_14084c1b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetStringPair_84c1b0(u8* self, const char* first, const char* second)
{
    SetString(self + 0x2b88, first);
    SetString(self + 0x2ba8, second);
}

// @decomp va=0x140864b70 symbol=SetStringPair_864b70 status=cleaned name=sub_140864b70 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetStringPair_864b70(u8* self, const char* first, const char* second)
{
    SetString(self + 0x2bc8, first);
    SetString(self + 0x2be8, second);
}
