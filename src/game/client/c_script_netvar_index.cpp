#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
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
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" const char* Ent_DebugName_1407DC230(void*);
extern "C" int FindVar_1408894E0(const char*, const char*, int, int, void*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long g_MainThread_1641E443C;
extern "C" int g_Top_14D4EE8B8[2];
extern "C" void* g_Stack_14D4EE8B8[2][512];
extern "C" void* g_MainVM_14D4D9700;
extern "C" void* g_WorkerVM_14D4EA680;
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void* GetVM()
{
    unsigned index = GetCurrentThreadId() != g_MainThread_1641E443C;
    int top = g_Top_14D4EE8B8[index];
    if (top)
    {
        void* vm = g_Stack_14D4EE8B8[index][top];
        if (vm)
            return vm;
    }
    return index == 0 ? g_MainVM_14D4D9700 : g_WorkerVM_14D4EA680;
}

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = *reinterpret_cast<const char* const*>(arg->stringObject + 0x38);
    return true;
}
}

// @decomp va=0x1407dcaa0 symbol=GetScriptNetVarIndex status=cleaned subsys=animation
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
