// @decomp-ltcg
// Server script binding querying an integer field from an interned name lookup.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" byte g_names_1657893A8[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" byte* LookupImpl(const char*);

static DECOMP_NOINLINE byte* Lookup_140CA3550(void*, const char* key)
{
    return LookupImpl(key);
}

// @decomp va=0x140d25150 symbol=Script_LookupNameInt_140D25150 status=cleaned name=sub_140d25150 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_LookupNameInt_140D25150(VM* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->args[1].object) + 0x40;
    const char* key = Intern_14047BD30(g_names_1657893A8, name);
    if (!key || !*key)
        key = nullptr;
    byte* entry = Lookup_140CA3550(g_names_1657893A8, key);
    int value = entry ? *reinterpret_cast<int*>(entry + 0x50) : 0;
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x5000002;
    return Push(vm, result);
}
