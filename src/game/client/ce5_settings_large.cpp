#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetJoyInvertY, SetSoundVolume, GetSoundVolume.
// ---------------------------------------------------------------------------

namespace ClientSettings
{
using namespace ScriptNumeric;
struct Base
{
    virtual void ReservedBase();
    char data[0x38];
};

struct IConVar
{
    virtual void Reserved();
    virtual void SetInt(int);
    virtual void SetFloat(float);
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

static FORCEINLINE int Finish(VM* vm, int result)
{
    if (!vm->shared->hasError)
        return result;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x1407b0fe0 symbol=GetJoyInvertY_1407B0FE0 status=cleaned name=GetJoyInvertY subsys=client_entities
extern "C" DECOMP_NOINLINE int GetJoyInvertY_1407B0FE0(VM* vm)
{
    ConVarRef var("joy_inverty");
    SQ_PushBool_141061CD0(vm, var.variable->value != 0);
    return Finish(vm, 1);
}

// @decomp va=0x1407b10b0 symbol=SetSoundVolume_1407B10B0 status=cleaned name=SetSoundVolume subsys=client_entities
extern "C" DECOMP_NOINLINE int SetSoundVolume_1407B10B0(VM* vm)
{
    const Value& arg = vm->args[1];
    float volume = arg.type == 0x5000004 ? arg.number : float(arg.integer);
    ConVarRef var("sound_volume");
    var.object->SetFloat(volume);
    return Finish(vm, 0);
}

// @decomp va=0x1407b11a0 symbol=GetSoundVolume_1407B11A0 status=cleaned name=GetSoundVolume subsys=client_entities
extern "C" DECOMP_NOINLINE int GetSoundVolume_1407B11A0(VM* vm)
{
    ConVarRef var("sound_volume");
    Value result;
    result.object = nullptr;
    result.tag = 0x5000004;
    result.number = var.variable->number;
    return Push(vm, result);
}
}
