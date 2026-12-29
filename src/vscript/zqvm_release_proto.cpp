#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;

extern "C" volatile long g_Started_16721507C;
extern "C" bool g_Timer_1696CC5B9;
extern "C" Allocator* g_Instance_16A27E000;
extern "C" byte g_Buffer_167F4D240[];
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
extern "C" Allocator* ConstructAllocator(void*);

static FORCEINLINE Allocator* CreateAllocator()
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
        g_Instance_16A27E000 = ConstructAllocator(g_Buffer_167F4D240);
    return g_Instance_16A27E000;
}

static FORCEINLINE int CopyCount(int value)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(value));
}

template<class T>
static FORCEINLINE T* CopyPointer(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(p))));
}

struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;
};

struct ObjectPtr : Object
{
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Outer
{
    u64 kind;
    ObjectPtr source, name;
    u64 index;
};
struct Local
{
    ObjectPtr name;
    byte data[24];
};
struct SharedState
{
    byte data[0x4430];
    int context;
};
struct Proto
{
    virtual void Destroy(unsigned) = 0;
    byte data[0x30];
    SharedState* shared;
    void* allocation;
    byte header[0x44];
    int localCount;
    Local* locals;
    int instructionCount;
    void* instructions;
    int literalCount;
    ObjectPtr* literals;
    int parameterCount;
    ObjectPtr* parameters;
    int functionCount;
    ObjectPtr* functions;
    int lineCount;
    void* lines;
    int outerCount;
    Outer* outers;
    int defaultCount;
    ObjectPtr* defaults;
    int sourceCount;
    byte extra[0x10];
    int attributeCount;
};
extern "C" size_t g_ContextBytes_14D4F3900[];
extern "C" size_t g_TotalBytes_14D4F38F8;
}

// @decomp va=0x141083c70 symbol=ReleaseProto_141083C70 status=cleaned name=SQFunctionProto::Release subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ReleaseProto_141083C70(Proto* __restrict p)
{
    for (int i = 0; i < p->literalCount; ++i)
        p->literals[i].~ObjectPtr();
    for (int i = 0; i < p->parameterCount; ++i)
        p->parameters[i].~ObjectPtr();
    for (int i = 0; i < p->functionCount; ++i)
        p->functions[i].~ObjectPtr();
    for (int i = 0; i < p->outerCount; ++i)
        p->outers[i].~Outer();
    for (int i = 0; i < p->localCount; ++i)
        p->locals[i].~Local();
    for (int i = 0; i < p->defaultCount; ++i)
        p->defaults[i].~ObjectPtr();

    int lineCount = p->lineCount;
    int outerCount = p->outerCount;
    int attributeCount = p->attributeCount;
    int functionCount = p->functionCount;
    int parameterCount = p->parameterCount;
    int literalCount = p->literalCount;
    int sourceCount = p->sourceCount;
    int instructionCount = p->instructionCount;
    int localCount = p->localCount;
    int defaultCount = p->defaultCount;
    p->Destroy(0);
    void* allocation = p->allocation;
    const int objects = CopyCount(literalCount + 3 * outerCount + functionCount + attributeCount);
    const int words = CopyCount(sourceCount + 5 * localCount +
                                2 * (objects + defaultCount + parameterCount));
    unsigned bytes = 0x12f + 8 * (words + instructionCount + lineCount);
    g_ContextBytes_14D4F3900[p->shared->context] -= bytes;
    g_TotalBytes_14D4F38F8 -= bytes;
    Allocator* mem = g_Allocator_14D40B538;
    if (!mem)
    {
        mem = CreateAllocator();
        g_Allocator_14D40B538 = mem;
    }
    mem->methods->Free(CopyPointer(mem), CopyPointer(allocation));
}
