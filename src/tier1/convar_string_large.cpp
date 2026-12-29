// Source Engine tier1: CEmptyConVar::ChangeStringValue implementation.
#include <malloc.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
using Callback = void (*)(void*, const char*, float, void*);
struct Change
{
    Callback function;
    void* context;
};
struct Callbacks
{
    Change* data;
    size_t capacity, grow;
    int count;

    FORCEINLINE int Find(const Change& change) const
    {
        for (int i = 0; i < count; ++i)
            if (data[i].function == change.function && data[i].context == change.context)
                return i;
        return -1;
    }
};
struct ConVar
{
    struct Methods
    {
        void* prefix[2];
        bool (*HasFlags)(ConVar*, unsigned);
        void* gap[15];
        void (*Update)(ConVar*, const char*);
        bool (*Clamp)(ConVar*, float&);
        void (*ChangeString)(ConVar*, const char*, float);
    }* methods;
    byte base[48];
    unsigned flags;
    void* variable;
    ConVar* parent;
    const char* defaultValue;
    char* value;
    ptrdiff_t length;
    float number;
    union { int integer; byte color[4]; };
    byte limits[16];
    Callbacks changes;
};
static_assert(offsetof(ConVar, changes) == 0x80, "Callback list offset");
struct Registry
{
    struct Methods
    {
        void* prefix[23];
        void (*CallGlobalChangeCallbacks)(Registry*, ConVar*, const char*, float);
        void* gap[11];
        bool (*Allowed)(Registry*);
        void* reserved[2];
        void (*Queue)(Registry*, ConVar*, const char*);
    }* methods;
};
extern "C" Registry* g_Cvar_14D40B348;
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
extern "C" void* Copy_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1404701a0 symbol=ChangeStringValue_1404701A0 status=cleaned name=CEmptyConVar::ChangeStringValue subsys=engine_core
extern "C" DECOMP_NOINLINE void ChangeStringValue_1404701A0(ConVar* var, const char* text, float oldNumber)
{
    char* previous = static_cast<char*>(_alloca((var->length + 15) & ~size_t(15)));
    Copy_14119E100(previous, var->value, var->length);
    ptrdiff_t length = strlen(text) + 1;
    if (length > var->length)
    {
        char* old = var->value;
        if (old)
            MemAlloc()->Free(old);
        var->value = static_cast<char*>(MemAlloc()->Alloc(length));
        var->length = length;
    }
    Copy_14119E100(var->value, text, length);
    for (int i = 0; i < var->changes.count; ++i)
    {
        var->changes.data[i].function(&var->variable, previous, oldNumber, var->changes.data[i].context);
    }
    if (g_Cvar_14D40B348)
        g_Cvar_14D40B348->methods->CallGlobalChangeCallbacks(g_Cvar_14D40B348, var, previous, oldNumber);
}
