// VPhysics: compact flag, invoke, register, stream print, and range peek helpers.
#include <intrin.h>
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct FlagTable
{
    void* unused[17];
    void (*Set)(void*, u16);
    u16 (*Get)(void*);
};

struct Handler
{
    void* pad[3];
    void (*Invoke)(void*, byte);
};

struct Registry
{
    struct Table
    {
        void* pad[8];
        void (*Register)(Registry*, int, void*, int, void*);
    }* vtable;
};

struct Range
{
    int pad[4];
    int left, top, right, bottom;
};

struct RangeStack
{
    byte pad[0xf0];
    Range* entries;
    u64 unused[2];
    int count;
};
}

extern "C" Registry* g_Registry_14D414768;
extern "C" u64* COM_GetPrintMessageBuffer();
extern "C" int Vfprintf_1411ABD60(u64, void*, const char*, void*, va_list);

// @decomp va=0x1405b8e40 symbol=AddFlags_1405B8E40 status=cleaned name=AddFlags subsys=physics
extern "C" DECOMP_NOINLINE u16 AddFlags_1405B8E40(FlagTable** self, u16 flags)
{
    u16 result = (*self)->Get(self) | flags;
    (*self)->Set(self, result);
    return result;
}

// @decomp va=0x1405b8e20 symbol=Invoke_1405B8E20 status=cleaned name=Invoke subsys=physics
extern "C" DECOMP_NOINLINE void Invoke_1405B8E20(Handler* self, void* target, byte value)
{
    self->Invoke(target, value);
}

// @decomp va=0x1405b94a0 symbol=Register_1405B94A0 status=cleaned name=Register subsys=physics
extern "C" DECOMP_NOINLINE void Register_1405B94A0(void* value)
{
    Registry* registry = g_Registry_14D414768;
    registry->vtable->Register(registry, 0, value, -1, nullptr);
}

// @decomp va=0x1401dbcb0 symbol=PrintStream_1401DBCB0 status=cleaned name=PrintStream subsys=physics
extern "C" DECOMP_NOINLINE int PrintStream_1401DBCB0(void* stream, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    const char* message = format;
    va_list savedArgs = args;
    u64 options = *COM_GetPrintMessageBuffer();
    int result = Vfprintf_1411ABD60(options, stream, message, nullptr, savedArgs);
    va_end(args);
    return result;
}

// @decomp va=0x140549a80 symbol=PeekRange_140549A80 status=cleaned name=PeekRange subsys=physics
extern "C" DECOMP_NOINLINE void PeekRange_140549A80(RangeStack* self, int* left, int* right, int* top, int* bottom)
{
    if (self->count)
    {
        _ReadBarrier();
        const Range& entry = (self->entries + self->count)[-1];
        *left = entry.left;
        *right = entry.right;
        *top = entry.top;
        *bottom = entry.bottom;
    }
}
