#pragma once

#include "tier0/platform.h"
#include <stddef.h>

namespace FileSymbol
{
struct Path {
    int flags;
    void* data;
    u16 symbol;
    const char* name;
    u64 extra;
    bool active;
};
}

template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem);
    FORCEINLINE void EnsureCapacity(s64 num);
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                    // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num);
};

using FilePathVec = TailVector<sizeof(FileSymbol::Path)>;

static_assert(sizeof(FileSymbol::Path) == 0x30, "File path record size");
static_assert(offsetof(FilePathVec, m_Size) == 0x18, "File path vector size field");
static_assert(sizeof(FilePathVec) == 0x20, "File path vector size");

extern "C" FileSymbol::Path* FilePath_Initialize_38BEC0(FileSymbol::Path* path);
extern "C" void AppendVector_14038D620(FilePathVec* self, s32 extra);
