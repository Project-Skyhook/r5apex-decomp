#include "tier0/platform.h"

extern "C" __declspec(dllimport) void CoUninitialize();
extern "C" __declspec(dllimport) int CloseHandle(void*);

namespace
{
struct HandleOwner { byte pad[16]; void* volatile handle; };
}

// @decomp va=0x14044b850 symbol=AppSystemGroup_Destroy_14044B850 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void AppSystemGroup_Destroy_14044B850(void*)
{
    CoUninitialize();
}

// @decomp va=0x1401e2f90 symbol=CloseOwnedHandle_1401E2F90 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void CloseOwnedHandle_1401E2F90(HandleOwner* self)
{
    if (self->handle)
        CloseHandle(self->handle);
}
