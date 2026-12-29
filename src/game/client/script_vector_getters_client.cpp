#include "game/shared/script_vector_getters.h"
#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: entity and weapon vector getter methods.
// ---------------------------------------------------------------------------

using namespace ScriptVector;

extern "C" Position* ReadVector_1403D05EC(void*, Position*);
extern "C" Position* ReadVector_1404E1CA8(void*, Position*);
extern "C" Position* ReadVector_1405F84A0(void*, Position*, int);
extern "C" Position* ReadVector_14067B360(void*, Position*);
extern "C" Position* ReadVector_14067E650(void*, Position*);
extern "C" Position* ReadVector_1406BD23C(void*, Position*);
extern "C" Position* ReadVector_1406BD278(void*, Position*);
extern "C" Position* ReadVector_1406BD644(void*, Position*);
extern "C" Position* ReadVector_1406DDFE0(void*, Position*);
extern "C" Position* ReadVector_1407D1A50(void*, Position*, const Position*, const Position*);
extern "C" Position* ReadVector_1407D1B70(void*, Position*, const Position*);
extern "C" Position* ReadVector_1407D5030(void*, Position*, int, int);
extern "C" Position* ReadVector_1407D9470(void*, Position*);
extern "C" Position* ReadVector_1407D9550(void*, Position*);
extern "C" Position* ReadVector_1407D9A30(void*, Position*);
extern "C" Position* ReadVector_1407D9E70(void*, Position*);
extern "C" Position* ReadVector_1407D9EA0(void*, Position*);
extern "C" Position* ReadVector_140858E70(void*, Position*);
extern "C" Position* ReadVector_140858F00(void*, Position*);
extern "C" Position* ReadVector_140858F90(void*, Position*);
extern "C" Position* ReadVector_14085F210(void*, Position*, void*);
extern "C" Position* ReadVector_140867E60(void*, Position*, const char*);
extern "C" Position* ReadVector_140868900(void*, Position*);
extern "C" Position* ReadVector_140868EA0(void*, Position*);
extern "C" Position* ReadVector_140868F10(void*, Position*);
extern "C" Position* ReadVector_14086E790(void*, Position*);
extern "C" Position* ReadVector_140871090(void*, Position*);
extern "C" Position* ReadVector_14087A610(void*, Position*, int);
extern "C" Position* ReadVector_14087AA70(void*, Position*);
extern "C" Position* ReadVector_1408B0C50(void*, Position*);
extern "C" Position* ReadVector_1408B1C50(Position*, const Position*, const Position*);
extern "C" Position* ReadVector_1408B1E20(Position*, void*, const Position*);
extern "C" Position* ReadVector_1408B1F30(Position*, void*, const Position*);
extern "C" Position* ReadVector_1408B2110(Position*, const Position*, const Position*, const Position*);
extern "C" Position* ReadVector_1408B2230(Position*, const Position*, const Position*, const Position*);
extern "C" Position* ReadVector_1408B23E0(Position*, const Position*, const Position*, float);
extern "C" Position* ReadVector_1408B25E0(Position*, const Position*, const Position*, float);
extern "C" Position* ReadVector_1409CBF80(void*, Position*);
extern "C" Position* ReadVector_1409CBFA0(void*, Position*);
extern "C" Position* ReadVector_140A073C0(void*, Position*, float, float);
extern "C" Position* ReadVector_140A4D3F0(void*, Position*);
extern "C" Position* ReadVector_140A4D490(void*, Position*);
extern "C" Position* ReadVector_140A50080(void*, Position*, void*);
extern "C" Position* ReadVector_140A500F0(void*, Position*, void*);
extern "C" Position* ReadVector_140A55790(void*, Position*, void*, int);
extern "C" ScriptBinding::SQTypeTag g_type_141F30CF0;

// @decomp va=0x14069da90 symbol=GetVector_14069DA90 status=cleaned name=GetVector_14069DA90 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_14069DA90(VM* vm)
{
    return GetVector<ReadVector_14086E790>(vm);
}

// @decomp va=0x1406a0770 symbol=GetVector_1406A0770 status=cleaned name=GetVector_1406A0770 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A0770(VM* vm)
{
    return GetVector<ReadVector_140868F10>(vm);
}

// @decomp va=0x1406a0cc0 symbol=GetVector_1406A0CC0 status=cleaned name=GetVector_1406A0CC0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A0CC0(VM* vm)
{
    return GetVector<ReadVector_140868900>(vm);
}

// @decomp va=0x1406a0df0 symbol=GetVector_1406A0DF0 status=cleaned name=GetVector_1406A0DF0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A0DF0(VM* vm)
{
    return GetVector<ReadVector_140868EA0>(vm);
}

// @decomp va=0x1406a1b20 symbol=GetVector_1406A1B20 status=cleaned name=GetVector_1406A1B20 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A1B20(VM* vm)
{
    return GetVector<ReadVector_140871090>(vm);
}

// @decomp va=0x1406a34f0 symbol=GetVector_1406A34F0 status=cleaned name=GetVector_1406A34F0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A34F0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_140867E60(entity, &temp, vm->args[1].stringObject + 0x40);
    return PushVectorResult(vm, value);
}

// @decomp va=0x1406a4d30 symbol=GetVector_1406A4D30 status=cleaned name=GetVector_1406A4D30 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A4D30(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[1];
    void* instance = ScriptBinding::CastType(arg.tagLane, &arg, &g_type_141F30CF0);
    Position temp;
    Position* value = ReadVector_14085F210(entity, &temp, instance);
    return PushVectorResult(vm, value);
}

// @decomp va=0x1406a4f90 symbol=GetVector_1406A4F90 status=cleaned name=GetVector_1406A4F90 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A4F90(VM* vm)
{
    return GetVector<ReadVector_140858F90>(vm);
}

// @decomp va=0x1406a5060 symbol=GetVector_1406A5060 status=cleaned name=GetVector_1406A5060 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A5060(VM* vm)
{
    return GetVector<ReadVector_140858F00>(vm);
}

// @decomp va=0x1406a5130 symbol=GetVector_1406A5130 status=cleaned name=GetVector_1406A5130 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A5130(VM* vm)
{
    return GetVector<ReadVector_140858E70>(vm);
}

// @decomp va=0x1406a5200 symbol=GetVector_1406A5200 status=cleaned name=GetVector_1406A5200 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A5200(VM* vm)
{
    return GetVector<ReadVector_14067E650>(vm);
}

// @decomp va=0x1406a5b40 symbol=GetVector_1406A5B40 status=cleaned name=GetVector_1406A5B40 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A5B40(VM* vm)
{
    return GetVector<ReadVector_14067B360>(vm);
}

// @decomp va=0x1406a7cd0 symbol=GetVector_1406A7CD0 status=cleaned name=GetVector_1406A7CD0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A7CD0(VM* vm)
{
    return GetVector<ReadVector_1407D9EA0>(vm);
}

// @decomp va=0x1406a7da0 symbol=GetVector_1406A7DA0 status=cleaned name=GetVector_1406A7DA0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A7DA0(VM* vm)
{
    return GetVector<ReadVector_1407D9E70>(vm);
}

// @decomp va=0x1406a7e70 symbol=GetVector_1406A7E70 status=cleaned name=GetVector_1406A7E70 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A7E70(VM* vm)
{
    return GetVector<ReadVector_1406BD23C>(vm);
}

// @decomp va=0x1406a7f40 symbol=GetVector_1406A7F40 status=cleaned name=GetVector_1406A7F40 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A7F40(VM* vm)
{
    return GetVector<ReadVector_1403D05EC>(vm);
}

// @decomp va=0x1406a8e30 symbol=GetVector_1406A8E30 status=cleaned name=GetVector_1406A8E30 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406A8E30(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_1407D5030(entity, &temp, IntegerArg(vm->args[1]), IntegerArg(vm->args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1406aa910 symbol=GetVector_1406AA910 status=cleaned name=GetVector_1406AA910 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406AA910(VM* vm)
{
    return GetVector<ReadVector_1406BD278>(vm);
}

// @decomp va=0x1406ac120 symbol=GetVector_1406AC120 status=cleaned name=GetVector_1406AC120 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406AC120(VM* vm)
{
    return GetVector<ReadVector_1407D9A30>(vm);
}

// @decomp va=0x1406ac2b0 symbol=GetVector_1406AC2B0 status=cleaned name=GetVector_1406AC2B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406AC2B0(VM* vm)
{
    return GetVector<ReadVector_1407D9550>(vm);
}

// @decomp va=0x1406ac380 symbol=GetVector_1406AC380 status=cleaned name=GetVector_1406AC380 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406AC380(VM* vm)
{
    return GetVector<ReadVector_1407D9470>(vm);
}

// @decomp va=0x1406acb00 symbol=GetVector_1406ACB00 status=cleaned name=GetVector_1406ACB00 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406ACB00(VM* vm)
{
    return GetVector<ReadVector_1406BD644>(vm);
}

// @decomp va=0x1406ad510 symbol=GetVector_1406AD510 status=cleaned name=GetVector_1406AD510 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406AD510(VM* vm)
{
    return GetVector<ReadVector_1404E1CA8>(vm);
}

// @decomp va=0x1406add10 symbol=GetVector_1406ADD10 status=cleaned name=GetVector_1406ADD10 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406ADD10(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_1407D1B70(entity, &temp, VectorArg(vm->args[1]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1406addf0 symbol=GetVector_1406ADDF0 status=cleaned name=GetVector_1406ADDF0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406ADDF0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_1407D1A50(entity, &temp, VectorArg(vm->args[1]), VectorArg(vm->args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1406b0d60 symbol=GetVector_1406B0D60 status=cleaned name=GetVector_1406B0D60 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1406B0D60(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_1405F84A0(entity, &temp, IntegerArg(vm->args[1]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x14070bc40 symbol=GetVector_14070BC40 status=cleaned name=GetVector_14070BC40 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_14070BC40(VM* vm)
{
    return GetVector<ReadVector_1408B0C50>(vm);
}

// @decomp va=0x14070bec0 symbol=GetVector_14070BEC0 status=cleaned name=GetVector_14070BEC0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_14070BEC0(VM* vm)
{
    return GetVector<ReadVector_1406DDFE0>(vm);
}

// @decomp va=0x1408f7020 symbol=GetVector_1408F7020 status=cleaned name=GetVector_1408F7020 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408F7020(VM* vm)
{
    Position temp;
    Position* value = ReadVector_1408B25E0(&temp, VectorArg(vm->args[1]), VectorArg(vm->args[2]), FloatArg(vm->args[3]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1408f7100 symbol=GetVector_1408F7100 status=cleaned name=GetVector_1408F7100 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408F7100(VM* vm)
{
    Position temp;
    Position* value = ReadVector_1408B23E0(&temp, VectorArg(vm->args[1]), VectorArg(vm->args[2]), FloatArg(vm->args[3]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1408f71e0 symbol=GetVector_1408F71E0 status=cleaned name=GetVector_1408F71E0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408F71E0(VM* vm)
{
    Position temp;
    Position* value = ReadVector_1408B2230(&temp, VectorArg(vm->args[1]), VectorArg(vm->args[2]), VectorArg(vm->args[3]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1408f72b0 symbol=GetVector_1408F72B0 status=cleaned name=GetVector_1408F72B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408F72B0(VM* vm)
{
    Position temp;
    Position* value = ReadVector_1408B2110(&temp, VectorArg(vm->args[1]), VectorArg(vm->args[2]), VectorArg(vm->args[3]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1408f7380 symbol=GetVector_1408F7380 status=cleaned name=GetVector_1408F7380 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408F7380(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[1];
    void* instance = ScriptBinding::CastType(vm, &arg, &g_type_141F30CF0);
    Position temp;
    Position* value = ReadVector_1408B1F30(&temp, instance, VectorArg(args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1408f7460 symbol=GetVector_1408F7460 status=cleaned name=GetVector_1408F7460 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408F7460(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[1];
    void* instance = ScriptBinding::CastType(vm, &arg, &g_type_141F30CF0);
    Position temp;
    Position* value = ReadVector_1408B1E20(&temp, instance, VectorArg(args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1408f7610 symbol=GetVector_1408F7610 status=cleaned name=GetVector_1408F7610 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408F7610(VM* vm)
{
    Position temp;
    Position* value = ReadVector_1408B1C50(&temp, VectorArg(vm->args[1]), VectorArg(vm->args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x1408fc760 symbol=GetVector_1408FC760 status=cleaned name=GetVector_1408FC760 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408FC760(VM* vm)
{
    return GetVector<ReadVector_14087AA70>(vm);
}

// @decomp va=0x1408fd520 symbol=GetVector_1408FD520 status=cleaned name=GetVector_1408FD520 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetVector_1408FD520(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_14087A610(entity, &temp, IntegerArg(vm->args[1]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140a1bb50 symbol=GetVector_140A1BB50 status=cleaned name=GetVector_140A1BB50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A1BB50(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Position temp;
    Position* value = ReadVector_140A073C0(entity, &temp, FloatArg(vm->args[1]), FloatArg(vm->args[2]));
    return PushVectorResult(vm, value);
}

// @decomp va=0x140a1d780 symbol=GetVector_140A1D780 status=cleaned name=GetVector_140A1D780 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A1D780(VM* vm)
{
    return GetVector<ReadVector_1409CBFA0>(vm);
}

// @decomp va=0x140a1d850 symbol=GetVector_140A1D850 status=cleaned name=GetVector_140A1D850 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A1D850(VM* vm)
{
    return GetVector<ReadVector_1409CBF80>(vm);
}

// @decomp va=0x140a639e0 symbol=GetVector_140A639E0 status=cleaned name=GetVector_140A639E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A639E0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[1];
    void* instance = ScriptBinding::CastType(arg.tagLane, &arg, &g_type_141F30CF0);
    Position temp;
    Position* value = ReadVector_140A500F0(entity, &temp, instance);
    return PushVectorResult(vm, value);
}

// @decomp va=0x140a63ad0 symbol=GetVector_140A63AD0 status=cleaned name=GetVector_140A63AD0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A63AD0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[1];
    void* instance = ScriptBinding::CastType(arg.tagLane, &arg, &g_type_141F30CF0);
    Position temp;
    Position* value = ReadVector_140A50080(entity, &temp, instance);
    return PushVectorResult(vm, value);
}

// @decomp va=0x140a65810 symbol=GetVector_140A65810 status=cleaned name=GetVector_140A65810 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A65810(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    int index = IntegerArg(vm->args[2]);
    Value arg = vm->args[1];
    void* instance = ScriptBinding::CastType(arg.tagLane, &arg, &g_type_141F30CF0);
    Position temp;
    Position* value = ReadVector_140A55790(entity, &temp, instance, index);
    return PushVectorResult(vm, value);
}

// @decomp va=0x140a68200 symbol=GetVector_140A68200 status=cleaned name=GetVector_140A68200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A68200(VM* vm)
{
    return GetVector<ReadVector_140A4D490>(vm);
}

// @decomp va=0x140a682d0 symbol=GetVector_140A682D0 status=cleaned name=GetVector_140A682D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetVector_140A682D0(VM* vm)
{
    return GetVector<ReadVector_140A4D3F0>(vm);
}
