#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RuiDestroy, UpdateTopology, SetPanelVectorArg.
// ---------------------------------------------------------------------------

namespace ClientRuiTopology
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Topology
{
    u8 index;
    byte reserved[11];
    Vector origin, right, down;
};
struct Panel
{
    void* reserved;
    byte* instance;
    byte padding[9];
    u8 flags;
    u16 unused;
    int argument;
    u64 data;
};
struct ArgumentList { byte* instance; void* data; };

extern "C" Topology* GetTopology_140720DC0(VM*, int);
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void DestroyPanel_1407212C0(unsigned);
extern "C" Panel g_Panels_1646E4680[];
extern "C" const char g_NestedRuiError_141408C90[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" u64 g_DirtyTopologies_1647132A0[];
extern "C" int (*FindIndex_14D4109F8)(ArgumentList*, const char*, int, u8);

static FORCEINLINE int FinishUI(VM* vm, int result)
{
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

static FORCEINLINE int Destroy(VM* vm, int mode)
{
    unsigned handle = GetPanelHandle_140720A20(vm, mode);
    if (handle == ~0u)
        return -1;
    if (handle != ~1u)
    {
        if (g_Panels_1646E4680[handle & 0xfff].instance[0x4a])
        {
            ScriptError_1408DDB70(g_NestedRuiError_141408C90);
            return -1;
        }
        DestroyPanel_1407212C0(handle);
    }
    return 0;
}

// @decomp va=0x1407a4560 symbol=RuiDestroy_1407A4560 status=cleaned name=RuiDestroy subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiDestroy_1407A4560(VM* vm)
{
    return FinishUI(vm, Destroy(vm, 0));
}

// @decomp va=0x1407a45e0 symbol=RuiDestroy_1407A45E0 status=cleaned name=RuiDestroy subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiDestroy_1407A45E0(VM* vm)
{
    return FinishUI(vm, Destroy(vm, 1));
}

// @decomp va=0x1407a4000 symbol=UpdateTopology_1407A4000 status=cleaned name=UpdateTopology subsys=client_entities
extern "C" DECOMP_NOINLINE int UpdateTopology_1407A4000(VM* vm)
{
    Topology* topo = GetTopology_140720DC0(vm, 1);
    int result;
    if (!topo)
        result = -1;
    else
    {
        byte* args = reinterpret_cast<byte*>(vm->args);
        topo->origin = *reinterpret_cast<Vector*>(args + 0x24);
        topo->right = *reinterpret_cast<Vector*>(args + 0x34);
        topo->down = *reinterpret_cast<Vector*>(args + 0x44);
        g_DirtyTopologies_1647132A0[topo->index >> 6] |= 1ull << (topo->index & 63);
        result = 0;
    }
    return FinishUI(vm, result);
}

// @decomp va=0x1407a5730 symbol=SetPanelVectorArg_1407A5730 status=cleaned name=SetPanelVectorArg subsys=client_entities
extern "C" DECOMP_NOINLINE int SetPanelVectorArg_1407A5730(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        result = 0;
        if (vm->args[2].integer)
        {
            const char* name = vm->args[3].stringObject + 0x40;
            ArgumentList args = {panel->instance, nullptr};
            panel->argument = FindIndex_14D4109F8(&args, name, 0, 7);
            if (panel->argument == -1)
            {
                ScriptError_1408DDB70("Couldn't find the variable '%s'", name);
                result = -1;
            }
        }
        else
            panel->argument = -1;
    }
    else
        result = -1;
    return FinishUI(vm, result);
}
}
