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

static FORCEINLINE void WriteArgument(Queue* queue, byte* command, float* output, float value)
{
    u32 address;
    _addcarry_u32(0, u32(reinterpret_cast<u64>(command)), 8, &address);
    *reinterpret_cast<decltype(&T1_7B4FA0)*>(command) = T1_7B4FA0;
    _ReadWriteBarrier();
    unsigned offset = -address & 7;
    *reinterpret_cast<float**>(command + offset + 16) = output;
    *reinterpret_cast<float*>(command + offset + 24) = value;
    queue->block->used += offset + 32;
}

static FORCEINLINE void WriteArgument(Queue* queue, byte* command, int* output, int value)
{
    *reinterpret_cast<decltype(&T1_7B4FA0)*>(command) = T1_7B4FA0;
    u32 address;
    _addcarry_u32(0, u32(reinterpret_cast<u64>(command)), 8, &address);
    _ReadWriteBarrier();
    unsigned offset = -address & 7;
    *reinterpret_cast<int**>(command + offset + 16) = output;
    _ReadWriteBarrier();
    *reinterpret_cast<int*>(command + offset + 24) = value;
    queue->block->used += offset + 32;
}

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
    WriteArgument(queue, command, output, value);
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

// @decomp va=0x1407a4970 symbol=RuiSetBool_1407A4970 status=cleaned name=RuiSetBool subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetBool_1407A4970(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        ArgumentList args = {panel->instance, nullptr};
        const char* name = vm->args[2].stringObject + 0x40;
        int* output = static_cast<int*>(FindArgument_14D4109F0(&args, name, 0, 3));
        if (!output)
        {
            ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[3]);
            result = -1;
        }
        else
        {
            const Value& arg = vm->args[3];
            int value = arg.integer;
            SetArgument(panel, output, value);
            result = 0;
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

// @decomp va=0x1407a4ac0 symbol=RuiSetInt_1407A4AC0 status=cleaned name=RuiSetInt subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetInt_1407A4AC0(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        ArgumentList args = {panel->instance, nullptr};
        const char* name = vm->args[2].stringObject + 0x40;
        int* output = static_cast<int*>(FindArgument_14D4109F0(&args, name, 0, 4));
        if (!output)
        {
            ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[4]);
            result = -1;
        }
        else
        {
            const Value& arg = vm->args[3];
            int value = arg.type == 0x5000002 ? arg.integer : int(arg.number);
            SetArgument(panel, output, value);
            result = 0;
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

extern "C" void DestroyPanel_1407212C0(unsigned);

// @decomp va=0x140721eb0 symbol=DestroyNestedPanel_140721EB0 status=cleaned name=DestroyNestedPanel subsys=client_entities
extern "C" DECOMP_NOINLINE int DestroyNestedPanel_140721EB0(VM* vm, int silent)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    if (!panel)
        return -1;

    ArgumentList args;
    args.instance = panel->instance;
    memset(&args.data, 0, sizeof(args.data));
    const char* name = vm->args[2].stringObject + 0x40;
    unsigned* field = static_cast<unsigned*>(FindArgument_14D4109F0(&args, name, 0, 11));
    if (!field)
    {
        ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[11]);
        return -1;
    }
    if (*field == ~0u)
    {
        if (silent)
            return 0;
        ScriptError_1408DDB70("The nested RUI for arg \"%s\" in RUI \"%s\" was already destroyed.\n", panel->instance->definition->name, vm->args[2].stringObject + 0x40);
        return -1;
    }
    DestroyPanel_1407212C0(*field);
    *field = ~0u;
    return 0;
}
}
