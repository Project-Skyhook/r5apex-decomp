// @decomp-ltcg
#include <intrin.h>
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);
// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}

namespace ClientScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;

};

struct alignas(16) Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();

    Entry()
    {
        _mm_store_si128(reinterpret_cast<__m128i*>(&args), _mm_setzero_si128());
        args.growth = 0;
        args.count = 0;
        _mm_store_si128(reinterpret_cast<__m128i*>(&help), _mm_setzero_si128());
        native = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = nullptr;
        code = 0;
    }
    ~Entry();
};



struct VM
{
    void* methods;
    void* state;
    byte reserved[0x60];
    void* entity;
    byte pad[0x2b8];
    void (*callback)();
    void* context;
};
struct Descriptor
{
    byte pad[0x18];
    void* base;
    byte data[0x40];
    bool initialized;
    void (*initialize)();
    void* reserved;
    Descriptor* next;
};
struct Settings { byte pad[16]; float value; };
extern "C" VM* g_Client_14D4D9700;
extern "C" Settings* g_Settings_14171F448;
extern "C" Descriptor* g_List_1696DAA18;
extern "C" bool g_Ready_168590B3B;
extern "C" int g_Count_14D41510C;
extern "C" bool g_Loaded_14D47521D;
extern "C" void* g_Callback_141720698;
extern "C" int g_Index_14183EDC8;
extern "C" void Shutdown_140781A50();
extern "C" VM* AllocateVM(void*, int, float);

// Preserve the VM factory calling convention when unused arguments are eliminated.
static DECOMP_NOINLINE VM* Create_141052D30(void*, int context, float interval,
    void* = nullptr, void* = nullptr, void* = nullptr,
    void* = nullptr, void* = nullptr, void* = nullptr)
{
    return AllocateVM(nullptr, context, interval);
}

extern "C" __declspec(dllexport) VM* CreateClientContext(int context, float interval)
{
    return Create_141052D30(nullptr, context, interval);
}

extern "C" void Warning_140464C60(const char*, ...);
extern "C" void Configure_1408B1980(VM*);
extern "C" bool Ready_1408DF7B0();
extern "C" void Bind_14104D850(VM*, void*);
extern "C" void InitBase_140716330(void*);
extern "C" void AddClass_141058BA0(VM*, Descriptor*);
extern "C" void RegisterClass_141062CB0(void*, const char*, const char*, void*, void*);
extern "C" void RegisterTypes_1408B0E00(void*, int);
extern "C" void Register_141058EA0(VM*, Entry*, void*, bool, bool);
extern "C" void Constant_1410572A0(VM*, const char*, int);
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Complete_14077D310(void*);
extern "C" byte Class_141F30CF0[];
extern "C" byte Class_141F2F8C0[];
extern "C" byte Class_141F257B0[];
extern "C" byte Class_142342DD0[];
extern "C" byte Class_14233B4B0[];
extern "C" byte Class_141F309D0[];
extern "C" byte Class_142327230[];
extern "C" byte Class_142340530[];
extern "C" void Callback_1407AEC60();
extern "C" void Bind_1408CEF60();
extern "C" void Bind_1408D3CB0();
extern "C" void Bind_14077FA50(VM*);
extern "C" void Callback_140849DB0();
extern "C" void Bind_14087FEB0();
extern "C" void Bind_1409A83A0();
extern "C" void Bind_140752BC0(VM*);
extern "C" void Bind_14077FEC0(VM*);
extern "C" void Callback_140A6ECC0();
extern "C" void Callback_140A6EC00();
extern "C" void Bind_140784ED0(VM*);
extern "C" void Bind_140774A00();
extern "C" void Bind_1405AC130();
extern "C" void Bind_1409A61E0();
extern "C" void Bind_140976810();
extern "C" void Callback_1406A6170();
extern "C" void Bind_14062E8C0();
extern "C" void Bind_1406408C0();
extern "C" void Callback_1403173D0();
extern "C" void Bind_140834FE0();
extern "C" void Callback_1401B3280();

template<bool Last>
static FORCEINLINE void Append(Arguments& args, int type)
{
    int index = args.count;
    s64 growth = s64(index + 1) - args.capacity;
    if (growth > 0)
        Grow_1401E9C50(&args, growth);
    if (Last)
    {
        u64 slot;
        _addcarry_u64(0, s64(index), 0, &slot);
        ++args.count;
        args.memory[slot] = type;
    }
    else
    {
        ++args.count;
        args.memory[index] = type;
    }
}
}

// @decomp va=0x140780cc0 symbol=InitClientScriptVM status=cleaned name=InitClientScriptVM subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitClientScriptVM()
{
    using namespace ClientScript;
    if (g_Client_14D4D9700)
        Shutdown_140781A50();
    g_Client_14D4D9700 = Create_141052D30(nullptr, 1, g_Settings_14171F448->value);
    if (!g_Client_14D4D9700)
    {
        Warning_140464C60("Couldn't start VM.\n");
        return false;
    }
    VM* vm = g_Client_14D4D9700;
    Configure_1408B1980(vm);
    if (!g_Ready_168590B3B)
    {
        if (Ready_1408DF7B0())
            g_Ready_168590B3B = true;
        vm = g_Client_14D4D9700;
    }
    vm->entity = Class_141F30CF0;
    g_Count_14D41510C = 0;
    g_Loaded_14D47521D = false;
    Bind_14104D850(vm, vm->state);
    vm = g_Client_14D4D9700;
    for (Descriptor* item = g_List_1696DAA18; item; item = item->next)
    {
        if (!item->initialized)
        {
            item->initialize();
            item->initialized = true;
            if (item->base)
                InitBase_140716330(item->base);
        }
        AddClass_141058BA0(vm, item);
    }
    void* state = g_Client_14D4D9700->state;
    RegisterClass_141062CB0(state, "ClientEntityStruct", "e", Class_141F30CF0, nullptr);
    RegisterClass_141062CB0(state, "ClientPlayerStruct", "p", Class_141F2F8C0, Class_141F30CF0);
    RegisterClass_141062CB0(state, "ClientAIStruct", "ai", Class_141F257B0, Class_141F30CF0);
    RegisterClass_141062CB0(state, "ClientWeaponStruct", "w", Class_142342DD0, Class_141F30CF0);
    RegisterClass_141062CB0(state, "ClientProjectileStruct", "proj", Class_14233B4B0, Class_141F30CF0);
    RegisterClass_141062CB0(state, "ClientTitanSoulStruct", "soul", Class_141F309D0, Class_141F30CF0);
    RegisterClass_141062CB0(state, "ClientPlayerDecoyStruct", "decoy", Class_142327230, Class_141F30CF0);
    RegisterClass_141062CB0(state, "ClientFirstPersonProxyStruct", "firstpersonproxy", Class_142340530, Class_141F30CF0);
    RegisterTypes_1408B0E00(state, 1);
    vm = g_Client_14D4D9700;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Tells the file system that a file at the exact path provided must exist in the currently loading VPK.";
        entry.name = "VPKNotifyFile";
        entry.native = "VPKNotifyFile";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_1407AEC60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    Bind_1408CEF60();
    Bind_1408D3CB0();
    Bind_14077FA50(g_Client_14D4D9700);
    vm = g_Client_14D4D9700;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.returnType = "void";
        entry.help = "";
        entry.params = "int typeIndex, asset modelAsset, asset effectAsset";
        entry.name = "ClientSidePickups_InitType";
        entry.native = "Script_ClientSidePickups_InitType_Client";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append<false>(entry.args, 5);
        Append<false>(entry.args, 34);
        Append<true>(entry.args, 34);
        entry.callback = Callback_140849DB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    Constant_1410572A0(vm, "CSPUFLAG_SPAWN_POPUP", 1);
    Constant_1410572A0(vm, "CSPUFLAG_SPAWN_POPUPEXTRA", 2);
    Constant_1410572A0(vm, "CSPUFLAG_SPAWN_CANDYBOX", 4);
    Constant_1410572A0(vm, "CSPUFLAG_SPAWN_FOR_PLAYER_DEATH", 8);
    Constant_1410572A0(vm, "CSPUFLAG_SPAWN_LONG_TIMEOUT", 16);
    Bind_14087FEB0();
    Bind_1409A83A0();
    Bind_140752BC0(g_Client_14D4D9700);
    Bind_14077FEC0(g_Client_14D4D9700);
    vm = g_Client_14D4D9700;
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "asset";
        entry.args.count = 0;
        entry.params = "string key";
        entry.name = "Minimap_GetAssetForKey";
        entry.native = "ScriptMinimap_GetAssetForKey";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.type = 41;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_140A6ECC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "float";
        entry.args.count = 0;
        entry.params = "string key";
        entry.name = "Minimap_GetFloatForKey";
        entry.native = "ScriptMinimap_GetFloatForKey";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_140A6EC00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    Bind_140784ED0(g_Client_14D4D9700);
    Bind_140774A00();
    Bind_1405AC130();
    Bind_1409A61E0();
    Bind_140976810();
    vm = g_Client_14D4D9700;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Gets the global client env_cascade_light";
        entry.name = "GetLightEnvironmentEntity";
        entry.native = "Script_GetCascadeLight";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.callback = Callback_1406A6170;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    Bind_14062E8C0();
    Bind_1406408C0();
    vm = g_Client_14D4D9700;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true if the file can be found on disk. Indicates that the file download completed successfully.";
        entry.returnType = "bool";
        entry.params = "string rpakName";
        entry.name = "IsDownloadedFileReadyForPakLoad";
        entry.native = "AssetDownloads_IsDownloadedFileReadyForPakLoad";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_1403173D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    Constant_1410572A0(g_Client_14D4D9700, "COCKPIT_PANEL_LEFT", 0);
    Constant_1410572A0(g_Client_14D4D9700, "COCKPIT_PANEL_TOP", 1);
    Constant_1410572A0(g_Client_14D4D9700, "COCKPIT_PANEL_MID", 2);
    Constant_1410572A0(g_Client_14D4D9700, "COCKPIT_PANEL_BOTTOM", 3);
    Constant_1410572A0(g_Client_14D4D9700, "COCKPIT_PANEL_RIGHT", 4);
    Constant_1410572A0(g_Client_14D4D9700, "COCKPIT_PANEL_COUNT", 5);
    g_Index_14183EDC8 = -1;
    if (g_Callback_141720698)
        Bind_140834FE0();
    Complete_14077D310(state);
    g_Client_14D4D9700->context = nullptr;
    g_Client_14D4D9700->callback = Callback_1401B3280;
    return true;
}
