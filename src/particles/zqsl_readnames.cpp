#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

struct Strings
{
    char** data;
    s64 capacity, grow;
    int count;
};
struct Reader
{
    struct Methods
    {
        byte pad[0x70];
        int (*Count)(Reader*);
        byte reserved[0x28];
        void (*ReadString)(Reader*, char*, int, bool);
    }* methods;
};
extern "C" Strings g_Strings_165789558;
extern "C" void Grow_1401EE690(Strings*, int);
}

// @decomp va=0x140b65560 symbol=ReadUniqueStrings_140B65560 status=cleaned name=ReadUniqueStrings subsys=particles
extern "C" DECOMP_NOINLINE void ReadUniqueStrings_140B65560(Reader* reader)
{
    Strings& strings = g_Strings_165789558;
    for (int i = 0; i < strings.count; ++i)
    {
        char* data = strings.data[i];
        Memory()->Free(data);
    }
    strings.count = 0;
    int count = reader->methods->Count(reader);
    for (int j = 0; j < count; ++j)
    {
        char name[1024] = {};
        reader->methods->ReadString(reader, name, sizeof(name), false);
        int i = 0;
        int num = strings.count;
        if (num > 0)
        {
            char** entry = strings.data;
            do
            {
                if (!CompareType((const byte*)name, (const byte*)*entry))
                    goto next;
                ++i;
                entry = (char**)Cursor((const byte*)(entry + 1));
            } while (i < num);
        }
        {
            int length = (int)strlen(name);
            char* copy = (char*)Memory()->Alloc((s64)length + 1);
            s64 size = (s64)_mm_cvtsi128_si32(_mm_cvtsi32_si128(length)) + 1;
            strncpy(copy, name, size);
            if (size > 0)
                copy[size - 1] = 0;
            int index = strings.count;
            Grow_1401EE690(&strings, 1);
            strings.data[index] = copy;
        }
    next:;
    }
}
