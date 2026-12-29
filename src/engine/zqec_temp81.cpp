#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    } *methods;
};

template<class T>
struct Memory
{
    T* data;
    size_t capacity;
    s64 growth;
};
struct Entry : Memory<char>
{
    size_t length;
    int flags;
};
struct Results : Memory<Entry>
{
    int count;
};
struct Finder
{
    struct Methods
    {
        void* reserved[2];
        void (*Find)(Finder*, const char*, const char*, Results*);
    } *methods;
};
extern "C" {
extern Allocator* g_Allocator_14D40B538;
Allocator* Create_140462930();
const char* GetEnvironment_1411BB8F0(const char*);
void Error_140464C60(const char*, ...);
int Remove_1411BB190(const char*);
}
template<class T>
static FORCEINLINE void Purge(Memory<T>& memory)
{
    if (memory.growth >= 0)
    {
        if (memory.data)
        {
            Allocator* heap = g_Allocator_14D40B538;
            T* data = memory.data;
            if (!heap)
            {
                heap = Create_140462930();
                data = memory.data;
                g_Allocator_14D40B538 = heap;
            }
            heap->methods->Free(heap, data);
            memory.data = nullptr;
        }
        memory.capacity = 0;
    }
}
}

// @decomp va=0x1401e19d0 symbol=RemoveTempFiles_1401E19D0 status=cleaned name=RemoveTempFiles_1401E19D0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveTempFiles_1401E19D0(Finder* self, const char* pattern)
{
    const char* folder = GetEnvironment_1411BB8F0("temp");
    if (!folder)
    {
        folder = GetEnvironment_1411BB8F0("tmp");
        if (!folder) return;
    }
    char path[260];
    char* p = path;
    while ((*p++ = *folder++) != 0) {}
    s64 length = strlen(path);
    if (length > 0 && path[length - 1] != '\\' && path[length - 1] != '/')
    {
        if (length + 1 >= 260)
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[length] = '\\';
        path[length + 1] = 0;
    }
    strcat(path, pattern);
    Results results;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&results), _mm_setzero_si128());
    results.growth = 0;
    results.count = 0;
    self->methods->Find(self, path, nullptr, &results);
    for (int i = 0; i < results.count; ++i)
    {
        Entry& entry = results.data[i];
        const char* name = "";
        if (entry.length) name = entry.data;
        Remove_1411BB190(name);
    }
    for (int i = results.count - 1; i >= 0; --i)
    {
        Entry& entry = results.data[i];
        entry.length = 0;
        Purge(entry);
    }
    results.count = 0;
    Purge(results);
    Purge(results);
}

