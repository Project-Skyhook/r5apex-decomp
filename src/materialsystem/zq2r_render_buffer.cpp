#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct BufferDesc
{
    byte header[32];
    u64 layout[4];
    const char* name;
    void* data;
    byte pad[40];
    int flags, count;
    byte type, reserved, format, width, height, depth;
};

struct Buffer
{
    BufferDesc desc;
    void* handle;
    void* cache;
    u16 generation;
    bool changed;
};

extern "C" void FreeItem_1403EFA10(void*);
extern "C" void* CreateData_1403EF6E0(int, void*, int);
extern "C" BufferDesc** g_Current_14C1DF458;
extern "C" __declspec(align(16)) BufferDesc g_System_169DEF720;

FORCEINLINE bool IsSystem(const char* name, const char* system)
{
    size_t i = 0;
    do
    {
        const char* text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(name))));
        char c = text[i];
        i = _mm_cvtsi128_si64(_mm_cvtsi64_si128(i)) + 1;
        if (c != system[i - 1])
            return false;
    } while (i != sizeof("system"));
    return true;
}

FORCEINLINE bool Compatible(const BufferDesc& a, const BufferDesc& b)
{
    return a.flags == b.flags && a.count == b.count &&
        a.type == b.type && a.format == b.format &&
        a.width == b.width && a.height == b.height && a.depth == b.depth &&
        a.layout[0] - b.layout[0] == 0 &&
        a.layout[1] - b.layout[1] == 0 &&
        a.layout[2] - b.layout[2] == 0 &&
        a.layout[3] - b.layout[3] == 0 &&
        strcmp(a.name, b.name) == 0;
}
}

// @decomp va=0x1403f4360 symbol=UpdateBuffer_1403F4360 status=cleaned name=UpdateBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateBuffer_1403F4360(Buffer* self, Buffer* next, Buffer* old)
{
    u64 address;
    _addcarry_u64(0, u64("system"), 0, &address);
    const char* system = reinterpret_cast<const char*>(address);

    if (old && next)
    {
        if (IsSystem(old->desc.name, system))
        {
            *g_Current_14C1DF458 = nullptr;
            return;
        }
        if (Compatible(old->desc, next->desc))
        {
            next->handle = self->handle;
            next->cache = self->cache;
            next->generation = self->generation;
            *self = *next;
            return;
        }
    }
    u16 generation = 0;
    if (old)
    {
        generation = old->generation;
        if (old->handle)
        {
            FreeItem_1403EFA10(old->handle);
            old->handle = nullptr;
        }
    }
    if (!next)
    {
        if (IsSystem(old->desc.name, system))
            *g_Current_14C1DF458 = nullptr;
        return;
    }
    if (IsSystem(next->desc.name, system))
    {
        g_System_169DEF720 = next->desc;
        *g_Current_14C1DF458 = &g_System_169DEF720;
    }
    else
    {
        next->handle = CreateData_1403EF6E0(next->desc.count, next->desc.data, 1);
        next->cache = nullptr;
        next->generation = generation + 1;
        next->changed = true;
    }
    *self = *next;
}
