// Source Engine: Allocates and initializes a reference-counted shared string buffer.
#include "tier0/platform.h"
#include <string.h>

struct StringAllocator
{
    void *(*allocate)(StringAllocator *, size_t, size_t);
};

struct StringHeader
{
    StringAllocator *allocator;
    int refs;
    unsigned length;
};

extern StringAllocator g_StringAllocator_14171C180;

// @decomp va=0x140270470 symbol=InitSharedString_140270470 status=cleaned name=InitSharedString subsys=engine_core
extern "C" DECOMP_NOINLINE void InitSharedString_140270470(char **out, const char *text)
{
    if (!text)
    {
        *out = nullptr;
        return;
    }
    unsigned length = unsigned(strlen(text));
    unsigned bytes = length + 1;
    auto *header = static_cast<StringHeader *>(g_StringAllocator_14171C180.allocate(
        &g_StringAllocator_14171C180, bytes + sizeof(StringHeader), alignof(StringHeader)));
    header->allocator = &g_StringAllocator_14171C180;
    header->refs = 1;
    header->length = length;
    *out = reinterpret_cast<char *>(header + 1);
    memcpy(*out, text, bytes);
}
