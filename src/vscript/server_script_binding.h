#pragma once

#include "tier0/memalloc.h"
#include <intrin.h>
#include <new>

namespace ServerScriptBinding
{
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void EnsureCapacity_140317430(void* vec, s64 cap);
extern "C" void UtlMem4_Grow(void* vec, s64 num);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct ParamTypeVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        if (num > 0) UtlMem4_Grow(this, num);
        m_Size++;
        m_pMemory[elem] = v;
    }

    FORCEINLINE void AddParameter(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        int current = elem;
        if (num > 0)
        {
            UtlMem4_Grow(this, num);
            current = m_Size;
        }
        m_Size = current + 1;
        m_pMemory[elem] = v;
    }
};

struct ScriptFuncBinding
{
    const char*  m_pszScriptName;
    const char*  m_pszFunction;
    const char*  m_pszDescription;
    const char*  m_pszReturnType;
    const char*  m_pszArgTypes;
    u8           m_b28;
    u8           m_bIsStatic;
    u8           pad_2a[2];
    s32          m_nFlags;
    u64          m_nParamTypesAddress;
    s32          m_nParamCount;
    s32          m_nReturnType;
    ParamTypeVec m_ParamVec;
    void*        m_pAdapter;
    FORCEINLINE ScriptFuncBinding()
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_nParamTypesAddress = 0;
        m_nParamCount = 0;
    }
};

static_assert(sizeof(ScriptFuncBinding) == 0x68, "Script binding size");

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;
    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
            }
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }
    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
            m_pMemory = (T*)GetMemAlloc()->ReallocImpl(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->AllocImpl(nBytes);
        }
    }
    template<bool growFirst>
    FORCEINLINE T& Append()
    {
        s32 idx = m_nSize;
        s64 req = (s64)(idx + 1);
        if (req - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(req);
        ++m_nSize;
        s64 offset = s64(idx) * sizeof(T);
        u64 storage = reinterpret_cast<u64>(m_pMemory);
        _addcarry_u64(0, 0, storage, &storage);
        new (reinterpret_cast<void*>(s64(storage) + offset)) T();
        u64 current = reinterpret_cast<u64>(m_pMemory);
        return *reinterpret_cast<T*>(s64(current) + offset);
    }

    template<bool growFirst>
    FORCEINLINE T& AppendIndexed()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        s64 offset = s64(idx) * sizeof(T);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &storage);
        new (reinterpret_cast<byte*>(storage) + offset) T();
        u64 currentStorage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &currentStorage);
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(currentStorage) + offset);
    }

    template<bool growFirst>
    FORCEINLINE T& AppendByOffset()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        s64 offset = s64(idx) * sizeof(T);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &storage);
        u64 storageBits;
        _addcarry_u64(0, 0, storage, &storageBits);
        new (reinterpret_cast<void*>(s64(storageBits) + offset)) T();
        u64 currentStorage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &currentStorage);
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(currentStorage) + offset);
    }

    template<bool growFirst>
    FORCEINLINE T& AppendArgument()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        s64 offset = s64(idx) * sizeof(T);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &storage);
        new (reinterpret_cast<byte*>(storage) + offset) T();
        return m_pMemory[idx];
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }

    template<bool growFirst, bool useOffset = false>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        s64 req = idx + 1;
        if (req - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(req);
        void* loc;
        if (useOffset)
        {
            T* ptr = m_pMemory;
            u64 off = (u64)idx * sizeof(T);
            loc = (void*)((s64)ptr + off);
        }
        else
            loc = &m_pMemory[idx];
        ++m_nSize;
        new (loc) T();
        return idx;
    }
};

struct ScriptClassDesc
{
    const char* m_pszScriptName;
    const char* m_pszClassName;
    const char* m_pszDescription;
    ScriptClassDesc* m_pBaseClass;
    CUtlVector<ScriptFuncBinding> m_Functions;
    CUtlVector<ScriptFuncBinding> m_ManualFunctions;
    u8 m_pad60[0x10];
    void* m_pNext;
};

static_assert(sizeof(ScriptFuncBinding) == 0x68, "Script method layout");

extern "C" void SQ_InsertHashPair(u64, u64);
extern "C" s32 ScriptFuncVec_AddToTail(CUtlVector<ScriptFuncBinding>* vec);

static FORCEINLINE void ClearParamTypes(ScriptFuncBinding& binding)
{
    _addcarry_u64(0, 0, 0, &binding.m_nParamTypesAddress);
}
}
