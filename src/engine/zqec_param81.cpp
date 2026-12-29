#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct CommandLine
{
    struct Methods
    {
        void* reserved[5];
        void (*Remove)(CommandLine*, const char*);
    } *methods;
    char* text;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        char* (*Alloc)(Allocator*, size_t);
        void* gap[3];
        void (*Free)(Allocator*, void*);
    } *methods;
};
extern "C" {
extern byte g_CommandLock_1641E4400[];
extern Allocator* g_Allocator_14D40B538;
Allocator* Create_140462930();
__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
const char* Find_14119E744(const char*, int);
void Rebuild_14045DF30(CommandLine*);
}
static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* heap = g_Allocator_14D40B538;
    if (!heap)
        g_Allocator_14D40B538 = heap = Create_140462930();
    return heap;
}
static FORCEINLINE char* NewBuffer(size_t size)
{
    Allocator* heap = GetAllocator();
    return heap->methods->Alloc(heap, size);
}
}

// @decomp va=0x14045dab0 symbol=AppendParameter_14045DAB0 status=cleaned name=AppendParameter_14045DAB0 subsys=engine_core
extern "C" DECOMP_NOINLINE void AppendParameter_14045DAB0(CommandLine* self, const char* name, const char* value)
{
    EnterCriticalSection(g_CommandLock_1641E4400);
    value = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(value))));
    bool quote = false;
    size_t length = strlen(name);
    if (value)
    {
        quote = Find_14119E744(value, ' ') != nullptr;
        if (quote) length += 2;
        length += strlen(value) + 1;
    }
    ++length;
    if (!self->text)
    {
        self->text = NewBuffer(length + 2);
        strcpy(self->text, "* ");
        strcat(self->text, name);
        if (value)
        {
            strcat(self->text, " ");
            if (quote) strcat(self->text, "\"");
            strcat(self->text, value);
            if (quote) strcat(self->text, "\"");
        }
    }
    else
    {
        self->methods->Remove(self, name);
        size_t previous = strlen(self->text);
        size_t total = previous + length;
        size_t capacity = total + 2;
        char* buffer = NewBuffer(capacity);
        memset(buffer, 0, capacity);
        strcpy(buffer, self->text);
        strcat(buffer, " ");
        strcat(buffer, name);
        if (value)
        {
            strcat(buffer, " ");
            if (quote) strcat(buffer, "\"");
            strcat(buffer, value);
            if (quote) strcat(buffer, "\"");
        }
        char* old = self->text;
        Allocator* heap = GetAllocator();
        heap->methods->Free(heap, old);
        self->text = buffer;
    }
    Rebuild_14045DF30(self);
    LeaveCriticalSection(g_CommandLock_1641E4400);
}

