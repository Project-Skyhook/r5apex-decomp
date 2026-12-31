#include "vscript/script_instance.h"

namespace ClientRuiCurvature
{
using namespace ScriptBinding;

struct Topology
{
    int handle;
    byte reserved[2];
    bool deferred;
    byte pad[0x29];
    int type;
    float start, end, angle;
    byte data[0x30];
    float radius;
};

extern "C" Topology* CreateTopology_140720B40(const float*, const float*, const float*);
extern "C" bool CheckAngles_140720CB0(float, float, float);

static FORCEINLINE float Number(const Value& arg)
{
    return arg.type == 0x5000004 ? arg.number : float(arg.integer);
}

static FORCEINLINE int FinishUi(VM* vm, int result)
{
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

static FORCEINLINE int Create(VM* vm)
{
    Value* args = vm->args;
    const float* origin = reinterpret_cast<const float*>(args + 1) + 1;
    const float* right = reinterpret_cast<const float*>(args + 2) + 1;
    const float* down = reinterpret_cast<const float*>(args + 3) + 1;
    float radius = Number(args[4]);
    float start = Number(args[5]);
    float end = Number(args[6]);
    float angle = Number(args[7]);
    Topology* topo = CreateTopology_140720B40(origin, right, down);
    if (!topo)
        return -1;
    if (!CheckAngles_140720CB0(start, end, angle))
        return -1;
    topo->radius = radius;
    topo->type = 3;
    static_cast<volatile Topology*>(topo)->start = start / 360.f;
    static_cast<volatile Topology*>(topo)->end = end / 360.f;
    topo->angle = angle / 360.f;
    const auto handle = static_cast<u32>(static_cast<volatile Topology*>(topo)->handle);
    sq_pushuserpointer(vm, reinterpret_cast<void*>(static_cast<uintptr_t>(handle)));
    return 1;
}

// @decomp va=0x1407a3cd0 symbol=CreateCurvedTopology_1407A3CD0 status=cleaned name=CreateCurvedTopology subsys=client_entities
extern "C" DECOMP_NOINLINE int CreateCurvedTopology_1407A3CD0(VM* vm)
{
    return FinishUi(vm, Create(vm));
}
}
