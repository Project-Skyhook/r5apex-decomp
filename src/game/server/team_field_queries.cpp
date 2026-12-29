// Server script bindings reading per-team field values and counts.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_badTeam_14143F420[];
extern int g_teamCount_165C56478;
extern u8** g_teams_165C56460;

template<int Offset>
static FORCEINLINE int ReadTeamField(VM* vm)
{
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (index >= 0 && index < g_teamCount_165C56478)
        value = reinterpret_cast<int*>(g_teams_165C56460[index] + Offset)[0];
    else
    {
        ScriptError_1408DDB70(g_badTeam_14143F420, index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x5000002;
    return Push(vm, result);
}

extern const char g_teamCountError_141402120[];

template<int Offset>
static FORCEINLINE int ReadTeamCount(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (index == 2)
        value = *reinterpret_cast<int*>(static_cast<u8*>(entity) + Offset);
    else if (index == 3)
        value = *reinterpret_cast<int*>(static_cast<u8*>(entity) + Offset - 4);
    else
    {
        ScriptError_1408DDB70(g_teamCountError_141402120, index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x5000002;
    return Push(vm, result);
}

// @decomp va=0x140bc6a90 symbol=Script_ReadTeamField_140BC6A90 status=cleaned name=Script_ReadTeamField_140BC6A90 subsys=particles
extern "C" DECOMP_NOINLINE int Script_ReadTeamField_140BC6A90(VM* vm)
{
    return ReadTeamField<0xc70>(vm);
}

// @decomp va=0x140bc6b70 symbol=Script_ReadTeamField_140BC6B70 status=cleaned name=Script_ReadTeamField_140BC6B70 subsys=particles
extern "C" DECOMP_NOINLINE int Script_ReadTeamField_140BC6B70(VM* vm)
{
    return ReadTeamField<0xc6c>(vm);
}

// @decomp va=0x140bc6c50 symbol=Script_ReadTeamField_140BC6C50 status=cleaned name=Script_ReadTeamField_140BC6C50 subsys=particles
extern "C" DECOMP_NOINLINE int Script_ReadTeamField_140BC6C50(VM* vm)
{
    return ReadTeamField<0xc68>(vm);
}

// @decomp va=0x140bc6d30 symbol=Script_ReadTeamField_140BC6D30 status=cleaned name=Script_ReadTeamField_140BC6D30 subsys=particles
extern "C" DECOMP_NOINLINE int Script_ReadTeamField_140BC6D30(VM* vm)
{
    return ReadTeamField<0xc64>(vm);
}

// @decomp va=0x140e67790 symbol=Script_ReadTeamCount_140E67790 status=cleaned name=Script_ReadTeamCount_140E67790 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadTeamCount_140E67790(VM* vm)
{
    return ReadTeamCount<0xb30>(vm);
}

// @decomp va=0x140e67880 symbol=Script_ReadTeamCount_140E67880 status=cleaned name=Script_ReadTeamCount_140E67880 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadTeamCount_140E67880(VM* vm)
{
    return ReadTeamCount<0xb28>(vm);
}

// @decomp va=0x140e67970 symbol=Script_ReadTeamCount_140E67970 status=cleaned name=Script_ReadTeamCount_140E67970 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadTeamCount_140E67970(VM* vm)
{
    return ReadTeamCount<0xb20>(vm);
}
