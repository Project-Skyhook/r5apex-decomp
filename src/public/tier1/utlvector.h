#pragma once

#include "tier1/utlmemory.h"

// Source Engine CUtlVector<T> (x86-64)
template <typename T>
class CUtlVector
{
public:
    CUtlMemory<T> m_Memory; // +0x00 (0x18 bytes)
    s32 m_Size;             // +0x18
    u32 _pad1C;             // +0x1C

    FORCEINLINE T* Base() { return m_Memory.Base(); }
    FORCEINLINE const T* Base() const { return m_Memory.Base(); }
    FORCEINLINE s32 Count() const { return m_Size; }

    FORCEINLINE T& operator[](s32 i) { return m_Memory[i]; }
    FORCEINLINE const T& operator[](s32 i) const { return m_Memory[i]; }

    FORCEINLINE void GrowVector(s32 num = 1)
    {
        if (m_Size + num > m_Memory.NumAllocated())
        {
            m_Memory.Grow(m_Size + num - m_Memory.NumAllocated());
        }
        m_Size += num;
    }

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 idx = m_Size;
        GrowVector(1);
        m_Memory[idx] = src;
        return idx;
    }

    FORCEINLINE void RemoveAll()
    {
        m_Size = 0;
    }

    FORCEINLINE void Purge()
    {
        RemoveAll();
        m_Memory.Purge();
    }
};

static_assert(sizeof(CUtlVector<int>) == 0x20, "Unexpected sizeof(CUtlVector<int>)");
static_assert(offsetof(CUtlVector<int>, m_Size) == 0x18, "Unexpected offsetof(CUtlVector<int>, m_Size)");
