// Server script bindings for client platform ID and name queries.
#include "vscript/script_instance.h"
using namespace ScriptNumeric;

struct PlatformLabels
{
    const char* invalid;
    const char* xbox;
    const char* pc;
    const char* ps4;
};

struct ClientSlot
{
    u8 platform;
    u8 pad[0x4a4c0 - 1];
};
extern ClientSlot g_clients_160783988[];
extern const PlatformLabels g_platformIds_141300318;
extern const PlatformLabels g_platformNames_1413002F8;
extern "C" void SQ_PushString(VM*, const char*, int);

static FORCEINLINE int PushPlatform(VM* vm, const PlatformLabels& labels)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    short index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    int player = index != -1 ? int(index) : 0;
    const char* text;
    switch (g_clients_160783988[player - 1].platform)
    {
    case 0: text = labels.xbox; break;
    case 1: text = labels.ps4; break;
    case 2: text = labels.pc; break;
    default: text = labels.invalid; break;
    }
    SQ_PushString(vm, text, -1);
    return ScriptBinding::Finish(vm, 1);
}

// @decomp va=0x140e6b600 symbol=ClientSetting_GetPlatformId status=cleaned name=ClientSetting_GetPlatformId subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_GetPlatformId(VM* vm)
{
    return PushPlatform(vm, g_platformIds_141300318);
}

// @decomp va=0x140e6b6e0 symbol=ClientSetting_GetPlatformName status=cleaned name=ClientSetting_GetPlatformName subsys=server_and_world
extern "C" DECOMP_NOINLINE int ClientSetting_GetPlatformName(VM* vm)
{
    return PushPlatform(vm, g_platformNames_1413002F8);
}
