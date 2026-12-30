#include "tier0/platform.h"

extern "C" bool CheckTwoStrings_140C7D0A0(const char*, const char*);
extern "C" int Read_140C7D260(const char*, const char*);

// @decomp va=0x140c47590 symbol=ReadSettingBool_140C47590 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ReadSettingBool_140C47590(const char* path, const char* field)
{
    return CheckTwoStrings_140C7D0A0(path, field);
}

// @decomp va=0x140c475a0 symbol=ReadSettingInt_140C475A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadSettingInt_140C475A0(const char* path, const char* field)
{
    return Read_140C7D260(path, field);
}
