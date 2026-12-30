#include "tier1/utlvector.h"
#include <intrin.h>

extern "C" void GrowVec_1401E9C50(CUtlVector<u32>*, s64);

// @decomp va=0x140ca19a0 size=96 status=cleaned symbol=AppendEntityHandle_140CA19A0 name=AppendEntityHandle subsys=server_and_world
extern "C" void AppendEntityHandle_140CA19A0(u8* self, u8* entity)
{
    u32 handle = entity ? *reinterpret_cast<u32*>(entity + 8) : 0xffffffffu;
    auto* list = reinterpret_cast<CUtlVector<u32>*>(self + 0x4d8);
    int index = list->Count();
    s64 delta = static_cast<s64>(index + 1) - list->m_Memory.NumAllocated();
    if (delta > 0)
        GrowVec_1401E9C50(list, delta);
    ++list->m_Size;

    u32 value;
    _addcarry_u32(0, handle, 0, &value);
    list->Base()[index] = value;
}
