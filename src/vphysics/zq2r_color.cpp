#include <intrin.h>
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ColorCorrectionScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_Script_14D4D9700;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_1406B2BF0();
extern "C" void Callback_1406B2B50();
extern "C" void Callback_1406B2AD0();
extern "C" void Callback_1406B2A60();
extern "C" void Callback_1406B29C0();
extern "C" void Callback_1406B2910();
extern "C" void Callback_1406B2850();
extern "C" void Callback_1406B2770();
extern "C" void Callback_1406B26D0();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

template<bool NarrowIndex = false>
static FORCEINLINE void Append(Arguments& args, int value)
{
    s64 index = args.count;
    s64 extra = s64(int(index) + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    if (NarrowIndex)
        args.memory[_mm_cvtsi128_si32(_mm_cvtsi32_si128(int(index)))] = value;
    else
        args.memory[index] = value;
}
}

// @decomp va=0x1405ac130 symbol=RegisterColorCorrectFunctions status=cleaned name=RegisterColorCorrectFunctions subsys=physics
extern "C" DECOMP_NOINLINE void RegisterColorCorrectFunctions()
{
    using namespace ColorCorrectionScript;
    void* vm = g_Script_14D4D9700;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Creates a new color-correction layer, returns an index for use in other functions. Can be used immediately.";
        entry.name = "ColorCorrection_Register";
        entry.native = "ScriptColorCorrection_LoadSync";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_1406B2BF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Creates a new color-correction layer, returns an index for use in other functions. Must not use until `ColorCorrection_PollAsync` returns true.";
        entry.name = "ColorCorrection_LoadAsync";
        entry.native = "ScriptColorCorrection_LoadAsync";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_1406B2B50;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true when it is okay to use a handle registered with `ColorCorrection_LoadAsync`.";
        entry.name = "ColorCorrection_PollAsync";
        entry.native = "ScriptColorCorrection_PollAsync";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_1406B2AD0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Releases a color-correction layer.";
        entry.name = "ColorCorrection_Release";
        entry.native = "ScriptColorCorrection_Release";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_1406B2A60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Set color-correction layer to exclusive mode. Weights for other layers will be 1 minus the weight of this layer.";
        entry.name = "ColorCorrection_SetExclusive";
        entry.native = "ScriptColorCorrection_SetExclusive";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 6);
        entry.callback = Callback_1406B29C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Sets the weight of a color-correction layer. Active layers blend based on relative weights.";
        entry.name = "ColorCorrection_SetWeight";
        entry.native = "ScriptColorCorrection_SetWeight";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 1);
        entry.callback = Callback_1406B2910;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "";
        entry.name = "ColorCorrection_RegisterPhaseShift";
        entry.native = "ScriptColorCorrection_RegisterPhaseShift";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_1406B2850;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "(monitorIndex, ccIndex)";
        entry.name = "ColorCorrection_AssignMonitor";
        entry.native = "ScriptColorCorrection_AssignMonitor";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 5);
        entry.callback = Callback_1406B2770;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "(monitorIndex)";
        entry.name = "ColorCorrection_UnassignMonitor";
        entry.native = "ScriptColorCorrection_UnassignMonitor";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_1406B26D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
