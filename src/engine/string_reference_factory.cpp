#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
struct StringReference
{
    struct Methods
    {
        void* reserved;
        void (*attach)(StringReference*);
    }* methods;
    u64 storage[4];
};

extern "C" bool g_InlineStringReference_165C4D159;
extern "C" StringReference::Methods g_StringBaseMethods_1414F89B0;
extern "C" StringReference::Methods g_StringMethods_1414F89D8;
extern "C" StringReference* InitStringReference_140C95700(StringReference*, const char*);
extern "C" void InitStringStorage_14047FA30(void*, const char*, size_t);

FORCEINLINE StringReference* AllocateReference(IMemAlloc* allocator)
{
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    return static_cast<StringReference*>(allocator->AllocImpl(sizeof(StringReference)));
}
}

// @decomp va=0x140206650 symbol=SetStringReference_140206650 status=cleaned name=SetStringReference subsys=engine_core
extern "C" DECOMP_NOINLINE StringReference** SetStringReference_140206650(StringReference** target, const char* value)
{
    StringReference* result;
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!g_InlineStringReference_165C4D159)
    {
        auto* memory = AllocateReference(allocator);
        result = memory ? InitStringReference_140C95700(memory, value) : nullptr;
    }
    else
    {
        if (auto* memory = AllocateReference(PointerOps::ThroughSimd(allocator)))
        {
            memory->methods = &g_StringBaseMethods_1414F89B0;
            memory->storage[0] = 0;
            memory->storage[1] = 0;
            memory->storage[2] = 0;
            memory->storage[3] = 0;
            InitStringStorage_14047FA30(memory->storage, value, value ? strlen(value) + 1 : 0);
            memory->methods = &g_StringMethods_1414F89D8;
            result = memory;
        }
        else
            result = nullptr;
    }
    *target = result;
    result->methods->attach(result);
    return target;
}
