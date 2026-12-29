#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

extern "C" void CSquirrelVM_PopPendingError(void*, VM*);

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int SQVM_RaiseError(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text, Value& type)
{
    if (arg->type != 0x08000010)
    {
        type.tag = 0x1000001;
        type.object = reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        TypeName_14109AED0(vm, arg, &type);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Entity { byte pad[0x38]; int id; };
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" Entity* SQUserData_CastType(VM*, Value*, const void*);
extern "C" const byte entityType_141F30CF0[];
extern "C" const char* Name_1407DC230(Entity*);
extern "C" volatile int mode_1655B9644;
extern "C" int index_1655B9660;
extern "C" void SoundName_14095B480(const char*);
extern "C" u64 Dispatch_140956660(int);
static FORCEINLINE int RunSoundCommand(VM* vm, const char* function, int action)
{
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54);
    if (count - 1 != 2)
    {
        DevWarning_8ddb70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 2, count - 1);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : SQUserData_CastType(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        DevWarning_8ddb70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        DevWarning_8ddb70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    mode_1655B9644 = 3;
    index_1655B9660 = entity->id;
    SoundName_14095B480(sound);
    Dispatch_140956660(action);
    return 0;
}
}

// @decomp va=0x1409b5740 symbol=StopSoundOnEntityByName_1409B5740 status=cleaned name=Script::StopSoundOnEntityByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int StopSoundOnEntityByName_1409B5740(VM* vm)
{
    int result = RunSoundCommand(vm, "StopSoundOnEntityByName", 2);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1409b58e0 symbol=PauseSoundOnEntityByName_1409B58E0 status=cleaned name=Script::PauseSoundOnEntityByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int PauseSoundOnEntityByName_1409B58E0(VM* vm)
{
    int result = RunSoundCommand(vm, "PauseSoundOnEntityByName", 3);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1409b5a80 symbol=ResumeSoundOnEntityByName_1409B5A80 status=cleaned name=Script::ResumeSoundOnEntityByName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int ResumeSoundOnEntityByName_1409B5A80(VM* vm)
{
    int result = RunSoundCommand(vm, "ResumeSoundOnEntityByName", 4);
    if (vm->shared->hasError)
    {
        CSquirrelVM_PopPendingError(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

