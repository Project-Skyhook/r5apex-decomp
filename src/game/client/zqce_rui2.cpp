// Client UI: script binding that sets a float2 argument on an RUI panel.
// @decomp-ltcg
extern "C" __declspec(selectany) int _fltused = 0x9875;
#include "vscript/script_numeric.h"

namespace ClientPairRui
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
struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
extern "C" byte* Apply_1407B5000(byte*);
extern "C" byte* Apply_1407B5030(byte*);

static FORCEINLINE bool Invalid(const float& value)
{
    return (*reinterpret_cast<const u32*>(&value) & 0x7f800000) == 0x7f800000;
}

// @decomp va=0x1407a4df0 symbol=RuiSetFloat2_1407A4DF0 status=cleaned name=RuiSetFloat2 subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetFloat2_1407A4DF0(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        ArgumentList args = {panel->instance, nullptr};
        const char* name = vm->args[2].stringObject + 0x40;
        Vector2* output = static_cast<Vector2*>(FindArgument_14D4109F0(&args, name, 0, 6));
        if (!output)
        {
            ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[6]);
            result = -1;
        }
        else
        {
            result = 0;
            const auto& value = *reinterpret_cast<const Vector3*>(reinterpret_cast<const byte*>(&vm->args[3]) + 4);
            if (Invalid(value.x) || Invalid(value.y))
            {
                ScriptError_1408DDB70("Tried to set a NAN.");
                result = -1;
            }
            else if (!panel->deferred)
            {
                Vector2 copy = {value.x, value.y};
                *reinterpret_cast<u64*>(output) = *reinterpret_cast<u64*>(&copy);
            }
            else
            {
                Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
                float x = value.x;
                float y = value.y;
                byte* command = Allocate_140437FB0(queue, 24);
                u32 address;
                _addcarry_u32(0, u32(reinterpret_cast<u64>(command)), 8, &address);
                *reinterpret_cast<decltype(&Apply_1407B5000)*>(command) = Apply_1407B5000;
                _WriteBarrier();
                unsigned offset = -address & 7;
                byte* data = command + offset + 8;
                *reinterpret_cast<float*>(data + 16) = x;
                *reinterpret_cast<float*>(data + 20) = y;
                *reinterpret_cast<Vector2**>(data + 8) = output;
                queue->block->used += offset + 32;
            }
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
