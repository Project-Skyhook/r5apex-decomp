#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct Reader;
struct StringLength { int count, reserved; };
extern "C" bool BitRead_ReadString(Reader*, char*, int, bool, int*);
extern "C" void* Copy_14119E100(void*, const void*, size_t);
}

// @decomp va=0x14047a190 symbol=BitRead_AllocString status=cleaned subsys=network
extern "C" DECOMP_NOINLINE char* BitRead_AllocString(Reader* reader, StringLength length, int, bool line)
{
    char text[2048];
    BitRead_ReadString(reader, text, sizeof(text), line, &length.count);
    int count = length.count;
    s64 size = count + 1;
    auto* allocator = MemAlloc_Get();
    char* output = static_cast<char*>(allocator->AllocImpl(size));
    if (count >= 0)
        Copy_14119E100(output, text, _mm_cvtsi128_si64(_mm_cvtsi64_si128(size)));
    return output;
}
