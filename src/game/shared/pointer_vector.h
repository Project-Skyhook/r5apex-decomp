#pragma once

#include "tier1/utlmemory.h"

namespace EntityPointers
{
struct PointerVector : CUtlMemory<void*>
{
    s64 m_nInitSize;
    void* storage[16];
    s64 m_Size;
};

static_assert(sizeof(PointerVector) == 0xa8, "Inline pointer vector size");
}

extern "C" void AddPointerSlot_1408FE730(EntityPointers::PointerVector* self);
