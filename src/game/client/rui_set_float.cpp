#include <string.h>
#include "vscript/script_numeric.h"

namespace ClientRuiFloat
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
extern "C" const char* g_ArgumentTypeNames_141319FA0[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" Queue g_MainQueue_164713340;
extern "C" Queue g_DrawQueue_164713320;
extern "C" byte* Allocate_140437FB0(Queue*, int);
extern "C" byte* Stream_ReadRecord_7B4FC0(byte*);
extern "C" int (*FindIndex_14D4109F8)(ArgumentList*, const char*, int, u8);
extern "C" void SetFloat_1407221C0(float, Panel*, ArgumentList, int, float);

static FORCEINLINE void StoreFloat(Panel* panel, const ArgumentList& args, int index, float value)
{
    if (!panel->deferred)
    {
        // The setter ignores the first argument. The descriptor copy already occupies XMM0.
        float unused = _mm_cvtss_f32(_mm_loadu_ps(reinterpret_cast<const float*>(&args)));
        SetFloat_1407221C0(unused, panel, args, index, value);
        return;
    }
    Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
    ArgumentList copy = args;
    byte* command = Allocate_140437FB0(queue, 40);
    *reinterpret_cast<decltype(&Stream_ReadRecord_7B4FC0)*>(command) = Stream_ReadRecord_7B4FC0;
    command += 8;
    unsigned offset = -reinterpret_cast<u64>(command) & 7;
    byte* data = command + offset;
    *reinterpret_cast<Panel* volatile*>(data + 8) = panel;
    *reinterpret_cast<volatile int*>(data + 32) = index;
    *reinterpret_cast<ArgumentList*>(data + 16) = copy;
    *reinterpret_cast<volatile float*>(data + 36) = value;
    queue->block->used += offset + 48;
}

// @decomp va=0x1407a4c20 symbol=RuiSetFloat_1407A4C20 status=cleaned name=RuiSetFloat subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetFloat_1407A4C20(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        ArgumentList args = {panel->instance, nullptr};
        const char* name = vm->args[2].stringObject + 0x40;
        int output = FindIndex_14D4109F8(&args, name, 0, 5);
        if (output == -1)
        {
            ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[5]);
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
                StoreFloat(panel, args, output, value);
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
