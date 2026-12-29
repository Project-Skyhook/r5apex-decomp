#pragma once

#include "tier0/platform.h"

// Source Engine global memory allocator interface (IMemAlloc)
struct IMemAlloc
{
    virtual void* Alloc(size_t nSize) = 0;                          // +0x00 (vtable slot 0)
    virtual void* AllocImpl(size_t nSize) = 0;                      // +0x08 (vtable slot 1)
    virtual void* Realloc(void* pMem, size_t nSize) = 0;            // +0x10 (vtable slot 2)
    virtual void* ReallocImpl(void* pMem, size_t nSize) = 0;        // +0x18 (vtable slot 3)
    virtual void Free(void* pMem) = 0;                              // +0x20 (vtable slot 4)
    virtual void FreeImpl(void* pMem) = 0;                          // +0x28 (vtable slot 5)
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc_Get()
{
    IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = pAlloc;
    }
    return pAlloc;
}
