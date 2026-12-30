#include "tier1/utlvector.h"
#include <intrin.h>
namespace
{
template <typename T>
static FORCEINLINE void GrowStorage(CUtlMemory<T>& memory, s64 requested)
{
    if (memory.m_nGrowSize < 0)
        return;
    s64 capacity = UtlMemory_CalcNewAllocationCount(memory.m_nAllocationCount,
        memory.m_nGrowSize, requested, sizeof(T));
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    memory.m_nAllocationCount = capacity;
    if (memory.m_pMemory)
        memory.m_pMemory = static_cast<T*>(MemAlloc_Get()->ReallocImpl(
            memory.m_pMemory, memory.m_nAllocationCount * sizeof(T)));
    else
    {
        size_t bytes = memory.m_nAllocationCount * sizeof(T);
        memory.m_pMemory = static_cast<T*>(MemAlloc_Get()->AllocImpl(bytes));
    }
}

struct PropMethods
{
    byte pad[0x20];
    void (*Notify)(void*, int);
};

struct PropInterface
{
    PropMethods* methods;
};

extern "C" CUtlVector<s32> g_SurvivalProps_141875500;
}

// @decomp va=0x140884cd0 symbol=CPropSurvival_vfunc12_140884CD0 status=cleaned name=C_PropSurvival::vfunc_12 subsys=client_entities
extern "C" DECOMP_NOINLINE void CPropSurvival_vfunc12_140884CD0(PropInterface* self)
{
    const auto base = reinterpret_cast<uintptr_t>(self) - 0x18;
    s32 value = base ? *reinterpret_cast<const s32*>(base + 8) : -1;
    u32 handle;
    _addcarry_u32(0, value, 0, &handle);
    auto& props = g_SurvivalProps_141875500;
    s32 index = props.Count();
    u64 delta;
    _subborrow_u64(0, u64(index + 1), props.m_Memory.m_nAllocationCount, &delta);
    const s64 need = static_cast<s64>(delta);
    if (need > 0 && props.m_Memory.m_nGrowSize >= 0)
        GrowStorage(props.m_Memory, props.m_Memory.m_nAllocationCount + need);
    ++props.m_Size;
    props[index] = handle;
    self->methods->Notify(self, 0);
}
