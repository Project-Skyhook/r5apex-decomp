// Server CP4File and CPhysicsProp deleting destructors.
#include <intrin.h>
#include "tier0/platform.h"

namespace ServerDeletingDestructors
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
    s64 count;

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
        _ReadWriteBarrier();
        Purge();
    }

};

extern "C" void* g_vtable_1414F89B0[];
extern "C" void* g_vtable_141552B98[];
extern "C" void* g_vtable_1415414B0[];
extern "C" void* g_vtable_14153EC08[];
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Delete_1401B3280(void*, size_t);
extern "C" void DestroyBase_140CC5120(void*);
extern "C" void DestroyPart_140D0D0C0(void*);
extern "C" int g_activeCount_14D4ECEE4;
extern "C" int g_count_165DAD728;
extern "C" u8** g_entities_165DAD710;

static FORCEINLINE void Release(u8* self, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = GetAllocator_140462930();
            g_allocator_14D40B538->Free(self);
        }
        else
            Delete_1401B3280(self, size);
    }
}
}
using namespace ServerDeletingDestructors;

// @decomp va=0x140c95670 symbol=DestroyStorage_140C95670 status=cleaned name=CP4File::VectorDeletingDestructor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyStorage_140C95670(u8* self, unsigned flags)
{
    *reinterpret_cast<void***>(self) = g_vtable_1414F89B0;
    reinterpret_cast<Storage*>(self + 8)->Clear();
    if (flags & 1)
        Delete_14117FCF0(self, 0x28);
    return self;
}

// @decomp va=0x140dfe220 symbol=DestroyTrackedEntity_140DFE220 status=cleaned name=CPhysicsProp::DeletingDestructor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyTrackedEntity_140DFE220(u8* self, unsigned flags)
{
    *reinterpret_cast<void***>(self) = g_vtable_141552B98;
    *reinterpret_cast<void***>(self + 0x11f0) = g_vtable_1415414B0;
    *reinterpret_cast<void***>(self + 0x12f0) = g_vtable_14153EC08;
    _ReadWriteBarrier();
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x5b4) >> 22) & 1)
        --g_activeCount_14D4ECEE4;
    for (int i = 0; i < g_count_165DAD728; ++i)
    {
        if (g_entities_165DAD710[i] == self)
        {
            if (i != -1 && g_count_165DAD728 > 0)
            {
                if (i != g_count_165DAD728 - 1)
                    g_entities_165DAD710[i] = g_entities_165DAD710[g_count_165DAD728 - 1];
                --g_count_165DAD728;
            }
            break;
        }
    }
    DestroyPart_140D0D0C0(self + 0x13c0);
    DestroyPart_140D0D0C0(self + 0x1398);
    DestroyPart_140D0D0C0(self + 0x1370);
    DestroyPart_140D0D0C0(self + 0x1348);
    DestroyPart_140D0D0C0(self + 0x1320);
    DestroyPart_140D0D0C0(self + 0x12f8);
    DestroyPart_140D0D0C0(self + 0x1248);
    DestroyPart_140D0D0C0(self + 0x1220);
    DestroyPart_140D0D0C0(self + 0x11f8);
    DestroyBase_140CC5120(self);
    Release(self, flags, 0x1450);
    return self;
}
