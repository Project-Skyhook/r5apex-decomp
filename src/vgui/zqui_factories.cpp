// VGui: factory constructors for MenuItem and ComboBox controls plus memory init.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* InitMenuItem_1404BC5D0(void*, void*, const char*, const char*, void*, bool);
extern "C" void* InitCombo_14049B3C0(void*, void*, const char*, int, bool);

FORCEINLINE void* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538->Alloc(size);
}

struct Memory
{
    void* data;
    size_t capacity;
    s64 growSize;
};
}

// @decomp va=0x1404bc570 symbol=CreateMenuItem_1404BC570 status=cleaned name=CreateMenuItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateMenuItem_1404BC570()
{
    void* storage = Allocate(0x4a8);
    return storage ? InitMenuItem_1404BC5D0(storage, nullptr, nullptr, "MenuItem", nullptr, false) : nullptr;
}

// @decomp va=0x14049b360 symbol=CreateCombo_14049B360 status=cleaned name=CreateCombo subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateCombo_14049B360()
{
    void* storage = Allocate(0x790);
    return storage ? InitCombo_14049B3C0(storage, nullptr, nullptr, 5, true) : nullptr;
}

// @decomp va=0x140480bf0 symbol=InitMemory_140480BF0 status=cleaned name=InitMemory subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Memory* InitMemory_140480BF0(Memory* buffer, int, size_t capacity)
{
    buffer->data = nullptr;
    buffer->capacity = capacity;
    buffer->growSize = 0;
    if (capacity)
        buffer->data = Allocate(capacity);
    return buffer;
}
