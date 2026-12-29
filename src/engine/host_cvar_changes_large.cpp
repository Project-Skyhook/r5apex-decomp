// Source Engine: Exports modified ConVars matching flag mask 0x2000 into a config list.

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct ConVar
{
    struct Methods
    {
        void* pad;
        bool (*isCommand)(ConVar*);
        bool (*hasFlag)(ConVar*, int);
        void* reserved[3];
        const char* (*name)(ConVar*);
    }* methods;
    u8 reserved[0x30];
    int flags;
    int pad;
    struct ValueMethods
    {
        void* pad[5];
        const char* (*name)(ValueMethods**);
        void* reserved;
        int (*slot)(ValueMethods**);
    }* valueMethods;
    ConVar* parent;
    const char* defaultValue;
    const char* currentValue;

    const char* value() const
    {
        if (flags & 0x1000)
            return "FCVAR_NEVER_AS_STRING";
        const char* str = parent->currentValue;
        return str ? str : "";
    }
};
struct Iterator
{
    struct Methods
    {
        void (*first)(Iterator*);
        void (*next)(Iterator*);
        bool (*valid)(Iterator*);
        ConVar* (*get)(Iterator*);
        void (*destroy)(Iterator*, int);
    }* methods;
};
struct ScopedIterator
{
    Iterator* it;
    ScopedIterator(Iterator* p) : it(p) {}
    ~ScopedIterator() { it->methods->destroy(it, 1); }
    Iterator* operator->() const { return it; }
    operator Iterator*() const { return it; }
};
struct CvarSystem
{
    struct Methods
    {
        void* pad[41];
        Iterator* (*createIterator)(CvarSystem*);
    }* methods;
};
}

extern "C" CvarSystem* g_cvars_14D40B348;
extern "C" int Compare_140466D30(const char*, const char*);


static FORCEINLINE void CopyText(char* out, const char* in, int capacity)
{
    strncpy(out, in, capacity);
    out[capacity - 1] = 0;
}
struct ConfigEntry
{
    char name[260];
    char value[260];
};
struct ConfigList
{
    u8 reserved[24];
    int count;
};
extern "C" const char* FormatValue_140230190(const char*);
extern "C" void AddConfigEntry_140222610(ConfigList*, const ConfigEntry*);
extern "C" void Report_140295820(const char*, ...);

extern "C" int CountConVars_1402302E0(int, bool);

// @decomp va=0x1402305a0 symbol=ExportChangedConVars_1402305A0 status=cleaned name=ExportChangedConVars_1402305A0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ExportChangedConVars_1402305A0(ConfigList* list)
{
    const int mask = 0x2000;
    int count = CountConVars_1402302E0(mask, true);
    if (count <= 0)
        return;
    if (count > 255)
    {
        Report_140295820("Engine only supports 255 ConVars marked %i\n", mask);
        return;
    }
    ScopedIterator it = g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348);
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->isCommand(var) || !var->methods->hasFlag(var, mask))
            continue;
        if (!Compare_140466D30(var->parent->defaultValue, var->value()))
            continue;

        ConfigEntry entry;
        CopyText(entry.name, var->methods->name(var), sizeof(entry.name));
        CopyText(entry.value, FormatValue_140230190(var->value()), sizeof(entry.value));
        AddConfigEntry_140222610(list, &entry);
    }
}
