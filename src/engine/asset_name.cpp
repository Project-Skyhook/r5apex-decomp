#include "tier0/platform.h"

extern "C" u64 HashAlignedAsset_14046CD80(const char* name);
extern "C" u64 HashUnalignedAsset_14046CEA0(const char* name);

// @decomp va=0x14046cd60 symbol=HashAlignedResourceName_14046CD60 status=cleaned name=HashAlignedResourceName subsys=engine_core
extern "C" DECOMP_NOINLINE u64 HashAlignedResourceName_14046CD60(const char* name)
{
    return HashAlignedAsset_14046CD80(name);
}

// @decomp va=0x14046cd70 symbol=HashUnalignedResourceName_14046CD70 status=cleaned name=HashUnalignedResourceName subsys=engine_core
extern "C" DECOMP_NOINLINE u64 HashUnalignedResourceName_14046CD70(const char* name)
{
    return HashUnalignedAsset_14046CEA0(name);
}
