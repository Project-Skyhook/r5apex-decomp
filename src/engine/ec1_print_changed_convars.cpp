// Source Engine engine: PrintChangedConVars and PrintConVarsByFlag helpers.
#include "tier0/platform.h"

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


extern "C" void PrintConVarDescription_140470890(ConVar*);

// @decomp va=0x140213d10 symbol=PrintChangedConVars_140213D10 status=cleaned name=PrintChangedConVars subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintChangedConVars_140213D10()
{
    constexpr int developmentOnly = 2;
    constexpr int hidden = 16;
    ScopedIterator it = g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348);
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->isCommand(var) || var->methods->hasFlag(var, developmentOnly) || var->methods->hasFlag(var, hidden))
            continue;
        if (Compare_140466D30(var->parent->defaultValue, var->value()))
            PrintConVarDescription_140470890(var);
    }
}


namespace
{
struct CommandArgs
{
    int reserved;
    int argc;
    byte storage[0x408];
    const char* argv[2];
};

struct FlagName
{
    int mask;
    const char* name;
    const char* abbreviation;
};
extern "C" FlagName g_FlagNames_141716E60[16];
}

// @decomp va=0x140213ba0 symbol=PrintConVarsByFlag_140213BA0 status=cleaned name=PrintConVarsByFlag subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintConVarsByFlag_140213BA0(const CommandArgs* args)
{
    if (args->argc < 2)
        return;
    const char* name = args->argv[1];
    ScopedIterator it = g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348);
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->hasFlag(var, 2) || var->methods->hasFlag(var, 16))
            continue;
        // Walk the name field of each flag record.
        const auto* flag = reinterpret_cast<const byte*>(&g_FlagNames_141716E60) + offsetof(FlagName, name);
        s64 remaining = 16;
        do
        {
            const int mask = *reinterpret_cast<const int*>(flag - offsetof(FlagName, name));
            if (var->methods->hasFlag(var, mask) && Compare_140466D30(*reinterpret_cast<const char* const*>(flag), name) == 0)
                PrintConVarDescription_140470890(var);
            flag += sizeof(FlagName);
        } while (--remaining);
    }
}

