// Tier0 allocator and deallocator forwarding thunks
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* block) = 0;
};
}
extern "C" Allocator* g_forwardAllocator; // 0x14d40b538
extern "C" Allocator* CreateForwardAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_forwardAllocator)
        g_forwardAllocator = CreateForwardAllocator_140462930();
    return g_forwardAllocator;
}

// @decomp va=0x1402b0180 symbol=Allocator_Allocate_1402B0180 status=cleaned name=Allocator_Allocate subsys=engine_core
extern "C" DECOMP_NOINLINE void* Allocator_Allocate_1402B0180(u32 size)
{
    return GetAllocator()->Allocate(size);
}

// @decomp va=0x1402b01c0 symbol=Allocator_Free_1402B01C0 status=cleaned name=Allocator_Free subsys=engine_core
extern "C" DECOMP_NOINLINE void Allocator_Free_1402B01C0(void* block)
{
    return GetAllocator()->Free(block);
}

// @decomp va=0x140340fb0 symbol=Allocator_Allocate_140340FB0 status=cleaned name=Allocator_Allocate_2 subsys=network
extern "C" DECOMP_NOINLINE void* Allocator_Allocate_140340FB0(const u8* request)
{
    size_t size = *reinterpret_cast<const size_t*>(request + 0x20);
    return GetAllocator()->Allocate(size);
}

// @decomp va=0x14037dc70 symbol=Allocator_Allocate_14037DC70 status=cleaned name=CBaseFileSystem::vfunc_70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Allocator_Allocate_14037DC70(void*, void*, size_t size)
{
    return GetAllocator()->Allocate(size);
}

// @decomp va=0x14037dcb0 symbol=Allocator_Free_14037DCB0 status=cleaned name=CBaseFileSystem::vfunc_71 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Allocator_Free_14037DCB0(void*, void* block)
{
    return GetAllocator()->Free(block);
}

// @decomp va=0x1405338a0 symbol=Allocator_Allocate_1405338A0 status=cleaned name=Allocator_Allocate_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Allocator_Allocate_1405338A0(void*, size_t size)
{
    return GetAllocator()->Allocate(size);
}

// @decomp va=0x140533930 symbol=Allocator_Free_140533930 status=cleaned name=Allocator_Free_2 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Allocator_Free_140533930(void*, void* block)
{
    return GetAllocator()->Free(block);
}

// @decomp va=0x140589d90 symbol=Allocator_Free_140589D90 status=cleaned name=Allocator_Free_3 subsys=physics
extern "C" DECOMP_NOINLINE void Allocator_Free_140589D90(void** payload)
{
    void* block = payload[-1];
    return GetAllocator()->Free(block);
}

// @decomp va=0x14058c940 symbol=Allocator_Free_14058C940 status=cleaned name=CPhysicsCollision::vfunc_19 subsys=physics
extern "C" DECOMP_NOINLINE void Allocator_Free_14058C940(void*, void*, void* block)
{
    return GetAllocator()->Free(block);
}

// @decomp va=0x140f43480 symbol=Allocator_Free_140F43480 status=cleaned name=Allocator_Free_4 subsys=particles
extern "C" DECOMP_NOINLINE void Allocator_Free_140F43480(void* block)
{
    return GetAllocator()->Free(block);
}
