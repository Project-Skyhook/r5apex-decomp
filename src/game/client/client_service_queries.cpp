// @decomp-flags /d2ssa-sdsu-trees-
#include "vscript/script_numeric.h"

extern "C" void*** g_scriptService_14D415040;

// @decomp va=0x1407a88e0 symbol=SQ_ReadIndexed_1407A88E0 status=matched name=sub_1407a88e0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A88E0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xe30 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a89a0 symbol=SQ_ReadIndexed_1407A89A0 status=matched name=sub_1407a89a0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A89A0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xe40 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a8a60 symbol=SQ_ReadIndexed_1407A8A60 status=matched name=sub_1407a8a60 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A8A60(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xe38 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a8ce0 symbol=SQ_ReadIndexed_1407A8CE0 status=matched name=sub_1407a8ce0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A8CE0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xdf8 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a8da0 symbol=SQ_ReadIndexed_1407A8DA0 status=matched name=sub_1407a8da0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A8DA0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xe08 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a8e60 symbol=SQ_ReadIndexed_1407A8E60 status=matched name=sub_1407a8e60 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A8E60(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xe00 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a91b0 symbol=SQ_ReadIndexed_1407A91B0 status=matched name=sub_1407a91b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A91B0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xdc0 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a9270 symbol=SQ_ReadIndexed_1407A9270 status=matched name=sub_1407a9270 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A9270(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xdb8 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a9330 symbol=SQ_ReadIndexed_1407A9330 status=matched name=sub_1407a9330 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_1407A9330(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, [](int index) {
        using Query = int (*)(void*, int);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xdb0 / sizeof(void*)])(g_scriptService_14D415040, index);
    });
}

// @decomp va=0x1407a8b20 symbol=SQ_ReadGlobal_1407A8B20 status=matched name=sub_1407a8b20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407A8B20(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xe18 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407a8f20 symbol=SQ_ReadGlobal_1407A8F20 status=matched name=sub_1407a8f20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407A8F20(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xde0 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407a93f0 symbol=SQ_ReadGlobal_1407A93F0 status=matched name=sub_1407a93f0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407A93F0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xd98 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407a9820 symbol=SQ_ReadGlobal_1407A9820 status=matched name=sub_1407a9820 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407A9820(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xc58 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407a9dc0 symbol=SQ_ReadGlobal_1407A9DC0 status=matched name=sub_1407a9dc0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407A9DC0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xca0 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407a9e60 symbol=SQ_ReadGlobal_1407A9E60 status=matched name=sub_1407a9e60 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407A9E60(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xc98 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407aa0d0 symbol=SQ_ReadGlobal_1407AA0D0 status=matched name=sub_1407aa0d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407AA0D0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0xb98 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407aa9f0 symbol=SQ_ReadGlobal_1407AA9F0 status=matched name=sub_1407aa9f0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407AA9F0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0x268 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1407aca50 symbol=SQ_ReadGlobal_1407ACA50 status=matched name=sub_1407aca50 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407ACA50(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0x5f0 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x140846a20 symbol=SQ_ReadGlobal_140846A20 status=matched name=sub_140846a20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140846A20(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0x478 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x140846f80 symbol=SQ_ReadGlobal_140846F80 status=matched name=sub_140846f80 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140846F80(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0x5b8 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x140847070 symbol=SQ_ReadGlobal_140847070 status=matched name=sub_140847070 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140847070(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0x5a8 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x140847590 symbol=SQ_ReadGlobal_140847590 status=matched name=sub_140847590 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140847590(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0x550 / sizeof(void*)])(g_scriptService_14D415040);
    });
}

// @decomp va=0x1408f8390 symbol=SQ_ReadGlobal_1408F8390 status=matched name=sub_1408f8390 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1408F8390(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D415040)[0x1f8 / sizeof(void*)])(g_scriptService_14D415040);
    });
}
