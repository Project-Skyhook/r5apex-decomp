#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
struct String;
extern "C" __declspec(noalias) void Grow_1401C8320(String*, ptrdiff_t);

struct String
{
    char* data;
    ptrdiff_t capacity, grow, size;

    FORCEINLINE ptrdiff_t Length() const { return size ? size - 1 : 0; }

    FORCEINLINE void SetSize(ptrdiff_t total)
    {
        size = total;
        if (total > capacity)
        {
            Grow_1401C8320(this, total - capacity);
            size = total > capacity ? capacity : size;
        }
    }

    FORCEINLINE char* Get()
    {
        if (!size)
        {
            SetSize(1);
            data[0] = 0;
        }
        return data;
    }
};
extern "C" __declspec(noalias) String* Append_14047FCB0(String*, const char*);
struct Service
{
    struct Methods
    {
        void* pad[9];
        void* (*Launch)(Service*, const char*, u32, void*);
    }* methods;
};
}

// @decomp va=0x14059f870 symbol=LaunchArguments_14059F870 status=cleaned name=LaunchArguments subsys=physics
extern "C" DECOMP_NOINLINE void* LaunchArguments_14059F870(Service* self, int argc, const char** argv, u32 flags, void* options)
{
    String text;
    text.data = nullptr;
    text.capacity = 0;
    text.grow = 0;
    text.size = 0;
    for (int i = 0; i < argc; ++i)
    {
        Append_14047FCB0(&text, argv[i]);
        if (i != argc - 1)
        {
            ptrdiff_t old = text.Length();
            ptrdiff_t length = old + 1;
            text.SetSize(length > 0 ? length + 1 : 0);
            length = text.Length();
            ptrdiff_t count = length - old < 1 ? length - old : 1;
            char* data = text.Get() + 1;
            memcpy(data + (old - 1), " ", count);
            data[length - 1] = 0;
        }
    }
    void* result = self->methods->Launch(self, text.Get(), flags, options);
    if (text.grow >= 0 && text.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = InitAllocator_140462930();
        g_Allocator_14D40B538->Free(text.data);
    }
    return result;
}

