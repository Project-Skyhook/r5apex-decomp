#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: AbilityBinding_getKey, AbilityBinding_getDisplayName.
// ---------------------------------------------------------------------------

struct AbilityBindings;
struct AbilityBindingsVTable
{
    void* reserved[53];
    const char* (*getKey)(AbilityBindings*, int, int, int);
    const char* (*getDisplayName)(AbilityBindings*, int, int, int);
    int (*getCount)(AbilityBindings*);
};
struct AbilityBindings
{
    AbilityBindingsVTable* vtable;
};

extern "C" AbilityBindings g_bindings_1422D0710;
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x14067b680 symbol=AbilityBinding_getKey status=cleaned name=AbilityBinding_getKey subsys=client_entities
extern "C" const char* AbilityBinding_getKey(void*, int index, int type)
{
    AbilityBindings* bindings = &g_bindings_1422D0710;
    if (index < 0 || index >= bindings->vtable->getCount(bindings))
    {
        ScriptError_1408DDB70("Invalid ability binding index %d", index);
        return "";
    }
    if (type < 0 || type > 1)
    {
        ScriptError_1408DDB70("Invalid key bind type.");
        return "";
    }
    return bindings->vtable->getKey(bindings, 0, index, type);
}

// @decomp va=0x14067b720 symbol=AbilityBinding_getDisplayName status=cleaned name=AbilityBinding_getDisplayName subsys=client_entities
extern "C" const char* AbilityBinding_getDisplayName(void*, int index, int type)
{
    AbilityBindings* bindings = &g_bindings_1422D0710;
    if (index < 0 || index >= bindings->vtable->getCount(bindings))
    {
        ScriptError_1408DDB70("Invalid ability binding index %d", index);
        return "";
    }
    if (type < 0 || type > 1)
    {
        ScriptError_1408DDB70("Invalid key bind type.");
        return "";
    }
    return bindings->vtable->getDisplayName(bindings, 0, index, type);
}
