// Source Engine filesystem: CBaseFileSystem::vfunc_24 (FileSystem_FormatTime) implementation.
#include "tier0/platform.h"
#include <cstring>

extern "C" const char* TimeString_1411BFB24(const s64*);

// @decomp va=0x140388470 symbol=FileSystem_FormatTime_140388470 status=cleaned name=CBaseFileSystem::vfunc_24 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystem_FormatTime_140388470(void*, char* text, ptrdiff_t capacity, int stamp)
{
    s64 time = stamp;
    const char* rendered = TimeString_1411BFB24(&time);
    std::strncpy(text, rendered, capacity);
    if (capacity > 0)
        text[capacity - 1] = 0;
    size_t length = std::strlen(text);
    if (text[length - 1] == '\n')
        text[length - 1] = 0;
    text[capacity - 1] = 0;
}
