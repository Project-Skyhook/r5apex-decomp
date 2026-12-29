// Source Engine tier1: ConVar__RemoveChangeCallback implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
using ChangeFn = void (*)(void*, const char*, float, void*);

struct Callback
{
    ChangeFn fn;
    void* context;
};

struct CallbackList
{
    Callback* entries;
    ptrdiff_t capacity, grow;
    int count;

    FORCEINLINE int Find(const Callback& item) const
    {
        for (int i = 0; i < count; ++i)
            if (entries[i].fn == item.fn && entries[i].context == item.context)
                return i;
        return -1;
    }
};

struct Variable
{
    byte base[0x40];
    void* interfaceTable;
    Variable* parent;
    const char* defaultValue;
    const char* value;
    ptrdiff_t length;
    float number;
    byte limits[20];
    CallbackList callbacks;
};

extern "C" int AppendCallback_1403455A0(CallbackList*, const Callback*);
}

// @decomp va=0x14046fe00 symbol=ConVar_RemoveChangeCallback status=cleaned name=ConVar__RemoveChangeCallback subsys=engine_core
extern "C" DECOMP_NOINLINE void ConVar_RemoveChangeCallback(Variable* var, ChangeFn fn, void* context)
{
    CallbackList& list = var->parent->callbacks;
    int i = list.Find({fn, context});
    if (i != -1)
    {
        ptrdiff_t remaining = list.count - i - 1;
        if (remaining > 0)
            memmove(list.entries + i, list.entries + (i + 1), remaining * sizeof(Callback));
        --list.count;
    }
}
