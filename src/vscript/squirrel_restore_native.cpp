#include "tier0/index_bits.h"
#include <intrin.h>
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
extern "C" volatile long g_Started_16721507C;
extern "C" bool g_Timer_1696CC5B9;
extern "C" IMemAlloc* g_Instance_16A27E000;
extern "C" byte g_Buffer_167F4D240[];
extern "C" u64 g_ByContext_14D4F3900[];
extern "C" u64 g_Allocated_14D4F38F8;
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
extern "C" IMemAlloc* InitAllocator_140461980(void*);

static FORCEINLINE IMemAlloc* CreateAllocator()
{
    if (_InterlockedCompareExchange(&g_Started_16721507C, 1, 0) != 0)
    {
        while (!g_Instance_16A27E000)
        {
            if (!g_Timer_1696CC5B9)
            {
                g_Timer_1696CC5B9 = true;
                IndexOps::ThroughCarry(timeBeginPeriod(1));
            }
            Sleep(0);
        }
    }
    else
        g_Instance_16A27E000 = InitAllocator_140461980(g_Buffer_167F4D240);
    return g_Instance_16A27E000;
}

static FORCEINLINE IMemAlloc* Copy(IMemAlloc* p)
{
    return reinterpret_cast<IMemAlloc*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(p))));
}
static FORCEINLINE void* Allocate(unsigned size, int context)
{
    g_ByContext_14D4F3900[context] += size;
    IMemAlloc* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator();
        g_pMemAlloc_14D40B538 = allocator;
    }
    unsigned __int64 szb;
    _addcarry_u64(0, size, 0, &szb);
    void* data = (*reinterpret_cast<void* (***)(IMemAlloc*, size_t)>(allocator))[1](Copy(allocator), szb);
    g_Allocated_14D4F38F8 += size;
    return data;
}



struct Object
{
    u32 type, flags;
    void* value;
};
struct Native;
struct State
{
    byte pad[0x4208];
    Object* types;
    byte reserved[0x80 - 8];
    Native* first;
};
struct Parameter
{
    union { int offset; Object* type; };
    u64 data;
};
struct Native
{
    void* methods;
    u32 refs;
    byte pad[0x28 - 12];
    Native *next, *prev;
    State* owner;
    Object name;
    u64 reserved;
    Parameter* params;
    int count;
    int capacity;
    Object result;
    byte array[24];
};
extern "C" State* g_State_1660AB2E8;
extern "C" void* g_NativeMethods_1427AA528;
extern "C" void RestoreBase_141094030(Native*, const Native*, const byte**, int);
extern "C" void RestoreObject_141097690(Object*, const Object*, const byte**, int);
extern "C" void RestoreArray_141093EF0(void*, const void*, const byte**, int);
}

// @decomp va=0x141095a80 size=474 symbol=RestoreNative_141095A80 status=matched name=sub_141095a80 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreNative_141095A80(Native* dst, const Native* src, const byte** cursor, int context)
{
    RestoreBase_141094030(dst, src, cursor, context);
    dst->methods = g_NativeMethods_1427AA528;
    dst->next = nullptr;
    dst->prev = nullptr;
    dst->owner = g_State_1660AB2E8;
    State* state = g_State_1660AB2E8;
    dst->next = state->first;
    if (state->first)
        state->first->prev = dst;
    state->first = dst;

    RestoreObject_141097690(&dst->name, &src->name, cursor, context);
    auto params = reinterpret_cast<const Parameter*>(*cursor);
    if (src->params)
    {
        dst->params = static_cast<Parameter*>(Allocate(src->count * sizeof(Parameter), context));
        memcpy(dst->params, *cursor, unsigned(src->count) * sizeof(Parameter));
        *cursor += unsigned(src->count) * sizeof(Parameter);
    }
    for (int i = 0; i < src->count; ++i)
        dst->params[i].type = g_State_1660AB2E8->types + params[i].offset;
    dst->capacity = dst->count;
    RestoreObject_141097690(&dst->result, &src->result, cursor, context);
    RestoreArray_141093EF0(dst->array, src->array, cursor, context);
    --dst->refs;
}
