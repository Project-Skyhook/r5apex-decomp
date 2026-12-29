// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_instance.h"

// --- Merged from sc5_add_listener.cpp ---
namespace src_m0 {
// Server entity listener registration list helper.

namespace EntityListenerAdd
{
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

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
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }
};

struct Listener;
extern "C" CUtlVector<Listener*> g_Listeners_14279F208;
} // namespace EntityListenerAdd

using namespace EntityListenerAdd;

// @decomp va=0x140d36de0 symbol=AddEntityListener_140D36DE0 status=cleaned name=sub_140d36de0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddEntityListener_140D36DE0(void*, Listener* listener)
{
    auto& list = g_Listeners_14279F208;
    int found = -1;
    int ordinal = 0;
    s64 n = list.m_nSize;
    if (n > 0)
    {
        s64 i = 0;
        while (i < n)
        {
            if (list.m_pMemory[i] == listener)
            {
                found = ordinal;
                break;
            }
            ++ordinal;
            ++i;
        }
    }
    if (found < 0)
    {
        int index = list.m_nSize;
        list.GrowVector<false>();
        list.m_pMemory[index] = listener;
    }
}
} // namespace src_m0

// --- Merged from zqsw_settings_string.cpp ---
namespace src_m1 {
// Read a string from a server settings block.

namespace StringSettings
{
using namespace ScriptBinding;

struct Block
{
    void* reserved;
    u8* data;
    void* layout;
    void* overrides;
    bool resolved;
};

struct Field
{
    u16 type;
    u16 reserved;
    u32 offset;
};

extern "C" const char* g_types_14131FDF0[];
extern "C" Block* GetBlock_140C47410(VM*);
extern "C" Field* Find_140FB3E00(void*, const char*);
extern "C" void ReadOverride_140FB39C0(void*, u32, u32, void*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061A50(VM*, const char*, int);
extern "C" void PushString_141061B50(VM*, const char*, int);

template<typename T, u16 Type>
static FORCEINLINE T Read(VM* vm, T fallback)
{
    Block* block = GetBlock_140C47410(vm);
    if (!block)
        return fallback;
    const char* key = vm->args[2].stringObject + 0x40;
    Field* field = Find_140FB3E00(block->layout, key);
    if (field)
    {
        u16 type = field->type;
        u32 offset = field->offset & 0xffffff;
        if (type >= 6 && type <= 7)
        {
            u64 address;
            _addcarry_u64(0, offset, reinterpret_cast<u64>(block->data), &address);
            T* source = reinterpret_cast<T*>(address);
            if (!block->resolved)
            {
                T value = *source;
                ReadOverride_140FB39C0(block->overrides, offset, sizeof(T), &value);
                return value;
            }
            return *source;
        }
        Error_1408DDB70("Setting \"%s\" is not of type %s", key, g_types_14131FDF0[Type]);
    }
    else
        Error_1408DDB70("Setting \"%s\" does not exist in this settings block", key);
    return fallback;
}
}
using namespace StringSettings;

// @decomp va=0x140c81710 symbol=SQ_GetSettingString_140C81710 status=cleaned name=SQ_GetSettingString subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetSettingString_140C81710(VM* vm)
{
    PushString_141061B50(vm, Read<const char*, 7>(vm, ""), -1);
    return Finish(vm, 1);
}
} // namespace src_m1
