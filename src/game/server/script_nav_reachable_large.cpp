// Server script navmesh AI position reachability check.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptNavCheck
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE int Finish(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return result;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}

struct Entity;
extern "C" char g_entityClass_1423A29D0;
extern "C" Entity* ResolveEntity_141056980(VM*, Value*, void*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool Reachable_140EF9B70(Entity*, const void*, int);
}
using namespace ScriptNavCheck;

// @decomp va=0x140d25420 symbol=SQ_NavMesh_IsPosReachableForAI_140D25420 status=cleaned name=SQ_NavMesh_IsPosReachableForAI subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NavMesh_IsPosReachableForAI_140D25420(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    using IsAI = bool (*)(Entity*);
    bool reachable;
    if (!(*reinterpret_cast<IsAI**>(entity))[0x230 / 8](entity))
    {
        ReportError_1408DDB70("NavMesh_IsPosReachableForAI: invalid ai");
        reachable = false;
    }
    else
        reachable = Reachable_140EF9B70(entity, &args[2].extra, 0);
    PushBool_141061CD0(vm, reachable);
    return Finish(vm, 1);
}
