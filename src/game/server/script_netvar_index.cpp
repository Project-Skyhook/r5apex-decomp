#include "game/shared/script_netvar_lookup.h"

using namespace ScriptNetVars;

extern "C" int FindGlobalVar_140C18A70(const char*, const char*, int, int, void*);
extern "C" void* g_GlobalVars_1695075E8;

// @decomp va=0x140c197b0 size=331 symbol=GetGlobalNetVarIndex_140C197B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetGlobalNetVarIndex_140C197B0(const char* name, int* out)
{
    void* script = GetVM();
    VM* root = reinterpret_cast<VM**>(script)[1];
    VM* vm = *reinterpret_cast<VM**>(root->shared->pad + 0x4250);
    const char* key;
    Value type;
    StringAt(vm, 1, key, type);
    *out = FindGlobalVar_140C18A70(name, key, 0, -1, nullptr);
    if (*out < 0)
        return false;
    if (!g_GlobalVars_1695075E8)
    {
        ScriptError_1408DDB70("Cannot use global net vars before entity creation");
        return false;
    }
    return true;
}

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[93];
        bool (*IsPlayer)(Entity*);
        void* pad[165];
        int (*ScriptType)(Entity*);
    }* methods;
};
extern "C" const char* Ent_DebugName_140B61E30(void*);
}

// @decomp va=0x140b62790 size=395 symbol=GetServerScriptNetVarIndex status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE int GetServerScriptNetVarIndex(Entity* self, const char* name)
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
            ScriptError_1408DDB70("This entity (%s) does not support script net vars", Ent_DebugName_140B61E30(self));
        return -1;
    }
    return FindGlobalVar_140C18A70(name, key, index, -1, nullptr);
}
