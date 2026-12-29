// Squirrel VM bindings for querying entity pairs, positions, and named values.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" const SQTypeTag g_entityTag_1423A29D0;

template<class Method>
static FORCEINLINE int QueryPair(VM* vm, Method method)
{
    const Value& param = vm->args[4];
    float value = param.type == 0x05000004 ? param.number : float(param.integer);
    const char* name = vm->args[3].stringObject;
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(vm->args, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, other, name + 0x40, value);
    return Push(vm, arg);
}

extern "C" float EntityMethod_14103FDC0(void*, void*, const char*, float);

// @decomp va=0x141044a90 symbol=SQ_QueryPair_141044A90 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPair_141044A90(VM* vm)
{
    return QueryPair(vm, EntityMethod_14103FDC0);
}

extern "C" float EntityMethod_141040B80(void*, void*, const char*, float);

// @decomp va=0x1410451a0 symbol=SQ_QueryPair_1410451A0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPair_1410451A0(VM* vm)
{
    return QueryPair(vm, EntityMethod_141040B80);
}

extern "C" float EntityMethod_1410408D0(void*, void*, const char*, float);

// @decomp va=0x1410452a0 symbol=SQ_QueryPair_1410452A0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPair_1410452A0(VM* vm)
{
    return QueryPair(vm, EntityMethod_1410408D0);
}

template<class Method>
static FORCEINLINE int QueryIndexed(VM* vm, Method method)
{
    const Value& param = vm->args[3];
    int value = param.type == 0x05000002 ? param.integer : int(param.number);
    const char* name = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, name + 0x40, value);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141041160(void*, const char*, int);

// @decomp va=0x141044fe0 symbol=SQ_QueryIndexed_141044FE0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryIndexed_141044FE0(VM* vm)
{
    return QueryIndexed(vm, EntityMethod_141041160);
}

extern "C" float EntityMethod_141040DC0(void*, const char*, int);

// @decomp va=0x1410450c0 symbol=SQ_QueryIndexed_1410450C0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryIndexed_1410450C0(VM* vm)
{
    return QueryIndexed(vm, EntityMethod_141040DC0);
}

template<class Method>
static FORCEINLINE int QueryScaled(VM* vm, Method method)
{
    const Value& param = vm->args[3];
    float value = param.type == 0x05000004 ? param.number : float(param.integer);
    const char* name = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, name + 0x40, value);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141040660(void*, const char*, float);

// @decomp va=0x1410453a0 symbol=SQ_QueryScaled_1410453A0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryScaled_1410453A0(VM* vm)
{
    return QueryScaled(vm, EntityMethod_141040660);
}

template<class Method>
static FORCEINLINE int QueryNamed(VM* vm, Method method)
{

    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(first, name + 0x40);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141040420(void*, const char*);

// @decomp va=0x141045480 symbol=SQ_QueryNamed_141045480 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryNamed_141045480(VM* vm)
{
    return QueryNamed(vm, EntityMethod_141040420);
}

template<class Method>
static FORCEINLINE int QueryPosition(VM* vm, Method method)
{
    Value arg = vm->args[3];
    const char* name = vm->args[4].stringObject;
    void* entity = CastType(vm, &arg, &g_entityTag_1423A29D0);
    const Value& param = vm->args[1];
    int value = param.type == 0x05000002 ? param.integer : int(param.number);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(value, reinterpret_cast<const u8*>(&vm->args[2]) + 4, entity, name + 0x40);
    return Push(vm, arg);
}

extern "C" float EntityMethod_141041BF0(int, const void*, void*, const char*);

// @decomp va=0x141044e20 symbol=SQ_QueryPosition_141044E20 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPosition_141044E20(VM* vm)
{
    return QueryPosition(vm, EntityMethod_141041BF0);
}

extern "C" float EntityMethod_141041930(int, const void*, void*, const char*);

// @decomp va=0x141044f00 symbol=SQ_QueryPosition_141044F00 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_QueryPosition_141044F00(VM* vm)
{
    return QueryPosition(vm, EntityMethod_141041930);
}
