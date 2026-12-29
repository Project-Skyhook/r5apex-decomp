// Source Engine: Counts and exports ConVars matching specified FCVAR flag masks into config lists.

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

// @decomp va=0x1402302e0 symbol=CountConVars_1402302E0 status=cleaned name=CountConVars_1402302E0 subsys=engine_core
extern "C" DECOMP_NOINLINE int CountConVars_1402302E0(int mask, bool changedOnly)
{
    int count = 0;
    ScopedIterator it = g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348);
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->isCommand(var) || !var->methods->hasFlag(var, mask))
            continue;
        if (changedOnly && !Compare_140466D30(var->parent->defaultValue, var->value()))
            continue;
        ++count;
    }
    return count;
}

// @decomp va=0x1402303e0 symbol=ExportConVars_1402303E0 status=cleaned name=ExportConVars_1402303E0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ExportConVars_1402303E0(void*, ConfigList* list, void*, bool highFlag)
{
    int mask = highFlag ? int(0x80000000) : 0x200;
    if (CountConVars_1402302E0(mask, false) <= 0)
        return;
    ScopedIterator it = g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348);
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->isCommand(var) || !var->methods->hasFlag(var, mask))
            continue;
        if (var->methods->hasFlag(var, 0) || var->valueMethods->slot(&var->valueMethods))
            continue;

        ConfigEntry entry;
        CopyText(entry.name, var->valueMethods->name(&var->valueMethods), sizeof(entry.name));
        CopyText(entry.value, FormatValue_140230190(var->value()), sizeof(entry.value));
        AddConfigEntry_140222610(list, &entry);
    }
    if (list->count > 255)
        Report_140295820("Engine only supports 255 ConVars marked %i\n", 0x200);
}
