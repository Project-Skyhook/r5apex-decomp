#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: mode setting, persistence, table index, and string index readers.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" const u8* g_ModeSetting_14232AE98;
extern "C" const u8* g_SPSetting_142320238;
extern "C" const u8* g_entityData_14171F448;
extern "C" const u8* GetMode_140C44B60();
extern "C" int g_Persistence_163514D40;
extern "C" int FindTable_1405B9410(const char*);
extern "C" void*** g_StringPool_14D413E20;

// @decomp va=0x1408f4a20 symbol=SQ_ReadModeSetting_8F4A20 status=cleaned name=SQ_ReadModeSetting subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadModeSetting_8F4A20(VM* vm)
{
    float value = *reinterpret_cast<const int*>(g_ModeSetting_14232AE98 + 0x6c) ? 1.0f : 0.0f;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return Push(vm, result);
}

// @decomp va=0x1408f54f0 symbol=SQ_ReadPersistence_8F54F0 status=cleaned name=SQ_ReadPersistence subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadPersistence_8F54F0(VM* vm)
{
    int value;
    if (*reinterpret_cast<const int*>(g_SPSetting_142320238 + 0x6c)
        && *reinterpret_cast<const int*>(g_entityData_14171F448 + 0x3c) == 3
        && *reinterpret_cast<const int*>(GetMode_140C44B60() + 0x34) > 0)
    {
        SQ_ReportError_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        value = 0;
    }
    else
        value = g_Persistence_163514D40;
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x1408f9a50 symbol=SQ_ReadTableIndex_8F9A50 status=cleaned name=SQ_ReadTableIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadTableIndex_8F9A50(VM* vm)
{
    auto name = reinterpret_cast<const char*>(reinterpret_cast<u64>(vm->args[1].stringObject) + 0x40);
    int value;
    if (name && *name)
        value = FindTable_1405B9410(name);
    else
    {
        SQ_ReportError_1408DDB70("Empty table name.\n");
        value = -1;
    }
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x1408f9b60 symbol=SQ_ReadStringIndex_8F9B60 status=cleaned name=SQ_ReadStringIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringIndex_8F9B60(VM* vm)
{
    auto name = reinterpret_cast<const char*>(reinterpret_cast<u64>(vm->args[1].stringObject) + 0x40);
    using Lookup = int (*)(void*, const char*);
    int value = name && *name ? reinterpret_cast<Lookup>((*g_StringPool_14D413E20)[2])(g_StringPool_14D413E20, name) : -1;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}
