#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RuiSetFloat4.
// ---------------------------------------------------------------------------

namespace ClientRuiFloat4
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

struct Vector3 { float x, y, z; };
struct Vector4 { float x, y, z, w; };

extern "C" byte* Apply_1407B5060(byte*);

static FORCEINLINE bool Invalid(const float& value)
{
    return (*reinterpret_cast<const u32*>(&value) & 0x7f800000) == 0x7f800000;
}

// @decomp va=0x140722290 symbol=RuiSetFloat4_140722290 status=cleaned name=RuiSetFloat4 subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetFloat4_140722290(VM* vm)
{
    const unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    if (!panel)
        return -1;

    ArgumentList args = {panel->instance, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)))};
    const char* name = vm->args[2].stringObject;
    Vector4* output = static_cast<Vector4*>(FindArgument_14D4109F0(&args, name + 0x40, 0, 8));
    if (!output)
    {
        ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name + 0x40, g_ArgumentTypeNames_141319FA0[8]);
        return -1;
    }

    const Value* slots = vm->args;
    const float w = slots[4].type == 0x5000004 ? slots[4].number : static_cast<float>(slots[4].integer);
    const auto& input = *reinterpret_cast<const Vector3*>(reinterpret_cast<const byte*>(&slots[3]) + 4);
    if (Invalid(input.x) || Invalid(input.y) || Invalid(input.z) || Invalid(w))
    {
        ScriptError_1408DDB70("Tried to set a NAN.");
        return -1;
    }

    if (!panel->deferred)
    {
        _mm_storeu_ps(&output->x, _mm_set_ps(w, input.z, input.y, input.x));
    }
    else
    {
        Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
        const float x = input.x;
        const float y = input.y;
        const float z = input.z;
        byte* command = Allocate_140437FB0(queue, 32);
        *reinterpret_cast<decltype(&Apply_1407B5060)*>(command) = Apply_1407B5060;
        command += 8;
        const unsigned offset = -reinterpret_cast<u64>(command) & 7;
        byte* data = command + offset;
        auto* value = reinterpret_cast<Vector4*>(data + 16);
        value->x = x;
        value->y = y;
        value->z = z;
        value->w = w;
        *reinterpret_cast<Vector4**>(data + 8) = output;
        queue->block->used += offset + 40;
    }
    return 0;
}
}
