// Filesystem: vector initialization, aligned release, and TLS depth pop helpers.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Vector
{
    u16* data;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(u32, void*);
extern "C" u32 g_FileDepthSlot_1635A3F8C;
}

// @decomp va=0x1403a6a70 symbol=FileVector_Init16 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Vector* FileVector_Init16(Vector* self, int grow, int capacity)
{
    self->data = nullptr;
    self->capacity = capacity;
    self->grow = grow;
    if (capacity)
    {
        size_t bytes = sizeof(u16) * self->capacity;
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        self->data = static_cast<u16*>(g_Allocator_14D40B538->Alloc(bytes));
    }
    self->count = 0;
    return self;
}

// @decomp va=0x140368c10 symbol=File_ReleaseAligned status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void File_ReleaseAligned(void** self)
{
    void* data = self[0];
    if (data)
    {
        if (!(reinterpret_cast<u64>(data) & 15))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc();
            g_Allocator_14D40B538->Free(data);
        }
        self[0] = nullptr;
        self[1] = nullptr;
    }
}

// @decomp va=0x14039a300 symbol=File_PopThreadDepth status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int File_PopThreadDepth(void* slot)
{
    int depth = g_FileDepthSlot_1635A3F8C != ~0u ? int(reinterpret_cast<s64>(TlsGetValue(g_FileDepthSlot_1635A3F8C))) : 0;
    slot = nullptr;
    *reinterpret_cast<int*>(&slot) = depth - 1;
    if (g_FileDepthSlot_1635A3F8C != ~0u)
        TlsSetValue(g_FileDepthSlot_1635A3F8C, slot);
    return depth;
}
