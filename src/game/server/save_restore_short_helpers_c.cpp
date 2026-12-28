#include "tier0/platform.h"

// @decomp va=0x140c8a1f0 symbol=SaveRestore_IsEmpty_C8A1F0 status=matched name=shared_vfunc_c8a1f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SaveRestore_IsEmpty_C8A1F0(void*, const u8** data)
{
    return *reinterpret_cast<const int*>(*data + 0x18) == 0;
}

// @decomp va=0x140d53db0 symbol=SaveRestore_IsEmpty_D53DB0 status=matched name=CStringTableSaveRestoreOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SaveRestore_IsEmpty_D53DB0(void*, const u8** data)
{
    return *reinterpret_cast<const int*>(*data) == 0xffff;
}

// @decomp va=0x140f02150 symbol=SaveRestore_IsEmpty_F02150 status=matched name=CAI_EnemiesListSaveRestoreOps::vfunc_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SaveRestore_IsEmpty_F02150(void*, const u8** data)
{
    return (*data)[0x21] == 0;
}
