// Source Engine networksystem: AllocateFileData implementation.
#include "tier0/platform.h"

namespace NetworkStorage
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}

struct Request
{
    void* owner;
    const char* path;
    byte pad[16];
    size_t size;
};

extern "C" long ParseNumber_1411ADE6C(const char*, char**, int);
}
using namespace NetworkStorage;

// @decomp va=0x140340bd0 symbol=AllocateFileData_140340BD0 status=cleaned name=AllocateFileData subsys=network
extern "C" DECOMP_NOINLINE void* AllocateFileData_140340BD0(Request* request)
{
    const char* separator = nullptr;
    const char* cursor = request->path;
    for (; *cursor; ++cursor)
    {
        if (*cursor == '.')
            separator = cursor;
        else if (*cursor == '\\' || *cursor == '/')
            separator = nullptr;
    }
    const char* ext = separator ? separator : cursor;
    int type = ParseNumber_1411ADE6C(ext + 1, nullptr, 16);
    size_t size = request->size;
    if (type == 0x12)
    {
        EnsureAllocator();
        void* data = g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size + 71);
        if (!data)
            return nullptr;
        auto** result = reinterpret_cast<void**>((size_t(data) + 71) & ~size_t(63));
        result[-1] = data;
        return result;
    }

    EnsureAllocator();
    return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
}
