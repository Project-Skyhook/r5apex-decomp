#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VecMemAllocEC3* g_Allocator_14D40B538;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

namespace
{
struct String
{
    char* data;
    ptrdiff_t capacity, grow, size;
};

struct Suggestions
{
    String* entries;
    ptrdiff_t capacity, grow;
    int count;
};

struct Completion
{
    virtual int Suggest(const char*, Suggestions*) = 0;
};

struct Command
{
    byte fields[0x58];
    union
    {
        Completion* provider;
        int (*callback)(const char*, char (*)[128]);
    };
    byte flags;
};

extern "C" void SetBytes_14047FA30(String*, const char*, size_t);
extern "C" void Grow_1401E2C00(Suggestions*);

static FORCEINLINE void Assign(String* entry, const char* text)
{
    SetBytes_14047FA30(entry, text, text ? strlen(text) + 1 : 0);
}
}

// @decomp va=0x14046f8c0 symbol=ConCommand_AutoCompleteSuggest status=cleaned name=ConCommand::AutoCompleteSuggest subsys=engine_core
extern "C" DECOMP_NOINLINE int ConCommand_AutoCompleteSuggest(Command* cmd, const char* partial, Suggestions* result)
{
    if (cmd->flags & 4)
    {
        if (!cmd->provider)
            return 0;
        return cmd->provider->Suggest(partial, result);
    }
    if (!cmd->callback)
        return 0;
    char commands[128][128];
    int matches = cmd->callback(partial, commands);
    for (int i = 0; i < matches; ++i)
    {
        String temp;
        temp.data = nullptr;
        temp.capacity = 0;
        temp.grow = 0;
        temp.size = 0;
        Assign(&temp, commands[i]);
        int index = result->count;
        Grow_1401E2C00(result);
        String* dest = result->entries + index;
        char* data = temp.data;
        dest->data = nullptr;
        dest->capacity = 0;
        dest->grow = 0;
        dest->size = 0;
        const char* value;
        if (!temp.size)
        {
            value = "";
        }
        else
        {
            value = data;
        }
        Assign(dest, value);
        if (temp.grow >= 0 && data)
            VecAllocEC3()->Free(data);
    }
    return matches;
}
