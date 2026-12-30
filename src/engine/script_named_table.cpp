#include "tier0/platform.h"
#include "vscript/script_reference.h"

namespace
{
using namespace ScriptNumeric;
struct Context
{
    void* methods;
    VM* vm;
};
extern "C" Context* g_Context_14D4151F0;
extern "C" Value* g_Receiver_141720528;
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void SQ_NewTable(VM*);
}

// @decomp va=0x140275750 symbol=Script_BeginNamedTable status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE VM* Script_BeginNamedTable(void*, void*, const char* name)
{
    VM* vm = g_Context_14D4151F0->vm;
    Value* receiver = g_Receiver_141720528;
    if (!receiver)
        return nullptr;

    PushReferenceCopy(vm, *receiver);

    PushReference(vm, g_Null_142348B20);
    PushString_141061A50(vm, name, -1);
    SQ_NewTable(vm);
    return vm;
}
