#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct File { void* methods; void* handle; };
extern "C" __declspec(dllimport) int __stdcall WriteFile(void*, const void*, unsigned long, unsigned long*, void*);
}

// @decomp va=0x1401ef460 symbol=File_WriteAll status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool File_WriteAll(File* file, const void* data, size_t size)
{
    unsigned long bytes;
    if (!size)
        goto success;
    if (!file || file->handle == reinterpret_cast<void*>(-1) || !data)
        return false;
    bytes = 0;
    if (WriteFile(file->handle, data, unsigned(size), &bytes, nullptr) == 1 && bytes == unsigned(size))
        return true;
    return false;
success:
    return true;
}
