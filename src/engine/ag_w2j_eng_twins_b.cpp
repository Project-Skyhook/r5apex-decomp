// Engine script menu deleting destructor.
#include "tier0/platform.h"

namespace AgW2jEngTwinsB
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

static Allocator* g_pMemAlloc;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateAllocator_140462930();
    return g_pMemAlloc;
}

struct MenuBuf
{
    void* owner;
    void* memory;
    s64 capacity;
    s64 growth;
};

struct EngMenu
{
    void* vtbl;
    u64 pad08;
    MenuBuf buf;
};

extern "C" void* g_VtblMenuA_14132BBE8;
extern "C" void* g_VtblMenuB_14132B0D8;
extern "C" void ClearMenu_14026A100(MenuBuf*);
extern "C" void DeleteMem_14117FCF0(void*, size_t);

} // namespace AgW2jEngTwinsB

using namespace AgW2jEngTwinsB;

// @decomp va=0x14025c140 symbol=ScriptMenu_Destroy_14025C140 status=cleaned name=ScriptMenu_Destroy_14025C140 subsys=engine_core
extern "C" DECOMP_NOINLINE EngMenu* ScriptMenu_Destroy_14025C140(EngMenu* __restrict self, s32 flags)
{
    self->vtbl = &g_VtblMenuA_14132BBE8;
    auto& buf = self->buf;
    ClearMenu_14026A100(&buf);
    ClearMenu_14026A100(&buf);
    if (buf.growth >= 0)
    {
        if (buf.memory)
        {
            GetAllocator()->Free(buf.memory);
            buf.memory = nullptr;
        }
        buf.capacity = 0;
    }
    self->vtbl = &g_VtblMenuB_14132B0D8;
    if (flags & 1)
        DeleteMem_14117FCF0(self, 0x40);
    return self;
}
