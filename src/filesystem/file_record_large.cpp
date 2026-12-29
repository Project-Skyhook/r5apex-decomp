// Source Engine filesystem: FileRecord_Copy implementation.
#include "tier0/platform.h"
#include <cstring>

namespace FileCopy {
struct Record {
    u16 symbol;
    int length;
    void* data;
    u64 offset;
    int type;
    void* user;
    void* owner;
};
struct Allocator {
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t bytes) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}
using namespace FileCopy;

// @decomp va=0x14038f480 symbol=FileRecord_Copy_38F480 status=cleaned name=FileRecord_Copy subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Record* FileRecord_Copy_38F480(Record* dst, const Record* src)
{
    dst->symbol = 0xffff;
    dst->symbol = src->symbol;
    dst->length = src->length;
    if (src->length > 0 && src->data)
    {
        size_t bytes = src->length;
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        dst->data = g_Allocator_14D40B538->Allocate(bytes);
        std::memcpy(dst->data, src->data, src->length);
    }
    else
        dst->data = nullptr;
    dst->offset = src->offset;
    dst->type = src->type;
    dst->user = src->user;
    dst->owner = src->owner;
    return dst;
}
