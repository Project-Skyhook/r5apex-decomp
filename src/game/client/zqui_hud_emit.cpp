#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text, Value& type)
{
    if (arg->type != 0x08000010)
    {
        type.tag = 0x1000001;
        type.object = reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Entity { byte pad[0x38]; int id; };
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* Resolve_141056980(VM*, Value*, const void*);
extern "C" const byte entityType_141F30CF0[];
extern "C" const char* Name_1407DC230(Entity*);
extern "C" volatile int mode_1655B9644;
extern "C" int index_1655B9660;
extern "C" void SoundName_14095B480(const char*);
extern "C" u64 Dispatch_140956660(int);
extern "C" void PushSound_1409A7890(const char*, int, VM*, const char*, u64);
static FORCEINLINE int Emit(VM* vm)
{
    const char* function = "EmitSoundOnEntity";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54);
    if (count != 2 && count - 1 != 2)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 2, count - 1);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : Resolve_141056980(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        Warning_1408DDB70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    mode_1655B9644 = 3;
    index_1655B9660 = entity->id;
    SoundName_14095B480(sound);
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}
}

// @decomp va=0x1409b5120 symbol=Hud_Emit_1409B5120 status=cleaned name=Script::EmitSoundOnEntity subsys=hud_and_rui
extern "C" int Hud_Emit_1409B5120(VM* vm)
{
    int result = Emit(vm);
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
