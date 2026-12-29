// Server script pause status effect type and script pause status effect.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int SetPauseState_140C34550(void*, u32, u32, bool);
extern "C" void PushBool_141061CD0(VM*, int);

// @decomp va=0x140c86fe0 symbol=ScriptPauseStatusEffectType_140C86FE0 status=cleaned name=ScriptPauseStatusEffectType subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptPauseStatusEffectType_140C86FE0(VM* vm)
{
    int pause = vm->args[3].integer;
    const Value& index = vm->args[2];
    int type = index.type == 0x05000002 ? index.integer : int(index.number);
    Value frame[2];
    Value& arg = frame[1];
    arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    int changed;
    if (!entity)
    {
        Error_1408DDB70("%s passed null ent", "StatusEffect_SetPauseStateForAllOfType");
        changed = 0;
    }
    else
        changed = SetPauseState_140C34550(entity, u32(type) << 25, 0xfe000000, pause != 0);
    arg.object = nullptr;
    arg.integer = changed;
    arg.tag = 0x05000002;
    return Push(vm, arg);
}

// @decomp va=0x140c870e0 symbol=ScriptPauseStatusEffect_140C870E0 status=cleaned name=ScriptPauseStatusEffect subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptPauseStatusEffect_140C870E0(VM* vm)
{
    int pause = vm->args[3].integer;
    const Value& index = vm->args[2];
    int handle = index.type == 0x05000002 ? index.integer : int(index.number);
    Value frame[2];
    Value& arg = frame[1];
    arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    bool changed;
    if (!entity)
    {
        Error_1408DDB70("%s passed = null ent", "StatusEffect_SetPauseState");
        changed = false;
    }
    else if (handle == -1)
        changed = false;
    else
        changed = SetPauseState_140C34550(entity, handle, 0xffffffff, pause != 0) > 0;
    PushBool_141061CD0(vm, changed);
    return Finish(vm, 1);
}
