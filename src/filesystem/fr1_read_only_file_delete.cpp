// Source Engine filesystem: CWin32ReadOnlyFile::vfunc_0 (Win32ReadOnlyFile_Delete) implementation.
#include "tier0/platform.h"

namespace
{
struct Win32ReadOnlyFile
{
    const void* methods;
    byte reserved[0x20];
    byte mutex[0x30];
};

extern "C" const void* g_Win32ReadOnlyFileBaseVTable_141356A10[];
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void FreeStorage_14117FCF0(void*, size_t);
}

// @decomp va=0x14038dc10 symbol=Win32ReadOnlyFile_Delete_14038DC10 status=cleaned name=CWin32ReadOnlyFile::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Win32ReadOnlyFile* Win32ReadOnlyFile_Delete_14038DC10(Win32ReadOnlyFile* file, unsigned flags)
{
    DeleteCriticalSection(file->mutex);
    file->methods = g_Win32ReadOnlyFileBaseVTable_141356A10;
    if (flags & 1)
        FreeStorage_14117FCF0(file, sizeof(*file));
    return file;
}
