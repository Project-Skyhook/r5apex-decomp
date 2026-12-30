#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct Definition { const char* name; };
struct Instance { Definition* definition; };
struct ArgumentList { Instance* instance; void* data; };
struct Panel
{
    byte pad[6];
    u8 group;
    byte flags;
    Instance* instance;
    void* reserved;
    bool deferred;
    byte padding[15];
};

struct Block { byte pad[12]; int used; };
struct Queue { byte pad[24]; Block* block; };

extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void* (*FindArgument_14D4109F0)(ArgumentList*, const char*, int, u8);
extern "C" const char* g_ArgumentTypeNames_141319FA0[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" Queue g_MainQueue_164713340;
extern "C" Queue g_DrawQueue_164713320;
extern "C" byte* Allocate_140437FB0(Queue*, int);
extern "C" byte* T1_7B4FA0(byte*);

template<class T>
static FORCEINLINE void SetArgument(Panel* panel, T* output, T value)
{
    if (!panel->deferred)
    {
        *output = value;
        return;
    }
    Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
    byte* command = Allocate_140437FB0(queue, 24);
    u32 address;
    _addcarry_u32(0, u32(reinterpret_cast<u64>(command)), 8, &address);
    *reinterpret_cast<decltype(&T1_7B4FA0)*>(command) = T1_7B4FA0;
    _ReadWriteBarrier();
    unsigned offset = -address & 7;
    *reinterpret_cast<T**>(command + offset + 16) = output;
    *reinterpret_cast<T*>(command + offset + 24) = value;
    queue->block->used += offset + 32;
}

// @decomp va=0x1407a51a0 symbol=RuiSetGameTime_1407A51A0 status=cleaned name=RuiSetGameTime subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetGameTime_1407A51A0(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        ArgumentList args = {panel->instance, nullptr};
        const char* name = vm->args[2].stringObject + 0x40;
        float* output = static_cast<float*>(FindArgument_14D4109F0(&args, name, 0, 9));
        if (!output)
        {
            ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[9]);
            result = -1;
        }
        else
        {
            result = 0;
            const Value& arg = vm->args[3];
            float value = arg.type == 0x5000004 ? arg.number : float(arg.integer);
            unsigned bits;
            memcpy(&bits, &value, sizeof(bits));
            if ((bits & 0x7f800000) == 0x7f800000)
            {
                ScriptError_1408DDB70("Tried to set a NAN.");
                result = -1;
            }
            else
                SetArgument(panel, output, value);
        }
    }
    else
        result = -1;
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
}
