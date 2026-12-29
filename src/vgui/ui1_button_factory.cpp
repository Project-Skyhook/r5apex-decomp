// Source Engine vgui: CreateButton implementation.
#include "tier0/platform.h"

namespace
{
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" void* Button_Init_140496FF0(void*, void*, const char*, const char*, void*, const char*);
}

// @decomp va=0x140496f90 symbol=CreateButton_140496F90 status=cleaned name=CreateButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CreateButton_140496F90()
{
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto storage = allocator->methods->Allocate(allocator, 0x468);
    return storage ? Button_Init_140496FF0(storage, nullptr, nullptr, "Button", nullptr, nullptr) : nullptr;
}
