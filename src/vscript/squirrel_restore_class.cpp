#include "tier0/pointer_bits.h"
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
                timeBeginPeriod(1);
            }
            Sleep(0);
        }
    }
    else
        g_Instance_16A27E000 = InitAllocator_140461980(g_Buffer_167F4D240);
    return g_Instance_16A27E000;
}

static FORCEINLINE void* Allocate(unsigned size, int context, byte** cursor = nullptr, byte* image = nullptr)
{
    g_ByContext_14D4F3900[context] += size;

    union { IMemAlloc* mem; };
    mem = g_pMemAlloc_14D40B538;
    if (cursor)
        *cursor = image;
    if (!mem)
    {
        mem = CreateAllocator();
        g_pMemAlloc_14D40B538 = mem;
    }

    void* data = mem->AllocImpl(size);
    g_Allocated_14D4F38F8 += size;
    return data;
}

struct Object
{
    u32 type, flags;
    void* value;
};
struct Class;
struct State
{
    byte pad[0x4288];
    Class* first;
};
struct Table
{
    void* methods;
    u32 refs;
    byte pad[0x68 - 12];
};
struct Pair { Object key, value; };
template<class T> struct Array
{
    int context;
    T* data;
    u32 count;
    u32 capacity;
};
struct Class
{
    void* methods;
    u32 refs;
    byte pad[0x28 - 12];
    Class *next, *prev;
    State* owner;
    Table* members;
    Class* parent;
    Array<Pair> defaults, functions;
    Array<Object> metadata;
    Object attributes;
    u64 tag;
    Object name;
    u64 releaseHook;
    u64 flags;
};
static_assert(sizeof(Class) == 0xd0, "class layout");
struct Binding { u64 id, value; };
extern "C" Binding g_Natives_169689A60[8192];
extern "C" State* g_State_1660AB2E8;
extern "C" byte* g_SaveBase_1660AB2F0;
extern "C" void* g_ClassMethods_14279F248;
extern "C" void RestoreBase_141094030(Class*, const Class*, byte**, int);
extern "C" void RestoreArray_141093EF0(void*, const void*, byte**, int);
extern "C" void RestoreObject_141097690(Object*, const Object*, byte**, int);
extern "C" void RestoreTable_1410943C0(Table*, const Table*, byte**, int);

static FORCEINLINE u64 ResolveNative(u64 id)
{
    if (!id)
        return 0;
    u32 slot = u32(id) & 8191;
    u32 idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot));
    if (g_Natives_169689A60[slot].id != id)
    {
        u32 key;
        _addcarry_u32(0, u32(id), 0, &key);
        do
        {
            slot = u32(++key) & 8191;
            _addcarry_u32(0, slot, 0, &idx);
        } while (g_Natives_169689A60[slot].id != id);
    }
    return g_Natives_169689A60[idx].value;
}

// Saved references use one-based offsets. The preceding slot holds the live object
// so recursive references can find it before all its members have been read.
template<class T, void (*Read)(T*, const T*, byte**, int)>
static FORCEINLINE void Restore(T*& dst, const T* src, byte** cursor, int context)
{
    if (src)
    {
        byte* base = g_SaveBase_1660AB2F0;
        ptrdiff_t offset = int(reinterpret_cast<size_t>(src)) - ptrdiff_t(1);
        byte* current = *cursor;
        if (offset < current - base)
            memcpy(&dst, base + offset - sizeof(dst), sizeof(dst));
        else
        {
            byte* image = *cursor + 8;
            dst = static_cast<T*>(Allocate(sizeof(T), context, cursor, image));
            memcpy(dst, *cursor, sizeof(T));
            *cursor += sizeof(T);
            memcpy(image - sizeof(dst), &dst, sizeof(dst));
            Read(dst, reinterpret_cast<const T*>(image), cursor, context);
        }
    }
}

static FORCEINLINE void RestorePairs(Array<Pair>& dst, const Array<Pair>& src, byte** cursor, int context)
{
    const Pair* image = reinterpret_cast<const Pair*>(*cursor);
    if (src.data)
    {
        dst.data = static_cast<Pair*>(Allocate(src.count * sizeof(Pair), context));
        memcpy(dst.data, *cursor, src.count * sizeof(Pair));
        *cursor += src.count * sizeof(Pair);
    }
    for (int i = 0; i < int(src.count); ++i)
    {
        const Pair& saved = image[i];
        Pair& pair = dst.data[i];
        RestoreObject_141097690(&pair.key, &saved.key, cursor, context);
        RestoreObject_141097690(&pair.value, &saved.value, cursor, context);
    }
    dst.capacity = dst.count;
}
}

// @decomp va=0x141094dd0 symbol=RestoreClass_141094DD0 status=cleaned name=RestoreClass subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreClass_141094DD0(Class* dst, const Class* src, byte** cursor, int context)
{
    RestoreBase_141094030(dst, src, cursor, context);
    dst->methods = g_ClassMethods_14279F248;
    dst->next = nullptr;
    dst->prev = nullptr;
    dst->owner = g_State_1660AB2E8;
    State* state = g_State_1660AB2E8;
    dst->next = state->first;
    if (state->first)
        state->first->prev = dst;
    state->first = dst;

    // Every class owns a member table, including classes with no methods.
    Restore<Table, RestoreTable_1410943C0>(dst->members, src->members, cursor, context);
    ++dst->members->refs;
    Restore<Class, RestoreClass_141094DD0>(dst->parent, src->parent, cursor, context);
    if (dst->parent)
        ++dst->parent->refs;
    RestorePairs(dst->defaults, src->defaults, cursor, context);
    RestorePairs(dst->functions, src->functions, cursor, context);
    RestoreArray_141093EF0(&dst->metadata, &src->metadata, cursor, context);
    RestoreObject_141097690(&dst->attributes, &src->attributes, cursor, context);
    if ((src->tag & 0xffffffff00000000ULL) != 0xfff7fff700000000ULL)
        dst->tag = ResolveNative(src->tag);
    RestoreObject_141097690(&dst->name, &src->name, cursor, context);
    dst->releaseHook = ResolveNative(src->releaseHook);
    --dst->refs;
    dst = PointerOps::ThroughCarry(dst);
}
