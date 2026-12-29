// Source Engine engine: CopyString and CopyStringContents helpers.
#include "tier0/platform.h"
#include <string.h>
#include <type_traits>
#include <intrin.h>

namespace
{
struct String
{
    union
    {
        char local[16];
        char* heap;
    };
    size_t length;
    size_t capacity;
};
extern "C" char* AllocString_1401E1650(size_t);

// Preserve the standalone copy routine's separate field stores and epilogue.
template<bool DistinctStores = false>
static FORCEINLINE void Copy(String* dest, const String* source)
{
    using StringStores = std::conditional_t<DistinctStores, volatile String, String>;
    auto* stores = static_cast<StringStores*>(dest);
    const size_t length = source->length;
    const char* data = source->capacity < 16 ? source->local : source->heap;
    if (length < 16)
    {
        memcpy(dest->local, data, 16);
        stores->length = length;
        stores->capacity = 15;
        return;
    }
    size_t capacity = length | 15;
    if (capacity > INTPTR_MAX)
        capacity = INTPTR_MAX;
    char* heap = AllocString_1401E1650(capacity + 1);
    dest->heap = heap;
    memcpy(heap, data, length + 1);
    stores->length = length;
    stores->capacity = capacity;
    if (DistinctStores)
        _ReadWriteBarrier();
}
}

// @decomp va=0x1401e1200 symbol=CopyString_1401E1200 status=cleaned name=CopyString subsys=engine_core
extern "C" DECOMP_NOINLINE String* CopyString_1401E1200(String* dest, const String* source)
{
    dest->length = 0;
    dest->capacity = 0;
    Copy(dest, source);
    return dest;
}

// @decomp va=0x1401e1570 symbol=CopyStringContents_1401E1570 status=cleaned name=CopyStringContents subsys=engine_core
extern "C" DECOMP_NOINLINE void CopyStringContents_1401E1570(String* dest, const String* source)
{
    Copy<true>(dest, source);
}
