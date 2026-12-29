// Source Engine filesystem: OpenRecord_CopyDescription implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* destructor;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct OpenRecord
{
    void* handle;
    char* description;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x14038be30 symbol=OpenRecord_CopyDescription_14038BE30 status=cleaned name=OpenRecord_CopyDescription subsys=files_and_rpak
extern "C" DECOMP_NOINLINE OpenRecord* OpenRecord_CopyDescription_14038BE30(OpenRecord* destination, const OpenRecord* source)
{
    size_t count = std::strlen(source->description) + 1;
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    char* description = static_cast<char*>(allocator->methods->Allocate(allocator, count));
    destination->description = description;
    std::strncpy(description, source->description, count);
    if (static_cast<ptrdiff_t>(count) > 0)
        description[count - 1] = 0;
    return destination;
}
