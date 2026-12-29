// @decomp-flags /GA
// @decomp-remove-flag /GT
// Formats variadic output into a dynamically resized static buffer and writes it to a file.
#include <intrin.h>
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace
{
struct Buffer;
extern "C" void UtlVec1_AddMultipleToTail(Buffer*, int);
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void Error_140464C60(const char*, ...);
struct Buffer
{
    char* data;
    s64 capacity, grow;
    int count;
    ~Buffer()
    {
        if (grow >= 0 && data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        }
    }

    FORCEINLINE void Resize(int size)
    {
        count = 0;
        if (size)
        {
            UtlVec1_AddMultipleToTail(this, size);
            s64 tail = count - size;
            if (tail > 0 && size > 0)
                memmove(data + size, data, tail);
        }
    }
};
struct FileSystem
{
    virtual void Slot0() = 0;
    virtual s64 Write(const char*, s64, void*) = 0;
};
extern "C" FileSystem* g_FS_14B35CC68;

static FORCEINLINE s64 Print(char* data, s64 size, const char* format, va_list args)
{
    if (size <= 0)
        return 0;
    s64 n = _vsnprintf(data, size, format, args);
    if (n < 0 || n >= size)
    {
        n = size - 1;
        data[_mm_cvtsi128_si64(_mm_cvtsi64_si128(n))] = 0;
        return n;
    }
    return n;
}
}

// @decomp va=0x1401e08c0 symbol=CmdLib_FPrintf_1401E08C0 status=cleaned name=CmdLib_FPrintf subsys=engine_core
extern "C" void CmdLib_FPrintf_1401E08C0(void* file, const char* format, ...)
{
    static Buffer text;
    if (!text.count)
        text.Resize(1024);
    va_list args;
    va_start(args, format);
    int length;
    while ((length = int(Print(text.data, text.count, format, args))) < 0)
    {
        int size = text.count * 2;
        text.Resize(size);
        if (text.count != size)
            Error_140464C60("CmdLib_FPrintf: can't allocate space for text.");
    }
    va_end(args);
    g_FS_14B35CC68->Write(text.data, length, file);
}
