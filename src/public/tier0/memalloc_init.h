#pragma once
#include "tier0/platform.h"

struct IMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

// Some subsystems use a local view of the allocator interface.
template<class T>
static FORCEINLINE T* MemAlloc_CreateAs()
{
    return reinterpret_cast<T*>(CreateGlobalMemAlloc());
}
