// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Key
{
    byte reserved[3];
    byte low;
    byte pad[36];
    byte type;
    byte pad29;
    u16 high;
    Key* next;
    Key* child;
};
extern "C" Key* g_Root_166EEDFB8;
static FORCEINLINE Key* Active(Key* key)
{
    while (key && key->type)
        key = key->next;
    return key;
}
struct System
{
    struct Methods { void* pad[4]; const char* (*Get)(System*, int); }* methods;
};
extern "C" System g_System_141F105C0;
}

// @decomp va=0x140278100 symbol=KeyValues_GetSectionName status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE const char* KeyValues_GetSectionName(int index)
{
    int i = 0;
    Key* key = Active(g_Root_166EEDFB8 ? g_Root_166EEDFB8->child : nullptr);
    while (key)
    {
        if (i == index)
            return key ? g_System_141F105C0.methods->Get(&g_System_141F105C0, (key->high << 8) | key->low) : "";
        key = key ? Active(key->next) : nullptr;
        ++i;
    }
    return nullptr;
}
