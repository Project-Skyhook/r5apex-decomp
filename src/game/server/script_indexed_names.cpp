// Server script bindings reading indexed name strings.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

template<float (*Read)(void*, int, const char*)>
static FORCEINLINE int ReadIndexedName(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const char* name = vm->args[2].stringObject + 0x40;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000004;
    result.number = Read(entity, index, name);
    return Push(vm, result);
}

extern "C" float ReadValue_140E176C0(void*, int, const char*);

// @decomp va=0x140e66fc0 symbol=Script_IndexedName_140E66FC0 status=cleaned name=Script_IndexedName_140E66FC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_IndexedName_140E66FC0(VM* vm)
{
    return ReadIndexedName<ReadValue_140E176C0>(vm);
}

extern "C" float ReadValue_140E17640(void*, int, const char*);

// @decomp va=0x140e67090 symbol=Script_IndexedName_140E67090 status=cleaned name=Script_IndexedName_140E67090 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_IndexedName_140E67090(VM* vm)
{
    return ReadIndexedName<ReadValue_140E17640>(vm);
}

extern "C" float ReadValue_140E175C0(void*, int, const char*);

// @decomp va=0x140e67160 symbol=Script_IndexedName_140E67160 status=cleaned name=Script_IndexedName_140E67160 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_IndexedName_140E67160(VM* vm)
{
    return ReadIndexedName<ReadValue_140E175C0>(vm);
}

extern "C" float ReadValue_140E17540(void*, int, const char*);

// @decomp va=0x140e67230 symbol=Script_IndexedName_140E67230 status=cleaned name=Script_IndexedName_140E67230 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_IndexedName_140E67230(VM* vm)
{
    return ReadIndexedName<ReadValue_140E17540>(vm);
}
