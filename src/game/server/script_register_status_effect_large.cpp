// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server status effect script functions.
#include "tier0/platform.h"

namespace StatusEffectScript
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

extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140C86C10();
extern "C" void Callback_140C86CE0();
extern "C" void Callback_140C86DB0();
extern "C" void Callback_140C86FE0();
extern "C" void Callback_140C870E0();
extern "C" void Callback_140C871A0();
extern "C" void Callback_140C87240();
extern "C" void Callback_140C87310();
extern "C" void Callback_140C873E0();
extern "C" void Callback_140C874B0();
extern "C" void Callback_140C87530();
extern "C" void Callback_140C87620();
extern "C" void Callback_140C876D0();
extern "C" void Callback_140C877B0();
extern "C" void Callback_140C87880();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

// @decomp va=0x140c35460 symbol=Script_RegisterStatusEffectFunctions status=cleaned name=Script_RegisterStatusEffectFunctions subsys=server_and_world
extern "C" void Script_RegisterStatusEffectFunctions(void* vm)
{
    using namespace StatusEffectScript;
    {
        static Entry entry;
        entry.type = 5;
        entry.help = "Adds a status effect that will stop automatically after a given time. Applies the effect immediately and returns a handle to it (or SE_INVALID_HANDLE if code could not allocate a new status effect). This can cause mispredictions on players if the effect is only applied on the server, but is safe to use if the status doesn't affect player movement or weapon usage, or if it's called in predicted client script too (like a weapon attack callback).";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, int eStatusEffect, float severity01, float duration, float easeOut";
        entry.name = "StatusEffect_AddTimed";
        entry.native = "Script_StatusEffect_AddTimed";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 5);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C87880;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Adds a status effect that will stop automatically after a given time. The effect is briefly delayed so that the client can predict it properly, so a handle is not returned.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity ent, int eStatusEffect, float severity01, float duration, float easeOut";
        entry.name = "StatusEffect_AddTimed_PredictionFriendly";
        entry.native = "Script_StatusEffect_AddTimed_PredictionFriendly";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 5);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C877B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Adds a status effect. Returns SE_INVALID_HANDLE if code could not allocate a new status effect.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, int eStatusEffect, float severity01";
        entry.name = "StatusEffect_AddEndless";
        entry.native = "Script_StatusEffect_AddEndless";
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 1);
        entry.callback = Callback_140C876D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Stops a status effect given its handle (return value of StatusEffect_AddTimed or StatusEffect_AddEndless).";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "entity ent, int effectHandle";
        entry.name = "StatusEffect_Stop";
        entry.native = "Script_StatusEffect_Stop";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140C87620;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Stops all status effects of a given type. Returns the number that were stopped.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, int eStatusEffect";
        entry.name = "StatusEffect_StopAllOfType";
        entry.native = "Script_StatusEffect_StopAllOfType";
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140C87530;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Stops all status effects regardless of type";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity ent";
        entry.name = "StatusEffect_StopAll";
        entry.native = "Script_StatusEffect_StopAll";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140C874B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the max severity of a given status effect type";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "entity ent, int eStatusEffect";
        entry.name = "StatusEffect_GetSeverity";
        entry.native = "Script_StatusEffect_GetSeverity";
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140C873E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the longest time remaining of a given status effect type";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "entity ent, int eStatusEffect";
        entry.name = "StatusEffect_GetTimeRemaining";
        entry.native = "Script_StatusEffect_GetTimeRemaining";
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140C87310;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "array< float >";
        entry.params = "entity ent";
        entry.name = "StatusEffect_GetAllSeverity";
        entry.native = "Script_StatusEffect_GetAllSeverity";
        entry.paramCount = 0;
        entry.type = 36;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140C87240;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Overrides the current duration of the given effect handle";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "entity ent, int effectHandle, float newDuration";
        entry.name = "StatusEffect_SetDuration";
        entry.native = "Script_StatusEffect_SetDuration";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 1);
        entry.callback = Callback_140C871A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Pauses or unpauses a status effect given its handle (return value of StatusEffect_AddTimed or StatusEffect_AddEndless).";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "entity ent, int effectHandle, bool pauseState";
        entry.name = "StatusEffect_SetPauseState";
        entry.native = "Script_StatusEffect_SetPauseState";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 6);
        entry.callback = Callback_140C870E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Pauses or unpauses all status effects of a given type. Returns the number that were stopped.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, int eStatusEffect, bool pauseState";
        entry.name = "StatusEffect_SetPauseStateForAllOfType";
        entry.native = "Script_StatusEffect_SetPauseStateForAllOfType";
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 6);
        entry.callback = Callback_140C86FE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Given a handle to a status effect, checks if it is paused";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "entity ent, int effectHandle";
        entry.name = "StatusEffect_IsPaused";
        entry.native = "Script_StatusEffect_IsPaused";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140C86DB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the max severity of a given status effect type, ignoring paused status effects";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "entity ent, int eStatusEffect";
        entry.name = "StatusEffect_GetSeverity_IgnorePaused";
        entry.native = "Script_StatusEffect_GetSeverity_IgnorePaused";
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140C86CE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the longest time remaining of a given status effect type, ignoring paused status effects";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "entity ent, int eStatusEffect";
        entry.name = "StatusEffect_GetTimeRemaining_IgnorePaused";
        entry.native = "Script_StatusEffect_GetTimeRemaining_IgnorePaused";
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140C86C10;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
