#include "tier0/platform.h"
#include "vscript/script_instance.h"

using namespace ScriptBinding;

struct PhysEntHandleA00P3;
extern "C" void* C_TitanSoul_GetHandleA00_P3(PhysEntHandleA00P3* self); // 0x1405acde0
extern "C" bool Client_TestFloat_1406BD854(void* entity, float value);
extern "C" void Client_PushEntity_1405A90B0(VM* vm, void* entity);
extern "C" float g_clientFloat_14D415298;
extern "C" float g_clientFloat_14D474E0C;
extern "C" float g_clientFloat_141720634;
extern "C" float g_clientFloat_14171FB2C;

static FORCEINLINE int SetClientFloat(VM* vm, float& target)
{
    const Value& arg = vm->args[1];
    const float value = arg.type == 0x05000004 ? arg.number : static_cast<float>(arg.integer);
    SharedState* shared = vm->shared;
    target = value;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

struct IResourcePrecacher
{
    virtual void Cache(s32 type, const char* name, bool bPrecache, void* extra) = 0;
};

struct IClientCommandService
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void* FindCommand(const char* name) = 0;
};
extern "C" IClientCommandService* g_clientService_14D415040;

extern "C" u8 g_HudMgrStorage[]; // 0x1422cae10
extern "C" void* HudMgr_FindElement(void* manager, const char* name); // 0x1406f1780
extern "C" void CHudMenu_ShowMenu_1407250B0(void* menu, void* message);
extern "C" void CHudMessage_Dispatch_1407271F0(void* hud, void* message);
extern "C" void* ParticleMgr_Get(); // 0x14072c760
extern "C" void ParticleMgr_Reset_14072F880(void* manager);
extern "C" u8 MaterialProxy_Init_1406E7910(void* self, void* material, void* keys);
extern int g_nActiveHudElemsCount; // 0x1647b4fd0
extern void** g_ppActiveHudElems; // 0x1647b4fb8
extern void HudElem_DestroyFlag(void* element, bool flag); // 0x140751680
extern "C" u8 g_clientBuffer_16432BFC8[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void Client_Reset_140644F10();
extern "C" void* g_pScriptVMClient; // 0x14d4d9700
extern "C" void* g_clientCallback_141722728;
extern "C" void ScriptVM_CallCallback(void*, void*, void*, int, void*, void*); // 0x141055bf0
extern "C" void* Script_GetPanel_1407861B0(void* object);
extern "C" void Panel_Update_1409ACBF0(void* panel);
extern "C" void Panel_Update_1409ACD60(void* panel);

struct ClientSymbolEntry
{
    int value;
    u16 symbol;
    u16 flags;
};
struct ClientSymbolTable
{
    ClientSymbolEntry* entries;
    u64 capacity;
    u64 reserved;
    int count;
};
extern "C" ClientSymbolTable g_clientTable_1647BEE50;
extern "C" void* g_clientSymbols_1647D8B58;
extern "C" int g_clientMaxValue_14D4D9650;
extern "C" int ClientTable_Append_140533710(ClientSymbolTable* table);
extern "C" u16 ClientSymbols_Insert_1401B4CB0(void* symbols, const char* key, int* index);

// @decomp va=0x1406adb20 symbol=ClientScript_TestEntityFloat status=cleaned name=sub_1406adb20 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_TestEntityFloat(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    float value = arg.type == 0x05000004 ? arg.number : static_cast<float>(arg.integer);
    SQ_PushBool_141061CD0(vm, Client_TestFloat_1406BD854(entity, value));
    return Finish(vm, 1);
}

// @decomp va=0x1406b1940 symbol=ClientScript_GetTitanSoulEntity status=cleaned name=sub_1406b1940 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_GetTitanSoulEntity(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Client_PushEntity_1405A90B0(vm, C_TitanSoul_GetHandleA00_P3(static_cast<PhysEntHandleA00P3*>(entity)));
    return Finish(vm, 1);
}

// @decomp va=0x1406d1df0 symbol=Client_PrecacheError status=cleaned name=sub_1406d1df0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PrecacheError(IResourcePrecacher* precacher, bool precache)
{
    precacher->Cache(2, "error", precache, nullptr);
}

// @decomp va=0x1406fe5b0 symbol=Client_FindEscape status=cleaned name=sub_1406fe5b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_FindEscape()
{
    return g_clientService_14D415040->FindCommand("escape");
}

// @decomp va=0x140724060 symbol=CHudMenu_ForwardShowMenu status=cleaned name=sub_140724060 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudMenu_ForwardShowMenu(void* message)
{
    if (void* menu = HudMgr_FindElement(g_HudMgrStorage, "CHudMenu"))
        CHudMenu_ShowMenu_1407250B0(menu, message);
}

// @decomp va=0x1407258c0 symbol=CHudMessage_ForwardDispatch status=cleaned name=sub_1407258c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudMessage_ForwardDispatch(void* message)
{
    if (void* hud = HudMgr_FindElement(g_HudMgrStorage, "CHudMessage"))
        CHudMessage_Dispatch_1407271F0(hud, message);
}

// @decomp va=0x14072fc40 symbol=Client_ResetParticles status=cleaned name=sub_14072fc40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ResetParticles()
{
    ParticleMgr_Reset_14072F880(ParticleMgr_Get());
}

// @decomp va=0x14073aab0 symbol=CPlayerTeamMatchProxy_Init status=cleaned name=CPlayerTeamMatchProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPlayerTeamMatchProxy_Init(void* self, void* material, void* keys)
{
    return MaterialProxy_Init_1406E7910(self, material, keys) != 0;
}

// @decomp va=0x140753bf0 symbol=Client_ClearHudElements status=cleaned name=sub_140753bf0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ClearHudElements()
{
    for (int i = g_nActiveHudElemsCount - 1; i >= 0; --i)
    {
        void* element = g_ppActiveHudElems[i];
        if (element)
            HudElem_DestroyFlag(element, true);
    }
}

// @decomp va=0x140765e40 symbol=Client_ResetLocked status=cleaned name=sub_140765e40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ResetLocked()
{
    EnterCriticalSection(g_clientBuffer_16432BFC8);
    Client_Reset_140644F10();
    LeaveCriticalSection(g_clientBuffer_16432BFC8);
}

// @decomp va=0x140782a60 symbol=Client_InvokeCallback_140782A60 status=cleaned name=sub_140782a60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_InvokeCallback_140782A60()
{
    if (g_clientCallback_141722728)
        ScriptVM_CallCallback(g_pScriptVMClient, g_clientCallback_141722728, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x140789190 symbol=ClientScript_UpdatePanel_140789190 status=cleaned name=sub_140789190 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientScript_UpdatePanel_140789190(void* object)
{
    Panel_Update_1409ACBF0(Script_GetPanel_1407861B0(object));
}

// @decomp va=0x140789330 symbol=ClientScript_UpdatePanel_140789330 status=cleaned name=sub_140789330 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientScript_UpdatePanel_140789330(void* object)
{
    Panel_Update_1409ACD60(Script_GetPanel_1407861B0(object));
}

// @decomp va=0x1407b1410 symbol=ClientScript_SetFloat_14D415298 status=cleaned name=sub_1407b1410 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_SetFloat_14D415298(VM* vm)
{
    return SetClientFloat(vm, g_clientFloat_14D415298);
}

// @decomp va=0x1407b1470 symbol=ClientScript_SetFloat_14D474E0C status=cleaned name=sub_1407b1470 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_SetFloat_14D474E0C(VM* vm)
{
    return SetClientFloat(vm, g_clientFloat_14D474E0C);
}

// @decomp va=0x1407b14d0 symbol=ClientScript_SetFloat_141720634 status=cleaned name=sub_1407b14d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_SetFloat_141720634(VM* vm)
{
    return SetClientFloat(vm, g_clientFloat_141720634);
}

// @decomp va=0x1407b1530 symbol=ClientScript_SetFloat_14171FB2C status=cleaned name=sub_1407b1530 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_SetFloat_14171FB2C(VM* vm)
{
    return SetClientFloat(vm, g_clientFloat_14171FB2C);
}

// @decomp va=0x1407ba1c0 symbol=Client_RegisterSymbol status=cleaned name=sub_1407ba1c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_RegisterSymbol(const char* key, int value)
{
    int index = ClientTable_Append_140533710(&g_clientTable_1647BEE50);
    ClientSymbolEntry& entry = g_clientTable_1647BEE50.entries[index];
    entry.value = value;
    int symbolIndex = index;
    entry.symbol = ClientSymbols_Insert_1401B4CB0(g_clientSymbols_1647D8B58, key, &symbolIndex);
    entry.flags = 0;
    int maximum = g_clientMaxValue_14D4D9650;
    if (value > maximum)
        maximum = value;
    g_clientMaxValue_14D4D9650 = maximum;
}
