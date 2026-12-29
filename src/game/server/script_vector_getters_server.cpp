// Squirrel server script bindings returning Vector properties from entities.
#include "game/shared/script_vector_getters.h"
#include "vscript/script_instance.h"

using namespace ScriptVector;

extern "C" Position* ReadVector_1403CC55C(void*, Position*);
extern "C" Position* ReadVector_1403D05BC(void*, Position*);
extern "C" Position* ReadVector_14049CA34(void*, Position*);
extern "C" Position* ReadVector_140B556E0(void*, Position*, const Position*, const Position*);
extern "C" Position* ReadVector_140B55800(void*, Position*, const Position*);
extern "C" Position* ReadVector_140B5EDC0(void*, Position*);
extern "C" Position* ReadVector_140B5EEB0(void*, Position*);
extern "C" Position* ReadVector_140C1F8E0(void*, Position*);
extern "C" Position* ReadVector_140C45C50(Position*, void*, const Position*);
extern "C" Position* ReadVector_140C45D70(Position*, void*, const Position*);
extern "C" Position* ReadVector_140CC7F40(void*, Position*, int, float, float);
extern "C" Position* ReadVector_140CC8000(void*, Position*, int, float, float);
extern "C" Position* ReadVector_140CC9110(void*, Position*, const char*);
extern "C" Position* ReadVector_140D2A0F0(void*, Position*);
extern "C" Position* ReadVector_140D2A108(void*, Position*);
extern "C" Position* ReadVector_140D2A174(void*, Position*);
extern "C" Position* ReadVector_140D2A18C(void*, Position*);
extern "C" Position* ReadVector_140D2A1BC(void*, Position*);
extern "C" Position* ReadVector_140D2A1D4(void*, Position*);
extern "C" Position* ReadVector_140D2A228(void*, Position*);
extern "C" Position* ReadVector_140D2A860(void*, Position*);
extern "C" Position* ReadVector_140E89CF0(void*, Position*);
extern "C" Position* ReadVector_140E89D80(void*, Position*);
extern "C" Position* ReadVector_140EBD960(void*, Position*);
extern "C" Position* ReadVector_140EBF2E0(void*, Position*);
extern "C" Position* ReadVector_140EBFE20(void*, Position*);
extern "C" Position* ReadVector_141010110(void*, Position*);
extern "C" Position* ReadVector_141012F60(void*, Position*, void*);
extern "C" ScriptBinding::SQTypeTag g_type_1423A29D0;

// @decomp va=0x140c83b00 symbol=GetVector_140C83B00 status=cleaned name=GetVector_140C83B00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140C83B00(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[1];
    void* instance = ScriptBinding::CastType(vm, &arg, &g_type_1423A29D0);
    Position temp;
    Position* value = ReadVector_140C45D70(&temp, instance, VectorArg(args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140c83be0 symbol=GetVector_140C83BE0 status=cleaned name=GetVector_140C83BE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140C83BE0(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[1];
    void* instance = ScriptBinding::CastType(vm, &arg, &g_type_1423A29D0);
    Position temp;
    Position* value = ReadVector_140C45C50(&temp, instance, VectorArg(args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140c899b0 symbol=GetVector_140C899B0 status=cleaned name=GetVector_140C899B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140C899B0(VM* vm)
{
    return GetVector<ReadVector_140C1F8E0>(vm);
}

// @decomp va=0x140d17320 symbol=GetVector_140D17320 status=cleaned name=GetVector_140D17320 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D17320(VM* vm)
{
    return GetVector<ReadVector_140D2A108>(vm);
}

// @decomp va=0x140d1b250 symbol=GetVector_140D1B250 status=cleaned name=GetVector_140D1B250 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1B250(VM* vm)
{
    return GetVector<ReadVector_140D2A1BC>(vm);
}

// @decomp va=0x140d1b320 symbol=GetVector_140D1B320 status=cleaned name=GetVector_140D1B320 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1B320(VM* vm)
{
    return GetVector<ReadVector_140D2A0F0>(vm);
}

// @decomp va=0x140d1b530 symbol=GetVector_140D1B530 status=cleaned name=GetVector_140D1B530 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1B530(VM* vm)
{
    return GetVector<ReadVector_140B5EEB0>(vm);
}

// @decomp va=0x140d1b600 symbol=GetVector_140D1B600 status=cleaned name=GetVector_140D1B600 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1B600(VM* vm)
{
    return GetVector<ReadVector_140B5EDC0>(vm);
}

// @decomp va=0x140d1b7f0 symbol=GetVector_140D1B7F0 status=cleaned name=GetVector_140D1B7F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1B7F0(VM* vm)
{
    return GetVector<ReadVector_1403CC55C>(vm);
}

// @decomp va=0x140d1b9a0 symbol=GetVector_140D1B9A0 status=cleaned name=GetVector_140D1B9A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1B9A0(VM* vm)
{
    return GetVector<ReadVector_140D2A1D4>(vm);
}

// @decomp va=0x140d1bd70 symbol=GetVector_140D1BD70 status=cleaned name=GetVector_140D1BD70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1BD70(VM* vm)
{
    return GetVector<ReadVector_1403D05BC>(vm);
}

// @decomp va=0x140d1fcb0 symbol=GetVector_140D1FCB0 status=cleaned name=GetVector_140D1FCB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1FCB0(VM* vm)
{
    return GetVector<ReadVector_140D2A18C>(vm);
}

// @decomp va=0x140d1fd80 symbol=GetVector_140D1FD80 status=cleaned name=GetVector_140D1FD80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1FD80(VM* vm)
{
    return GetVector<ReadVector_14049CA34>(vm);
}

// @decomp va=0x140d1fe50 symbol=GetVector_140D1FE50 status=cleaned name=GetVector_140D1FE50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1FE50(VM* vm)
{
    return GetVector<ReadVector_140D2A174>(vm);
}

// @decomp va=0x140d1ff20 symbol=GetVector_140D1FF20 status=cleaned name=GetVector_140D1FF20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D1FF20(VM* vm)
{
    return GetVector<ReadVector_140D2A228>(vm);
}

// @decomp va=0x140d20a40 symbol=GetVector_140D20A40 status=cleaned name=GetVector_140D20A40 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D20A40(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_140B55800(entity, &temp, VectorArg(vm->args[1]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140d20b20 symbol=GetVector_140D20B20 status=cleaned name=GetVector_140D20B20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D20B20(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_140B556E0(entity, &temp, VectorArg(vm->args[1]), VectorArg(vm->args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140d22f60 symbol=GetVector_140D22F60 status=cleaned name=GetVector_140D22F60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D22F60(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_140CC9110(entity, &temp, vm->args[1].stringObject + 0x40);
    return PushVectorResult(vm, value);
}

// @decomp va=0x140d24250 symbol=GetVector_140D24250 status=cleaned name=GetVector_140D24250 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D24250(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_140CC8000(entity, &temp, IntegerArg(vm->args[1]), FloatArg(vm->args[2]), FloatArg(vm->args[3]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140d24370 symbol=GetVector_140D24370 status=cleaned name=GetVector_140D24370 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140D24370(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_140CC7F40(entity, &temp, IntegerArg(vm->args[1]), FloatArg(vm->args[2]), FloatArg(vm->args[3]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140e64fa0 symbol=GetVector_140E64FA0 status=cleaned name=GetVector_140E64FA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140E64FA0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    return PushVectorResult(vm, reinterpret_cast<const Position*>(static_cast<u8*>(entity) + 0x121c));
}

// @decomp va=0x140e72000 symbol=GetVector_140E72000 status=cleaned name=GetVector_140E72000 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140E72000(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    return PushVectorResult(vm, reinterpret_cast<const Position*>(static_cast<u8*>(entity) + 0x6f24));
}

// @decomp va=0x140e76970 symbol=GetVector_140E76970 status=cleaned name=GetVector_140E76970 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetVector_140E76970(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    return PushVectorResult(vm, reinterpret_cast<const Position*>(static_cast<u8*>(entity) + 0x7b8c));
}

// @decomp va=0x140f38c10 symbol=GetVector_140F38C10 status=cleaned name=GetVector_140F38C10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetVector_140F38C10(VM* vm)
{
    return GetVector<ReadVector_140E89D80>(vm);
}

// @decomp va=0x140f38ce0 symbol=GetVector_140F38CE0 status=cleaned name=GetVector_140F38CE0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetVector_140F38CE0(VM* vm)
{
    return GetVector<ReadVector_140E89CF0>(vm);
}

// @decomp va=0x140f38db0 symbol=GetVector_140F38DB0 status=cleaned name=GetVector_140F38DB0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetVector_140F38DB0(VM* vm)
{
    return GetVector<ReadVector_140D2A860>(vm);
}

// @decomp va=0x140f3c3b0 symbol=GetVector_140F3C3B0 status=cleaned name=GetVector_140F3C3B0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetVector_140F3C3B0(VM* vm)
{
    return GetVector<ReadVector_140EBF2E0>(vm);
}

// @decomp va=0x140f3c710 symbol=GetVector_140F3C710 status=cleaned name=GetVector_140F3C710 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetVector_140F3C710(VM* vm)
{
    return GetVector<ReadVector_140EBFE20>(vm);
}

// @decomp va=0x140f3cff0 symbol=GetVector_140F3CFF0 status=cleaned name=GetVector_140F3CFF0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetVector_140F3CFF0(VM* vm)
{
    return GetVector<ReadVector_140EBD960>(vm);
}

// @decomp va=0x140fe3b20 symbol=GetVector_140FE3B20 status=cleaned name=GetVector_140FE3B20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140FE3B20(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    return PushVectorResult(vm, reinterpret_cast<const Position*>(static_cast<u8*>(entity) + 0xb2c));
}

// @decomp va=0x140fe3bf0 symbol=GetVector_140FE3BF0 status=cleaned name=GetVector_140FE3BF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140FE3BF0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    return PushVectorResult(vm, reinterpret_cast<const Position*>(static_cast<u8*>(entity) + 0xb20));
}

// @decomp va=0x141023430 symbol=GetVector_141023430 status=cleaned name=GetVector_141023430 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_141023430(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[1];
    void* instance = ScriptBinding::CastType(arg.tagLane, &arg, &g_type_1423A29D0);
    Position temp;
    Position* value = ReadVector_141012F60(entity, &temp, instance);
    return PushVectorResult(vm, value);
}

// @decomp va=0x141028c50 symbol=GetVector_141028C50 status=cleaned name=GetVector_141028C50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_141028C50(VM* vm)
{
    return GetVector<ReadVector_141010110>(vm);
}
