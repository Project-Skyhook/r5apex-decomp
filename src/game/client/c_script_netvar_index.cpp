#include "game/shared/script_netvar_lookup.h"

using namespace ScriptNetVars;

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[151];
        bool (*IsPlayer)(Entity*);
        void* pad[66];
        int (*ScriptType)(Entity*);
    }* methods;
};
extern "C" const char* Ent_DebugName_1407DC230(void*);
extern "C" int FindVar_1408894E0(const char*, const char*, int, int, void*);
}

// @decomp va=0x1407dcaa0 size=395 symbol=GetScriptNetVarIndex status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE int GetScriptNetVarIndex(Entity* self, const char* name)
{
    void* script = GetVM();
    VM* root = reinterpret_cast<VM**>(script)[1];
    VM* vm = *reinterpret_cast<VM**>(root->shared->pad + 0x4250);
    // The second argument must be a string. A script type error leaves key unset.
    const char* key;
    Value type;
    StringAt(vm, 1, key, type);
    int index = self->methods->ScriptType(self);
    if (index < 0)
    {
        if (self->methods->IsPlayer(self))
            ScriptError_1408DDB70("Player scripted net vars may only be accessed with SetPlayerNet* functions");
        else
            ScriptError_1408DDB70("This entity (%s) does not support script net vars", Ent_DebugName_1407DC230(self));
        return -1;
    }
    return FindVar_1408894E0(name, key, index, -1, nullptr);
}

extern "C" void* g_GlobalVars_16859E480;

// @decomp va=0x14088adf0 size=331 symbol=GetGlobalNetVarIndex_14088ADF0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetGlobalNetVarIndex_14088ADF0(const char* name, int* out)
{
    void* script = GetVM();
    VM* root = reinterpret_cast<VM**>(script)[1];
    VM* vm = *reinterpret_cast<VM**>(root->shared->pad + 0x4250);
    // The second argument must be a string. A script type error leaves key unset.
    const char* key;
    Value type;
    StringAt(vm, 1, key, type);
    *out = FindVar_1408894E0(name, key, 0, -1, nullptr);
    if (*out < 0)
        return false;
    if (!g_GlobalVars_16859E480)
    {
        ScriptError_1408DDB70("Cannot use global net vars before entity creation");
        return false;
    }
    return true;
}
