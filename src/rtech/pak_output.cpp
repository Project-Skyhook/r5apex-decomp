#include <intrin.h>
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct Region
{
    byte storage[0x18];
};

struct Output
{
    char* base;
    size_t capacity;
    size_t offset;
    size_t reserved18;
    size_t length;
    size_t reserved28;
    size_t committed;
    Region region;
    u64 error;
};

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" void Commit_140466450(Region*, char*, size_t, int);

static FORCEINLINE int Write(u64* options, char* dest, size_t size, const char* fmt, va_list args)
{
    const int n = Vsnprintf_1411ABF48(*options | 1, dest, size, fmt, nullptr, args);
    return n < 0 ? -1 : n;
}
}

// @decomp va=0x14043bc70 symbol=Pak_AppendFormatted_14043BC70 status=cleaned name=Pak_AppendFormatted subsys=rendering
extern "C" DECOMP_NOINLINE void Pak_AppendFormatted_14043BC70(Output* out, const char* fmt, ...)
{
    const char* format = fmt;
    if (out->error)
        return;

    va_list args;
    va_start(args, fmt);
    size_t available = out->committed - out->offset;
    char* dest = out->base + out->offset;
    auto* options = PrintfOptions_1401B5A00();
    int n = Write(options, dest, available, format, args);
    va_end(args);
    while (n < 0)
    {
        if (out->committed >= out->capacity)
        {
            out->error = 1;
            return;
        }
        const size_t end = (out->offset + available + 0x1ffff) & ~size_t(0xffff);
        auto committed = out->committed;
        auto offset = out->offset;
        if (end > committed)
        {
            Commit_140466450(&out->region, out->base + committed, end - committed, 0);
            out->committed = end;
            _addcarry_u64(0, end, 0, &committed);
            _ReadBarrier();
            offset = out->offset;
        }
        available = committed - offset;
        va_list retry;
        va_start(retry, fmt);
        n = Write(options, out->base + out->offset, available, fmt, retry);
        va_end(retry);
    }
    out->offset += n;
    if (out->length < out->offset)
        out->length = out->offset;
}
