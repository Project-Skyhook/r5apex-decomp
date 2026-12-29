// Server destructor helpers releasing vector-owning entities and records.
#include "tier0/platform.h"

namespace ServerVectorOwners
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    u64 capacity;
    s64 growSize;
    int count;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                Allocator* allocator = g_allocator_14D40B538;
                void* allocation = data;
                if (!allocator)
                {
                    allocator = GetAllocator_140462930();
                    allocation = data;
                    g_allocator_14D40B538 = allocator;
                }
                allocator->Free(allocation);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE void Clear()
    {
        count = 0;
        Purge();
    }

    FORCEINLINE void Destroy()
    {
        Clear();
        Purge();
    }
};

extern "C" void* g_vtable_1414D92F8[];
extern "C" void DestroyBase_140BBF470(u8*);
extern "C" void* g_vtable_1414F16F8[];
extern "C" void* g_vtable_141539E60[];
extern "C" void DestroyBase_140CE49C0(u8*);
extern "C" void DestroyBase_140B86D90(u8*);
extern "C" void* g_vtable_141544DD0[];
extern "C" void* g_vtable_14132A0D0[];
}
using namespace ServerVectorOwners;

// @decomp va=0x140c0fff0 symbol=DestroyVectorOwner_140C0FFF0 status=cleaned name=DestroyVectorOwner_140C0FFF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140C0FFF0(u8* owner)
{
    reinterpret_cast<Storage*>(owner + 0x18)->Destroy();
    *reinterpret_cast<void***>(owner) = g_vtable_1414D92F8;
    DestroyBase_140BBF470(owner);
}

// @decomp va=0x140c11760 symbol=DestroyVectorOwner_140C11760 status=cleaned name=DestroyVectorOwner_140C11760 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140C11760(u8* owner)
{
    *reinterpret_cast<void***>(owner) = g_vtable_1414F16F8;
    reinterpret_cast<Storage*>(owner + 0x50)->Destroy();
    reinterpret_cast<Storage*>(owner + 0x28)->Destroy();
}

// @decomp va=0x140d36840 symbol=DestroyVectorOwner_140D36840 status=cleaned name=DestroyVectorOwner_140D36840 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140D36840(u8* owner)
{
    reinterpret_cast<Storage*>(owner + 0x380068)->Destroy();
    DestroyBase_140B86D90(owner);
}

// @decomp va=0x140e012d0 symbol=DestroyVectorOwner_140E012D0 status=cleaned name=DestroyVectorOwner_140E012D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140E012D0(u8* owner)
{
    *reinterpret_cast<void***>(owner) = g_vtable_141544DD0;
    reinterpret_cast<Storage*>(owner + 0x10)->Destroy();
    *reinterpret_cast<void***>(owner) = g_vtable_14132A0D0;
}

// @decomp va=0x140e133a0 symbol=DestroyVectorOwner_140E133A0 status=cleaned name=DestroyVectorOwner_140E133A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140E133A0(u8* owner)
{
    *reinterpret_cast<void***>(owner) = g_vtable_141539E60;
    reinterpret_cast<Storage*>(owner + 0xb10)->Clear();
    reinterpret_cast<Storage*>(owner + 0xb30)->Clear();
    reinterpret_cast<Storage*>(owner + 0xb30)->Destroy();
    reinterpret_cast<Storage*>(owner + 0xb10)->Destroy();
    DestroyBase_140CE49C0(owner);
}
