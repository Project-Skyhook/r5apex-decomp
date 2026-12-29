#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Buffer
{
    char* text;
    int capacity;
    s64 length;
};

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" char* ReadToken_140BBFA30(const char*, char*);
extern "C" char* CopyString_1411BD6D0(char*, const char*, size_t);
extern "C" char* AppendString_1411C1A80(char*, const char*, size_t);

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538;
}

FORCEINLINE char* Read(char* data, char* token)
{
    token[0] = 0;
    return data ? ReadToken_140BBFA30(data, token) : nullptr;
}

FORCEINLINE void Copy(char* dest, const char* source, s64 length)
{
    CopyString_1411BD6D0(dest, source, length);
    if (length > 0)
        dest[length - 1] = 0;
}

FORCEINLINE void Append(char* dest, const char* source, const Buffer* buffer)
{
    size_t used;
    _addcarry_u64(0, u64(-1), 0, &used);
    size_t address;
    _addcarry_u64(0, size_t(dest), 0, &address);
    const size_t capacity = buffer->capacity - (dest - buffer->text) - 1;
    do
    {
        ++used;
    } while (*reinterpret_cast<const char*>(address + used));

    size_t count = strlen(source);
    if (count + used >= capacity)
        count = capacity - used - 1;
    if (count)
        AppendString_1411C1A80(dest, source, count)[capacity - 1] = 0;
}
}

// @decomp va=0x140bbfb80 symbol=SetSoundscapeValue_140BBFB80 status=cleaned name=SetSoundscapeValue subsys=particles
extern "C" DECOMP_NOINLINE bool SetSoundscapeValue_140BBFB80(Buffer* buffer, const char* key, const char* value, int index)
{
    int matches = 0;
    char* data = buffer->text;
    char token[2048];
    while (data)
    {
        data = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(Read(data, token)))));
        if (token[0] == '}')
            return false;
        if (!strcmp(token, key) && ++matches > index)
        {
            const s64 length = strlen(buffer->text);
            char* tail = static_cast<char*>(GetAllocator()->Alloc(length));
            char* next = Read(data, token);
            Copy(tail, next, length);
            char text[1024];
            if (*value != '"')
                Format_14047CBE0(text, sizeof(text), "\"%s\"", value);
            else
                Copy(text, value, sizeof(text));
            int newLength = int(strlen(text));
            int delta = newLength - int(strlen(token)) - 2;
            Copy(data + 1, text, s64(newLength) + 1);
            Append(data, tail, buffer);
            buffer->length += delta;
            GetAllocator()->Free(tail);
            return true;
        }
        data = Read(data, token);
    }
    return false;
}
