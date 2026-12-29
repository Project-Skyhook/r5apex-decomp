// Source Engine codecs/miles script bridge: reads named float properties from entity instances.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" const SQTypeTag g_entityTag_1423A29D0;
extern "C" float EntityMethod_14103FD20(void*, void*, const char*);
extern "C" float EntityMethod_141040070(void*, void*, const char*);
extern "C" float EntityMethod_141040110(void*, void*, const char*);

template<class Method>
static FORCEINLINE int ReadNamedFloat(VM* vm, Method method)
{
    Value arg = vm->args[2];
    const char* name = vm->args[3].stringObject;
    void* other = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(vm->args, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, other, name + 0x40);
    return Push(vm, arg);
}

// @decomp va=0x1410448d0 symbol=SQ_ReadNamedFloat_1410448D0 status=cleaned name=SQ_ReadNamedFloat subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_1410448D0(VM* vm)
{
    return ReadNamedFloat(vm, EntityMethod_141040110);
}

// @decomp va=0x1410449b0 symbol=SQ_ReadNamedFloat_1410449B0 status=cleaned name=SQ_ReadNamedFloat subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_1410449B0(VM* vm)
{
    return ReadNamedFloat(vm, EntityMethod_141040070);
}

// @decomp va=0x141044b90 symbol=SQ_ReadNamedFloat_141044B90 status=cleaned name=SQ_ReadNamedFloat subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_141044B90(VM* vm)
{
    return ReadNamedFloat(vm, EntityMethod_14103FD20);
}
