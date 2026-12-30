#include "vscript/script_instance.h"
#include "vscript/native_calls.h"

namespace
{
struct Globals
{
    byte reserved[0x28];
    float currentTime;
};
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Studio
{
    byte pad[8];
    void* header;
};
struct Weapon
{
    byte reserved[0xde];
    s16 modelIndex;
    byte pad[0xfd8 - 0xe0];
    Studio* studio;
    byte gap[0x1244 - 0xfe0];
    int activity;
    int sequence;
    byte pad124c[4];
    float endTime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void LockStudio_140B4F170(Weapon*);
extern "C" float Entity_SampleCurveParam_140CC5940(Weapon*, Studio*, int);
}

// @decomp va=0x141024940 size=341 symbol=SQ_GetCustomActivityFraction_141024940 status=cleaned subsys=weapons_and_combat
extern "C" int SQ_GetCustomActivityFraction_141024940(ScriptNumeric::VM* vm)
{
    using namespace ScriptBinding;
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto* weapon = static_cast<Weapon*>(receiver);
    float fraction;
    if (weapon->activity == -1)
    {
        DevWarning_8ddb70("Weapon is not in a custom activity");
        fraction = 0.0f;
    }
    else
    {
        int sequence = weapon->sequence;
        float remaining = weapon->endTime - gpGlobals_14D4EC368->currentTime;
        if (!weapon->studio && g_ModelInfo_14D4EC360->GetModel(weapon->modelIndex))
            LockStudio_140B4F170(weapon);
        Studio* studio = weapon->studio;
        if (!studio || !studio->header)
            studio = nullptr;
        fraction = 1.0f - remaining / Entity_SampleCurveParam_140CC5940(weapon, studio, sequence);
    }
    Value result;
    result.tag = 0x5000004;
    result.object = nullptr;
    result.number = fraction;
    PushValue(vm, result);
    if (!vm->shared->hasError)
        return 1;
    ScriptNative::PopPendingError(vm->shared->errorHandler, vm);
    return -1;
}
