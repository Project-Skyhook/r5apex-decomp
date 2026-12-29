// Server script index query.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" void Query_140C5B7D0(VM*, int, bool);
extern "C" int Query_140C5C720(VM*, int, bool);

static FORCEINLINE int ReadInteger(const Value& arg)
{
    int value;
    if (arg.type & 0x04000000)
        value = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return value;
}

// @decomp va=0x140c7fd60 symbol=ScriptIndexQuery_140C7FD60 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C7FD60(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    Query_140C5B7D0(vm, index, false);
    return Finish(vm, 1);
}

// @decomp va=0x140c7fdd0 symbol=ScriptIndexQuery_140C7FDD0 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C7FDD0(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    Query_140C5B7D0(vm, index, true);
    return Finish(vm, 1);
}

// @decomp va=0x140c80100 symbol=ScriptIndexQuery_140C80100 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C80100(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    return Finish(vm, Query_140C5C720(vm, index, false));
}

// @decomp va=0x140c80160 symbol=ScriptIndexQuery_140C80160 status=cleaned name=ScriptIndexQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptIndexQuery_140C80160(VM* vm)
{
    int index = ReadInteger(vm->args[1]);
    return Finish(vm, Query_140C5C720(vm, index, true));
}
