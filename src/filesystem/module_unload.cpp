#include "tier0/platform.h"

extern "C" __declspec(dllimport) int FreeLibrary(void*);

// @decomp va=0x14038c230 symbol=FileSystem_UnloadModule_14038C230 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_UnloadModule_14038C230(void*, void* module)
{
    if (module)
        FreeLibrary(module);
}
