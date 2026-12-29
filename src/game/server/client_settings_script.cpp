// Squirrel getters for client/server setting fields.
#include "vscript/script_instance.h"

using namespace ScriptNumeric;

namespace ClientSettings
{
struct Engine
{
    struct Methods
    {
        void* reserved[48];
        const char* (*GetClientConVarValue)(Engine*, int, const char*);
        void* reserved49;
        const char* (*QueryClient)(Engine*, int);
    }* methods;
};

extern Engine* g_engine_14D4EC388;
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" void SQ_PushString(VM*, const char*, int);

static FORCEINLINE int ReadInt(VM* vm, const char* field)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Engine* engine = g_engine_14D4EC388;
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    short index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    int player = index != -1 ? int(index) : 0;
    result.integer = ParseInt_1411ADD80(engine->methods->GetClientConVarValue(engine, player, field));
    return Push(vm, result);
}

static FORCEINLINE int ReadStringField(VM* vm, const char* field)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Engine* engine = g_engine_14D4EC388;
    short index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    int player = index != -1 ? int(index) : 0;
    const char* text = engine->methods->GetClientConVarValue(engine, player, field);
    SQ_PushString(vm, text, -1);
    return ScriptBinding::Finish(vm, 1);
}
}
using namespace ClientSettings;

extern const char sp_titanLoadoutCurrent_141565F38[];

// @decomp va=0x140e6abd0 symbol=ClientSetting_Get_sp_titanLoadoutCurrent status=cleaned name=ClientSetting_Get_sp_titanLoadoutCurrent subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_sp_titanLoadoutCurrent(VM* vm)
{
    return ReadInt(vm, sp_titanLoadoutCurrent_141565F38);
}

extern const char sp_titanLoadoutsSelected_141565EE8[];

// @decomp va=0x140e6acb0 symbol=ClientSetting_Get_sp_titanLoadoutsSelected status=cleaned name=ClientSetting_Get_sp_titanLoadoutsSelected subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_sp_titanLoadoutsSelected(VM* vm)
{
    return ReadInt(vm, sp_titanLoadoutsSelected_141565EE8);
}

extern const char sp_titanLoadoutsUsed_141565F08[];

// @decomp va=0x140e6ad90 symbol=ClientSetting_Get_sp_titanLoadoutsUsed status=cleaned name=ClientSetting_Get_sp_titanLoadoutsUsed subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_sp_titanLoadoutsUsed(VM* vm)
{
    return ReadInt(vm, sp_titanLoadoutsUsed_141565F08);
}

extern const char sp_unlockedMission_141565EC0[];

// @decomp va=0x140e6af10 symbol=ClientSetting_Get_sp_unlockedMission status=cleaned name=ClientSetting_Get_sp_unlockedMission subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_sp_unlockedMission(VM* vm)
{
    return ReadInt(vm, sp_unlockedMission_141565EC0);
}

extern const char sp_lastMission_141565ED8[];

// @decomp va=0x140e6aff0 symbol=ClientSetting_Get_sp_lastMission status=cleaned name=ClientSetting_Get_sp_lastMission subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_sp_lastMission(VM* vm)
{
    return ReadInt(vm, sp_lastMission_141565ED8);
}

extern const char sp_startpoint_141565EA0[];

// @decomp va=0x140e6b0d0 symbol=ClientSetting_Get_sp_startpoint status=cleaned name=ClientSetting_Get_sp_startpoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_sp_startpoint(VM* vm)
{
    return ReadInt(vm, sp_startpoint_141565EA0);
}

extern const char sp_difficulty_141565EB0[];

// @decomp va=0x140e6b1b0 symbol=ClientSetting_Get_sp_difficulty status=cleaned name=ClientSetting_Get_sp_difficulty subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_sp_difficulty(VM* vm)
{
    return ReadInt(vm, sp_difficulty_141565EB0);
}

extern const char match_myDatacenter_141328CF0[];

// @decomp va=0x140e6b290 symbol=ClientSetting_Get_match_myDatacenter status=cleaned name=ClientSetting_Get_match_myDatacenter subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_match_myDatacenter(VM* vm)
{
    return ReadStringField(vm, match_myDatacenter_141328CF0);
}

extern const char match_myBestDatacenter_141328CC8[];

// @decomp va=0x140e6b340 symbol=ClientSetting_Get_match_myBestDatacenter status=cleaned name=ClientSetting_Get_match_myBestDatacenter subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_match_myBestDatacenter(VM* vm)
{
    return ReadStringField(vm, match_myBestDatacenter_141328CC8);
}

extern const char net_minimumPacketLossDC_141328F50[];

// @decomp va=0x140e6b550 symbol=ClientSetting_Get_net_minimumPacketLossDC status=cleaned name=ClientSetting_Get_net_minimumPacketLossDC subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_net_minimumPacketLossDC(VM* vm)
{
    return ReadStringField(vm, net_minimumPacketLossDC_141328F50);
}

extern const char pin_plat_id_141328E68[];

// @decomp va=0x140e6b7c0 symbol=ClientSetting_Get_pin_plat_id status=cleaned name=ClientSetting_Get_pin_plat_id subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_pin_plat_id(VM* vm)
{
    return ReadStringField(vm, pin_plat_id_141328E68);
}

extern const char pin_sid_141328DD0[];

// @decomp va=0x140e6b870 symbol=ClientSetting_Get_pin_sid status=cleaned name=ClientSetting_Get_pin_sid subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_pin_sid(VM* vm)
{
    return ReadStringField(vm, pin_sid_141328DD0);
}

extern const char nucleus_pid_141328DF8[];

// @decomp va=0x140e6b920 symbol=ClientSetting_Get_nucleus_pid status=cleaned name=ClientSetting_Get_nucleus_pid subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_nucleus_pid(VM* vm)
{
    return ReadStringField(vm, nucleus_pid_141328DF8);
}

extern const char nucleus_id_141328DE8[];

// @decomp va=0x140e6b9d0 symbol=ClientSetting_Get_nucleus_id status=cleaned name=ClientSetting_Get_nucleus_id subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_Get_nucleus_id(VM* vm)
{
    return ReadStringField(vm, nucleus_id_141328DE8);
}


// @decomp va=0x140e6b3f0 symbol=ClientSetting_QueryClient status=cleaned name=ClientSetting_QueryClient subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_QueryClient(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Engine* engine = g_engine_14D4EC388;
    short index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    int player = index != -1 ? int(index) : 0;
    const char* text = engine->methods->QueryClient(engine, player);
    SQ_PushString(vm, text, -1);
    return ScriptBinding::Finish(vm, 1);
}
