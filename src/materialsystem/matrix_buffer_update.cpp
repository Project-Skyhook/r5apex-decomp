#include "mathlib/vmatrix.h"
#include <string.h>

namespace
{
struct Buffer
{
    VMatrix current[4];
    VMatrix previous[4];
    void* resource;
    byte pad[8];
};
static_assert(sizeof(Buffer) == 0x210, "Matrix buffer stride");

struct Storage
{
    byte pad[0x28];
    Buffer* entries;
};

struct Mapped
{
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};

struct Context
{
    struct Methods
    {
        void* pad[14];
        int (*Map)(Context*, void*, u32, u32, u32, Mapped*);
        void (*Unmap)(Context*, void*, u32);
    }* methods;
};

extern "C" Context* g_Context_14D3F7F10;
extern "C" Storage* g_Storage_14C1DF458;
extern "C" void* Copy_14119E100(void*, const void*, size_t);
extern "C" int Compare_14119FEF0(const void*, const void*, size_t);
}

// @decomp va=0x1403f3450 symbol=Render_UpdateMatrixBuffer_1403F3450 status=cleaned name=Render_UpdateMatrixBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void Render_UpdateMatrixBuffer_1403F3450(
    u16 handle, const VMatrix* previous, const VMatrix* current, u32 start, u32 count)
{
    auto& buffer = g_Storage_14C1DF458->entries[handle];
    if (!previous)
        previous = current;
    const size_t bytes = count * sizeof(VMatrix);
    if (Compare_14119FEF0(buffer.previous + start, previous, bytes) ||
        Compare_14119FEF0(buffer.current + start, current, bytes))
    {
        Copy_14119E100(buffer.previous + start, previous, bytes);
        Copy_14119E100(buffer.current + start, current, bytes);
        Mapped mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, buffer.resource, 0, 4, 0, &mapped);
        memcpy(mapped.data, &buffer, 8 * sizeof(VMatrix));
        g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, buffer.resource, 0);
    }
}
