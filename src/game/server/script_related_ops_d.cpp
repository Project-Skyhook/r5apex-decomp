#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace ServerScriptOps
{
extern const u8 entityType_1423A29D0[];
extern void* GetTypedEntity_141056980(VM*, Value*, const void*);
extern void Invoke_140CB5A50(void*);
extern void Invoke_140DDC7A0(void*);
extern void Invoke_140E48510(void*);

static FORCEINLINE int Finish(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}
using namespace ServerScriptOps;

// @decomp va=0x140d25040 symbol=SQ_Server_InvokeEntity_140D25040 status=cleaned name=sub_140d25040 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_InvokeEntity_140D25040(VM* v)
{
    Value obj = v->args[1];
    void* ent = GetTypedEntity_141056980(v, &obj, entityType_1423A29D0);
    Invoke_140CB5A50(ent);
    return Finish(v);
}

// @decomp va=0x140e60fe0 symbol=SQ_Server_InvokeEntity_140E60FE0 status=cleaned name=sub_140e60fe0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_InvokeEntity_140E60FE0(VM* v)
{
    Value obj = v->args[1];
    void* ent = GetTypedEntity_141056980(v, &obj, entityType_1423A29D0);
    Invoke_140DDC7A0(ent);
    return Finish(v);
}

// @decomp va=0x140e63850 symbol=SQ_Server_InvokeEntity_140E63850 status=cleaned name=sub_140e63850 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_InvokeEntity_140E63850(VM* v)
{
    Value obj = v->args[1];
    void* ent = GetTypedEntity_141056980(v, &obj, entityType_1423A29D0);
    Invoke_140E48510(ent);
    return Finish(v);
}
