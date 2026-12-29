// Filesystem: wide-string sizing and UTF-8 conversion helpers.
#include "tier0/platform.h"

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const wchar_t*, int, char*, int, const char*, int*);

// @decomp va=0x1403a61e0 symbol=File_ToUTF8WideSize status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 File_ToUTF8WideSize(void*, const wchar_t* input, char* result, size_t size)
{
    int count = WideCharToMultiByte(65001, 0, input, -1, result, int(size), nullptr, nullptr);
    result[size - 1] = 0;
    return count;
}

// @decomp va=0x1403a6280 symbol=File_ToUTF8 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int File_ToUTF8(void*, const wchar_t* input, char* result, int size)
{
    int count = WideCharToMultiByte(65001, 0, input, -1, result, size, nullptr, nullptr);
    result[size - 1] = 0;
    return count;
}
