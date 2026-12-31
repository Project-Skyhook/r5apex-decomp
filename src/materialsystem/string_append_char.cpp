#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <string.h>

namespace
{
struct AString
{
    union
    {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};
static_assert(sizeof(AString) == 32, "String storage size");

extern "C" void* AllocateAlignedBytes_1401E1650(size_t bytes);
extern "C" __declspec(noreturn) void ThrowStringTooLong();
extern "C" __declspec(noreturn) void EngineString_InvalidParameter_1411BABF4();
}

// @decomp va=0x140403450 size=364 status=cleaned symbol=AString_AppendChar name=AString_AppendChar subsys=rendering
extern "C" DECOMP_NOINLINE AString* AString_AppendChar(AString* self, size_t count, char ch)
{
    size_t oldSize = self->size;
    size_t oldCapacity = self->capacity;
    if (count <= oldCapacity - oldSize)
    {
        self->size = oldSize + count;
        char* dst = self->buf;
        if (oldCapacity >= 16)
        {
            dst = self->ptr;
        }
        memset(dst + oldSize, ch, count);
        dst[oldSize + count] = '\0';
        return self;
    }

    static const size_t maxSize = 0x7fffffffffffffffULL;
    if (maxSize - oldSize < count)
    {
        ThrowStringTooLong();
    }

    const size_t newSize = self->size + count;
    size_t masked = newSize | 15;
    size_t newCap;
    if (masked > maxSize)
    {
        newCap = maxSize;
    }
    else
    {
        size_t half = oldCapacity >> 1;
        if (oldCapacity > maxSize - half)
        {
            newCap = maxSize;
        }
        else
        {
            size_t grown = oldCapacity + half;
            newCap = (masked < grown) ? grown : masked;
        }
    }

    char* newBuf = static_cast<char*>(AllocateAlignedBytes_1401E1650(newCap + 1));
    self->size = newSize;
    self->capacity = newCap;
    if (oldCapacity >= 16)
    {
        char* oldPtr = self->ptr;
        memcpy(newBuf, oldPtr, oldSize);
        memset(newBuf + oldSize, ch, count);
        newBuf[oldSize + count] = '\0';
        size_t bytes = oldCapacity + 1;
        void* p = oldPtr;
        if (bytes >= 0x1000)
        {
            // Large allocations keep the original pointer just before the aligned buffer.
            bytes += 0x27;
            void* raw = *(reinterpret_cast<void**>(p) - 1);
            size_t off = reinterpret_cast<uintptr_t>(p) - reinterpret_cast<uintptr_t>(raw);
            if (off < 8 || off > 39)
            {
                EngineString_InvalidParameter_1411BABF4();
            }
            p = raw;
        }
        operator_delete_sized(p, bytes);
        self->ptr = newBuf;
    }
    else
    {
        memcpy(newBuf, self->buf, oldSize);
        memset(newBuf + oldSize, ch, count);
        newBuf[oldSize + count] = '\0';
        self->ptr = newBuf;
    }
    return self;
}
