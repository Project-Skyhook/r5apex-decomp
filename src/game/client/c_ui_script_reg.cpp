// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "vscript/script_registration.h"

extern "C" void*** g_scriptService_14D415040;
extern "C" int g_Slot_14D4DCF8C;
extern "C" bool g_bMenuNavigationDisabled_14D4108BD;
extern "C" void SetAbilityBinding_140774780(int player, int index, const char* binding, const char* alternate, int flags);

namespace
{
template<size_t Offset, typename Result, typename... Args>
FORCEINLINE Result ClientService(Args... args)
{
    using Query = Result (*)(void*, Args...);
    return reinterpret_cast<Query>((*g_scriptService_14D415040)[Offset / sizeof(void*)])(g_scriptService_14D415040, args...);
}
}

namespace
{
struct GameUIBlur
{
    byte pad[0x3dc];
    bool enabled;
};
extern "C" GameUIBlur* g_GameUI_14D4DCFE8;
extern "C" float g_BlurAmount_14D4752AC;
extern "C" bool ValidateCommandName_140C45B60(const char*);
}

// @decomp va=0x1407872b0 symbol=Script_SetBlurEnabled status=cleaned name=Script_SetBlurEnabled subsys=client_entities
extern "C" void Script_SetBlurEnabled(bool enabled)
{
    g_GameUI_14D4DCFE8->enabled = enabled;
    g_BlurAmount_14D4752AC = enabled ? 1.0f : 0.0f;
}

// @decomp va=0x1407872e0 symbol=UIScript_SaveGame_Load status=cleaned name=UIScript_SaveGame_Load subsys=client_entities
extern "C" void UIScript_SaveGame_Load(const char* name)
{
    ValidateCommandName_140C45B60(name);
}

// @decomp va=0x1407872f0 symbol=Script_ClientCommand status=cleaned name=Script_ClientCommand subsys=client_entities
extern "C" void Script_ClientCommand(const char* command)
{
    ClientService<0xb8, void>(command);
}

// @decomp va=0x14078c640 symbol=UIScript_AreWeInCommunity status=cleaned name=UIScript_AreWeInCommunity subsys=client_entities
extern "C" DECOMP_NOINLINE bool UIScript_AreWeInCommunity(int community)
{
    return ClientService<0xd28, bool>(community);
}

// @decomp va=0x14078c660 symbol=UIScript_JoinCommunity status=cleaned name=UIScript_JoinCommunity subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_JoinCommunity(int community)
{
    ClientService<0xd18, void>(community);
}

// @decomp va=0x14078c680 symbol=UIScript_Communities_SubscribeToChatroomPartyChannel status=cleaned name=UIScript_Communities_SubscribeToChatroomPartyChannel subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_Communities_SubscribeToChatroomPartyChannel(const char* accessToken, const char* fromId)
{
    ClientService<0xcf0, void>(accessToken, fromId);
}

// @decomp va=0x14078c6a0 symbol=UIScript_LeaveCommunity status=cleaned name=UIScript_LeaveCommunity subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_LeaveCommunity(int community)
{
    ClientService<0xd20, void>(community);
}

// @decomp va=0x14078c6c0 symbol=UIScript_SetActiveCommunity status=cleaned name=UIScript_SetActiveCommunity subsys=client_entities
extern "C" DECOMP_NOINLINE bool UIScript_SetActiveCommunity(int community)
{
    return ClientService<0xd30, bool>(community);
}

// @decomp va=0x14078c6e0 symbol=UIScript_ReportCommunity status=cleaned name=UIScript_ReportCommunity subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_ReportCommunity(int community, int reason)
{
    ClientService<0xd40, void>(community, reason);
}

// @decomp va=0x14078c700 symbol=UIScript_ReportInboxMessage status=cleaned name=UIScript_ReportInboxMessage subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_ReportInboxMessage(int message, int reason)
{
    ClientService<0xd48, void>(message, reason);
}

// @decomp va=0x14078c720 symbol=UIScript_RequestFaction status=cleaned name=UIScript_RequestFaction subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_RequestFaction(const char* faction)
{
    ClientService<0xc90, void>(faction);
}

// @decomp va=0x140790900 symbol=UIScript_Inbox_GetMessageIdByIndex status=cleaned name=UIScript_Inbox_GetMessageIdByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetMessageIdByIndex(int index)
{
    return ClientService<0xdb0, int>(index);
}

// @decomp va=0x140790920 symbol=UIScript_Inbox_GetNextMessageId status=cleaned name=UIScript_Inbox_GetNextMessageId subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetNextMessageId(int id)
{
    return ClientService<0xdb8, int>(id);
}

// @decomp va=0x140790940 symbol=UIScript_Inbox_GetPrevMessageId status=cleaned name=UIScript_Inbox_GetPrevMessageId subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetPrevMessageId(int id)
{
    return ClientService<0xdc0, int>(id);
}

// @decomp va=0x140791600 symbol=UIScript_Inbox_MarkMessageRead status=cleaned name=UIScript_Inbox_MarkMessageRead subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_Inbox_MarkMessageRead(int id)
{
    return ClientService<0xdc8, void>(id);
}

// @decomp va=0x140791620 symbol=UIScript_Inbox_GetNoteIdByIndex status=cleaned name=UIScript_Inbox_GetNoteIdByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetNoteIdByIndex(int index)
{
    return ClientService<0xdf8, int>(index);
}

// @decomp va=0x140791640 symbol=UIScript_Inbox_GetNextNoteId status=cleaned name=UIScript_Inbox_GetNextNoteId subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetNextNoteId(int id)
{
    return ClientService<0xe00, int>(id);
}

// @decomp va=0x140791660 symbol=UIScript_Inbox_GetPrevNoteId status=cleaned name=UIScript_Inbox_GetPrevNoteId subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetPrevNoteId(int id)
{
    return ClientService<0xe08, int>(id);
}

// @decomp va=0x140791680 symbol=UIScript_Inbox_MarkNoteRead status=cleaned name=UIScript_Inbox_MarkNoteRead subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_Inbox_MarkNoteRead(int id)
{
    return ClientService<0xe10, void>(id);
}

// @decomp va=0x1407916a0 symbol=UIScript_Inbox_GetEventIdByIndex status=cleaned name=UIScript_Inbox_GetEventIdByIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetEventIdByIndex(int index)
{
    return ClientService<0xe30, int>(index);
}

// @decomp va=0x1407916c0 symbol=UIScript_Inbox_GetNextEventId status=cleaned name=UIScript_Inbox_GetNextEventId subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetNextEventId(int id)
{
    return ClientService<0xe38, int>(id);
}

// @decomp va=0x1407916e0 symbol=UIScript_Inbox_GetPrevEventId status=cleaned name=UIScript_Inbox_GetPrevEventId subsys=client_entities
extern "C" DECOMP_NOINLINE int UIScript_Inbox_GetPrevEventId(int id)
{
    return ClientService<0xe40, int>(id);
}

// @decomp va=0x140791700 symbol=UIScript_Inbox_MarkEventRead status=cleaned name=UIScript_Inbox_MarkEventRead subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_Inbox_MarkEventRead(int id)
{
    return ClientService<0xe48, void>(id);
}

// @decomp va=0x140791720 symbol=UIScript_BroadcastCommunityMessage status=cleaned name=UIScript_BroadcastCommunityMessage subsys=client_entities
extern "C" DECOMP_NOINLINE void UIScript_BroadcastCommunityMessage(int community, const char* message)
{
    ClientService<0xe50, void>(community, message);
}

// @decomp va=0x140791740 symbol=ScriptUI_SetAbilityBinding status=cleaned name=ScriptUI_SetAbilityBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptUI_SetAbilityBinding(void*, int index, const char* binding, const char* alternate, int flags)
{
    SetAbilityBinding_140774780(g_Slot_14D4DCF8C, index, binding, alternate, flags);
}

// @decomp va=0x140791750 symbol=Script_LaunchExternalWebBrowser status=cleaned name=Script_LaunchExternalWebBrowser subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_LaunchExternalWebBrowser(const char* url, int flags)
{
    ClientService<0xb80, void>(url, flags);
}

// @decomp va=0x140791770 symbol=Script_SetMenuNavigationDisabled status=cleaned name=Script_SetMenuNavigationDisabled subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetMenuNavigationDisabled(bool disabled)
{
    g_bMenuNavigationDisabled_14D4108BD = disabled;
}

namespace UIScriptRegistration
{
using ScriptRegistration::ParamVec;
using ScriptRegistration::ScriptFuncBinding;
} // namespace UIScriptRegistration

using namespace UIScriptRegistration;

extern "C"
{
    extern void* g_pUIScriptVM_14D4151F0;
    void ui_helper_140791960(const char* name);
    void ui_reg_tail_14088B690(void* vm, bool bFlag);
    void ui_bind_140317360(ScriptFuncBinding* b, void* fn);
    void ui_bind_1406981B0(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698220(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698290(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698D50(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698DC0(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698E30(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698EA0(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698F10(ScriptFuncBinding* b, void* fn);
    void ui_bind_140698FB0(ScriptFuncBinding* b, void* fn);
    void ui_bind_1406993D0(ScriptFuncBinding* b, void* fn);
    void ui_bind_140699E40(ScriptFuncBinding* b, void* fn);
    void ui_bind_14069B910(ScriptFuncBinding* b, void* fn);
    void ui_bind_14069C2C0(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6840(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6960(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6A00(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6AA0(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6B70(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6BE0(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6C80(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A6D20(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A7160(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A7330(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A75C0(ScriptFuncBinding* b, void* fn);
    void ui_bind_1407A7E40(ScriptFuncBinding* b, void* fn);
    void ui_fn_1401F9930();
    void ui_fn_1401FF240();
    void ui_fn_1403B4850();
    void ui_fn_140722950();
    void ui_fn_1407724F0();
    void ui_fn_140772580();
    void ui_fn_140772840();
    void ui_fn_140772880();
    void ui_fn_140772950();
    void ui_fn_140772990();
    void ui_fn_140772B00();
    void ui_fn_140786230();
    void ui_fn_140786340();
    void ui_fn_1407864A0();
    void ui_fn_140786660();
    void ui_fn_140786A40();
    void ui_fn_140786B70();
    void ui_fn_140786CD0();
    void ui_fn_140786D80();
    void ui_fn_140786FF0();
    void ui_fn_1407870D0();
    void ui_fn_140787130();
    void ui_fn_140787260();
    void ui_fn_140787310();
    void ui_fn_140787BD0();
    void ui_fn_1407886A0();
    void ui_fn_1407886F0();
    void ui_fn_140788CD0();
    void ui_fn_140788D20();
    void ui_fn_140788D40();
    void ui_fn_140788D60();
    void ui_fn_140788E20();
    void ui_fn_140788EE0();
    void ui_fn_140788F10();
    void ui_fn_140788F30();
    void ui_fn_140788F50();
    void ui_fn_140788F70();
    void ui_fn_140788FF0();
    void ui_fn_140789010();
    void ui_fn_140789090();
    void ui_fn_140789110();
    void ui_fn_140789190();
    void ui_fn_1407891B0();
    void ui_fn_140789330();
    void ui_fn_140789350();
    void ui_fn_140789430();
    void ui_fn_1407894A0();
    void ui_fn_1407894E0();
    void ui_fn_140789520();
    void ui_fn_140789570();
    void ui_fn_140789580();
    void ui_fn_140789620();
    void ui_fn_1407896C0();
    void ui_fn_140789700();
    void ui_fn_140789DE0();
    void ui_fn_140789EB0();
    void ui_fn_14078D040();
    void ui_fn_14078D120();
    void ui_fn_14078D260();
    void ui_fn_14078DEA0();
    void ui_fn_1407915B0();
    void ui_fn_1407915D0();
    void ui_fn_140791780();
    void ui_fn_1407918B0();
    void ui_fn_1408CECF0();
    void ui_ad_0();
    void ui_ad_1();
    void ui_ad_2();
    void ui_ad_3();
    void ui_ad_4();
    void ui_ad_5();
    void ui_ad_6();
    void ui_ad_7();
    void ui_ad_10();
    void ui_ad_11();
    void ui_ad_12();
    void ui_ad_13();
    void ui_ad_14();
    void ui_ad_15();
    void ui_ad_16();
    void ui_ad_17();
    void ui_ad_18();
    void ui_ad_19();
    void ui_ad_20();
    void ui_ad_21();
    void ui_ad_22();
    void ui_ad_23();
    void ui_ad_24();
    void ui_ad_25();
    void ui_ad_26();
    void ui_ad_27();
    void ui_ad_28();
    void ui_ad_29();
    void ui_ad_30();
    void ui_ad_31();
    void ui_ad_32();
    void ui_ad_33();
    void ui_ad_34();
    void ui_ad_35();
    void ui_ad_36();
    void ui_ad_37();
    void ui_ad_38();
    void ui_ad_39();
    void ui_ad_40();
    void ui_ad_41();
    void ui_ad_42();
    void ui_ad_43();
    void ui_ad_44();
    void ui_ad_45();
    void ui_ad_46();
    void ui_ad_47();
    void ui_ad_48();
    void ui_ad_49();
    void ui_ad_50();
    void ui_ad_57();
    void ui_ad_58();
    void ui_ad_59();
    void ui_ad_60();
    void ui_ad_61();
    void ui_ad_67();
    void ui_ad_68();
    void ui_ad_69();
    void ui_ad_70();
    void ui_ad_71();
    void ui_ad_72();
    void ui_ad_73();
    void ui_ad_74();
    void ui_ad_75();
    void ui_ad_76();
    void ui_ad_77();
    void ui_ad_81();
    void ui_ad_82();
    void ui_ad_83();
    void ui_ad_84();
    void ui_ad_85();
    void ui_ad_86();
    void ui_ad_87();
    void ui_ad_88();
    void ui_ad_89();
    void ui_ad_90();
    void ui_ad_91();
    void ui_ad_92();
    void ui_ad_93();
    void ui_ad_94();
    void ui_ad_95();
    void ui_ad_96();
    void ui_ad_97();
    void ui_ad_98();
    void ui_ad_99();
    void ui_ad_100();
    void ui_ad_101();
    void ui_ad_102();
    void ui_ad_103();
    void ui_ad_104();
    void ui_ad_105();
    void ui_ad_106();
    void ui_ad_107();
    void ui_ad_108();
    void ui_ad_109();
    void ui_ad_110();
    void ui_ad_111();
    void ui_ad_112();
    void ui_ad_113();
    void ui_ad_114();
    void ui_ad_115();
    void ui_ad_116();
    void ui_ad_117();
    void ui_ad_118();
    void ui_ad_119();
    void ui_ad_120();
    void ui_ad_121();
    void ui_ad_122();
    void ui_ad_123();
    void ui_ad_124();
    void ui_ad_125();
    void ui_ad_126();
    void ui_ad_127();
    void ui_ad_128();
    void ui_ad_129();
    void ui_ad_130();
    void ui_ad_131();
    void ui_ad_132();
    void ui_ad_133();
    void ui_ad_134();
    void ui_ad_135();
    void ui_ad_136();
    void ui_ad_137();
    void ui_ad_138();
    void ui_ad_139();
    void ui_ad_140();
    void ui_ad_141();
    void ui_ad_142();
    void ui_ad_143();
    void ui_ad_144();
    void ui_ad_145();
    void ui_ad_146();
    void ui_ad_147();
    void ui_ad_148();
    void ui_ad_149();
    void ui_ad_150();
    void ui_ad_151();
    void ui_ad_152();
    void ui_ad_153();
    void ui_ad_154();
    void ui_ad_155();
    void ui_ad_156();
    void ui_ad_157();
    void ui_ad_161();
    void ui_ad_162();
    void ui_ad_163();
    void ui_ad_164();
    void ui_ad_165();
    void ui_ad_166();
    void ui_ad_167();
    void ui_ad_168();
    void ui_ad_169();
    void ui_ad_170();
    void ui_ad_171();
    void ui_ad_172();
    void ui_ad_173();
    void ui_ad_174();
    void ui_ad_175();
    void ui_ad_176();
    void ui_ad_177();
    void ui_ad_178();
    void ui_ad_179();
    void ui_ad_180();
    void ui_ad_181();
    void ui_ad_182();
    void ui_ad_183();
    void ui_ad_184();
    void ui_ad_185();
    void ui_ad_186();
    void ui_ad_187();
    void ui_ad_188();
    void ui_ad_189();
    void ui_ad_190();
    void ui_ad_191();
    void ui_ad_192();
    void ui_ad_193();
    void ui_ad_194();
    void ui_ad_195();
    void ui_ad_196();
    void ui_ad_197();
    void ui_ad_198();
    void ui_ad_199();
    void ui_ad_200();
    void ui_ad_201();
    void ui_ad_202();
    void ui_ad_203();
    void ui_ad_204();
    void ui_ad_205();
    void ui_ad_206();
    void ui_ad_219();
    void ui_ad_220();
    void ui_ad_221();
    void ui_ad_222();
    void ui_ad_223();
    void ui_ad_224();
    void ui_ad_225();
    void ui_ad_226();
    void ui_ad_227();
    void ui_ad_228();
    void ui_ad_229();
    void ui_ad_230();
    void ui_ad_231();
    void ui_ad_232();
    void ui_ad_233();
    void ui_ad_234();
    void ui_ad_235();
    void ui_ad_236();
    void ui_ad_237();
    void ui_ad_238();
    void ui_ad_239();
    void ui_ad_240();
    void ui_ad_241();
    void ui_ad_242();
    void ui_ad_243();
    void ui_ad_244();
    void ui_ad_245();
    void ui_ad_246();
    void ui_ad_247();
    void ui_ad_248();
    void ui_ad_249();
    void ui_ad_250();
    void ui_ad_251();
    void ui_ad_252();
    void ui_ad_253();
    void ui_ad_254();
    void ui_ad_259();
    void ui_ad_260();
    void ui_ad_261();
    void ui_ad_262();
    void ui_ad_263();
    void ui_ad_264();
    void ui_ad_265();
    void ui_ad_266();
    void ui_ad_267();
    void ui_ad_268();
    void ui_ad_269();
    void ui_ad_270();
    void ui_ad_271();
    void ui_ad_272();
    void ui_ad_273();
    void ui_ad_274();
    void ui_ad_275();
    void ui_ad_276();
    void ui_ad_277();
    void ui_ad_278();
    void ui_ad_279();
    void ui_ad_280();
    void ui_ad_281();
    void ui_ad_282();
    void ui_ad_283();
    void ui_ad_284();
    void ui_ad_285();
    void ui_ad_286();
    void ui_ad_287();
    void ui_ad_288();
    void ui_ad_289();
    void ui_ad_290();
    void ui_ad_291();
    void ui_ad_292();
    void ui_ad_293();
    void ui_ad_294();
    void ui_ad_295();
    void ui_ad_296();
    void ui_ad_297();
    void ui_ad_298();
    void ui_ad_299();
    void ui_ad_300();
    void ui_ad_301();
    void ui_ad_302();
    void ui_ad_303();
    void ui_ad_304();
    void ui_ad_305();
    void ui_ad_306();
    void ui_ad_307();
    void ui_ad_308();
}

// @decomp va=0x140791b80 symbol=RegisterUIScriptFuncs_140791B80 status=cleaned name=Client_RegisterUIScriptFunctions subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterUIScriptFuncs_140791B80()
{
    void* vm = g_pUIScriptVM_14D4151F0;
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the current sound volume as a float 0 to 1.";
        b.m_ParamVec.Clear();
        b.m_nReturnType = 1;
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetSoundVolume";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetSoundVolume";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Set the current sound volume as a float 0 to 1.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetSoundVolume";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetSoundVolume";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1406993D0(&b, (void*)&ui_fn_1407724F0);
        b.m_pAdapter = (void*)&ui_ad_1;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the current joy invert as a float.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetJoyInvert";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetJoyInvert";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_2;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Set the current joy invert as a float.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetJoyInvert";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetJoyInvert";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698EA0(&b, (void*)&ui_fn_140772580);
        b.m_pAdapter = (void*)&ui_ad_3;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the binding for the given +ability command.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetAbilityBinding";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptUI_SetAbilityBinding";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6840(&b, (void*)&ScriptUI_SetAbilityBinding);
        b.m_pAdapter = (void*)&ui_ad_4;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsGamepadPS4";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsGamepadPS4";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_5;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszReturnType = "string";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string format, ...";
        b.m_nFlags = 0;
        b.m_pszScriptName = "Localize";
        b.m_pszFunction = "Script_Localize";
        b.m_pAdapter = (void*)&ui_ad_6;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "int loadoutIndex";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "IsBTLoadoutUnlocked";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_Script_IsBTLoadoutUnlocked";
        b.m_pszReturnType = "bool";
        b.m_nFlags = 0;
        ui_bind_140698220(&b, (void*)&ui_fn_1408CECF0);
        b.m_pAdapter = (void*)&ui_ad_7;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    CSquirrelVM_RegisterConstant(vm, "WEBBROWSER_FLAG_NONE", 0);
    CSquirrelVM_RegisterConstant(vm, "WEBBROWSER_FLAG_MUTEGAME", 1);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszReturnType = "void";
        b.m_nParamCount = 0;
        b.m_pszArgTypes = "string urlText, int flags";
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "LaunchExternalWebBrowser";
        b.m_pszFunction = "Script_LaunchExternalWebBrowser";
        b.m_nFlags = 0;
        ui_bind_1407A6960(&b, (void*)&Script_LaunchExternalWebBrowser);
        b.m_pAdapter = (void*)&ui_ad_10;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Launch a browser to link your steam account";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "LinkSteamAccount";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_LinkSteamAccount";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_11;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Launch a browser to unlink your steam account";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "UnlinkSteamAccount";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_UnlinkSteamAccount";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_12;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns 1 if linked, 0 if not linked, and -1 if unknown";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetSteamAccountStatus";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetSteamLinkStatus";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_13;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Tells the game to update the online status of non-Origin friends";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "UpdateFriendsList";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_UpdateFriends";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_14;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Takes a .res file and creates a menu from it.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "string name, asset resFile";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "CreateMenu";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Script_CreateMenu";
        b.m_pszReturnType = "var";
        b.m_nFlags = 0;
        ui_bind_1407A6A00(&b, (void*)&ui_fn_140786230);
        b.m_pAdapter = (void*)&ui_ad_15;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Like CreateMenu, but with special functionality for the key binding menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CreateKeyBindingPanel";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_CreateKeyBindingPanel";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "var";
        b.m_pszArgTypes = "var parentPanel, string name, asset resFile";
        b.m_nFlags = 0;
        ui_bind_1407A6AA0(&b, (void*)&ui_fn_140786340);
        b.m_pAdapter = (void*)&ui_ad_16;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Like CreateMenu, but with special functionality for video options";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CreateVideoOptionsPanel";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_CreateVideoOptionsPanel";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "var";
        b.m_pszArgTypes = "var parentPanel, string name, asset resFile";
        b.m_nFlags = 0;
        ui_bind_1407A6AA0(&b, (void*)&ui_fn_1407864A0);
        b.m_pAdapter = (void*)&ui_ad_17;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Opens a menu created by CreateMenu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "OpenMenu";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_OpenMenu";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140786CD0);
        b.m_pAdapter = (void*)&ui_ad_18;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Closes a menu created by CreateMenu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CloseMenu";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_CloseMenu";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140786D80);
        b.m_pAdapter = (void*)&ui_ad_19;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "If set to true, this menu will listen to commands, not button presses. Mouse input will still work.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetMenuReceivesCommands";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetMenuReceivesCommands";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6BE0(&b, (void*)&ui_fn_140786A40);
        b.m_pAdapter = (void*)&ui_ad_20;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "If menu is set to listen to commands, these commands will pass through (will NOT be sent to the menu).";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "AddCommandForMenuToPassThrough";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_AddCommandForMenuToPassThrough";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6C80(&b, (void*)&ui_fn_140786B70);
        b.m_pAdapter = (void*)&ui_ad_21;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the focused element";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetFocus";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetFocus";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_22;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 35;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the mouse focused element";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMouseFocus";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetMouseFocus";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_23;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 35;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Resets the focus to default for the menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "FocusDefaultMenuItem";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_FocusDefaultMenuItem";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140786FF0);
        b.m_pAdapter = (void*)&ui_ad_24;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Remembers the currently focused item, so that it will be refocused the next time the menu is opened. (This normally happens when closing the menu.)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SaveFocusedItemForReopen";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SaveFocusedItemForReopen";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_1407870D0);
        b.m_pAdapter = (void*)&ui_ad_25;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets a list of elements within the given menu with the given classname";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszReturnType = "array< var >";
        b.m_nParamCount = 0;
        b.m_pszArgTypes = "var menu, string classname";
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "GetElementsByClassname";
        b.m_pszFunction = "Script_GetElementsByClassname";
        b.m_nFlags = 0;
        ui_bind_1407A6D20(&b, (void*)&ui_fn_140787130);
        b.m_pAdapter = (void*)&ui_ad_26;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets blurring of background behind menus";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetBlurEnabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetBlurEnabled";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698EA0(&b, (void*)&Script_SetBlurEnabled);
        b.m_pAdapter = (void*)&ui_ad_27;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns whether background is blurred";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsBlurEnabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsBlurEnabled";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_28;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the mouse cursor to be visible";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetMouseCursorVisible";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SetMouseCursorVisible";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698EA0(&b, (void*)&ui_fn_140786660);
        b.m_pAdapter = (void*)&ui_ad_29;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns whether the game is connected to a server";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsConnected";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_IsConnected";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_30;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns whether the game is fully connected to a server";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsFullyConnected";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsFullyConnected";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_31;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sends a client command to the server";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ClientCommand";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_ClientCommand";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&Script_ClientCommand);
        b.m_pAdapter = (void*)&ui_ad_32;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Do a restore,  SaveGame_Load( string saveName )";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SaveGame_Load";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SaveGame_Load";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&UIScript_SaveGame_Load);
        b.m_pAdapter = (void*)&ui_ad_33;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Checks if a file is ok to use. SaveGame_IsValid( string saveName )";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SaveGame_IsLoadable";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SaveGame_IsLoadable";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140317360(&b, (void*)&ui_fn_1401F9930);
        b.m_pAdapter = (void*)&ui_ad_34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Checks if a file is ok to use. SaveGame_IsValid( string saveName )";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SaveGame_IsReadable";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SaveGame_IsReadable";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140317360(&b, (void*)&ui_fn_1401F9930);
        b.m_pAdapter = (void*)&ui_ad_35;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Return the script version of a save load. SaveGame_GetVersion( string saveName ";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SaveGame_GetVersion";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SaveGame_GetVersion";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1406981B0(&b, (void*)&ui_fn_1403B4850);
        b.m_pAdapter = (void*)&ui_ad_36;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Return the script start point of a save load. SaveGame_GetStartPoint( string saveName ";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SaveGame_GetStartPoint";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SaveGame_GetStartPoint";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1406981B0(&b, (void*)&ui_fn_1403B4850);
        b.m_pAdapter = (void*)&ui_ad_37;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Return the map name of a save load. SaveGame_GetMapName( string saveName ";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SaveGame_GetMapName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SaveGame_GetMapName";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140699E40(&b, (void*)&ui_fn_1401FF240);
        b.m_pAdapter = (void*)&ui_ad_38;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Suspend live streaming";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "LiveStream_Suspend";
        b.m_pszFunction = "LiveStream_Suspend";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&ui_ad_39;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Resume live streaming";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "LiveStream_Resume";
        b.m_pszFunction = "LiveStream_Resume";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&ui_ad_40;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Does the Account have EA Access?( Only call when we have a active user )";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Script_UserHasEAAccess";
        b.m_pszFunction = "Script_UserHasEAAccess";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_41;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the team of the local player";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetTeam";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetTeam";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_42;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_pszReturnType = "result";
        b.m_pParamTypes = ".s";
        b.m_pszScriptName = "GetPersistentVar";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "ScriptUI_GetPersistentVar";
        b.m_pszArgTypes = "\"variableName\"";
        b.m_pAdapter = (void*)&ui_ad_43;
        b.m_nReturnType = 33;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = ".s";
        b.m_pszScriptName = "GetPersistentVarAsInt";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptUI_GetPersistentVarAsInt";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_44;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "\"variableName\"";
        b.m_nReturnType = 5;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsPersistenceAvailable";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptUI_IsPersistenceAvailable";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_45;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetXP";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_46;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetXP";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetLevel";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_47;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetLevel";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetGen";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_48;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetGen";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetRank";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_49;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetRank";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DoesUserHaveTwitchPrimeReward";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_DoesUserHaveTwitchPrimeReward";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140317360(&b, (void*)&ui_fn_140787310);
        b.m_pAdapter = (void*)&ui_ad_50;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    ui_helper_140791960("GetPersistentVar");
    ui_helper_140791960("GetPersistentVarAsInt");
    ui_helper_140791960("GetXP");
    ui_helper_140791960("GetLevel");
    ui_helper_140791960("GetGen");
    ui_helper_140791960("GetRank");
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPINNucleusId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptUI_GetPINNucleusId";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_57;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetPINNucleusPid";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_58;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetPINNucleusPid";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetPINPlatformId";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_59;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetPINPlatformId";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetPlayerPINPlatformName";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_60;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetPlayerPINPlatformName";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "ScriptUI_GetPlayerPINTitleId";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_61;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetPlayerPINTitleId";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    ui_helper_140791960("GetPINNucleusId");
    ui_helper_140791960("GetPINNucleusPid");
    ui_helper_140791960("GetPINPlatformId");
    ui_helper_140791960("GetPlayerPINPlatformName");
    ui_helper_140791960("GetPlayerPINTitleId");
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PIN_GetSessionId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_PIN_GetSessionId";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_67;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PIN_GetSessionDuration";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptUI_PIN_GetSessionDuration";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_68;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Begins searching for a matchmaking server";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SearchForPartyServer";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_SearchForPartyServer";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_69;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Cancels searching for a matchmaking server";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "MatchmakingCancel";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_MatchmakingCancel";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_70;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetLobbyDevString";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetLobbyDevString";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_71;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetMatchmakingCurrentDatacenterETA";
        b.m_pszReturnType = "MatchmakingDatacenterETA";
        b.m_pszFunction = "UIScript_GetMatchmakingCurrentDatacenterETA";
        b.m_pszArgTypes = "string playlistName";
        b.m_pAdapter = (void*)&ui_ad_72;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetMatchmakingCurrentRankedDatacenterETA";
        b.m_pszReturnType = "MatchmakingDatacenterETA";
        b.m_pszFunction = "UIScript_GetMatchmakingCurrentRankedDatacenterETA";
        b.m_pszArgTypes = "string playlistName";
        b.m_pAdapter = (void*)&ui_ad_73;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszReturnType = "array< MatchmakingDatacenterETA >";
        b.m_pszArgTypes = "string playlistName";
        b.m_pszScriptName = "GetMatchmakingDatacenterETAs";
        b.m_b28 = 0;
        b.m_pszFunction = "UIScript_GetMatchmakingDatacenterETAs";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_74;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMyMatchmakingStatus";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetMyMatchmakingStatus";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_75;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMyMatchmakingStatusParam";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetMyMatchmakingStatusParam";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698DC0(&b, (void*)&ui_fn_140787BD0);
        b.m_pAdapter = (void*)&ui_ad_76;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMMDF";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetMMDF";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_77;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    CSquirrelVM_RegisterConstant(vm, "GRX_OFFERSSTATE_UNINITIALIZED", 0);
    CSquirrelVM_RegisterConstant(vm, "GRX_OFFERSSTATE_READY", 1);
    CSquirrelVM_RegisterConstant(vm, "GRX_OFFERSSTATE_ERROR", 2);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_CraftItem";
        b.m_pszReturnType = "void";
        b.m_pszFunction = "UIScript_MTX_CraftItem";
        b.m_pszArgTypes = "int queryScriptId, int itemIdx";
        b.m_pAdapter = (void*)&ui_ad_81;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "int queryScriptId, int queryGoal, int purchaseQuantity, array< int > itemIdx, array< int > GRX_CURRENCY_";
        b.m_pszReturnType = "void";
        b.m_pszScriptName = "GRX_PurchaseStoreOffer";
        b.m_b28 = 0;
        b.m_pszFunction = "UIScript_MTX_PurchaseStoreOffer";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_82;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_OpenPack";
        b.m_pszReturnType = "void";
        b.m_pszFunction = "UIScript_MTX_OpenPack";
        b.m_pszArgTypes = "int queryScriptId, int itemIdx";
        b.m_pAdapter = (void*)&ui_ad_83;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the current UI time";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Time";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UITime";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_84;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the number of players in a certain team";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetTeamSize";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetTeamSize";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&ui_fn_1407886A0);
        b.m_pAdapter = (void*)&ui_ad_85;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if this dedi can load game levels";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CanLoadGameLevels";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_CanLoadGameLevels";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_86;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Toggles the value of look invert (joy_inverty)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ToggleLookInvert";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_ToggleLookInvert";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_87;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "RunsAnimationScript";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RunAnimationScript";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_RunAnimationScript";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&ui_fn_1407886F0);
        b.m_pAdapter = (void*)&ui_ad_88;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Forces HUD animations to update, which normally only happens when a frame is rendered. Useful for HUD animations with zero duration.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ForceUpdateHUDAnimations";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_ForceUpdateHUDAnimations";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_89;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the client script VM is available to be run";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CanRunClientScript";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_CanRunClientScript";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_90;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Executes a client script function with arbitrary arguments. (supports int, float, bool, vector, string, and the fake UI player entity)";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string funcName, ...";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RunClientScript";
        b.m_pszFunction = "Script_RunClientScript";
        b.m_pAdapter = (void*)&ui_ad_91;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Executes a .cfg file";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ExecConfig";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_ExecConfig";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&ui_fn_140788CD0);
        b.m_pAdapter = (void*)&ui_ad_92;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Fills key bindings menu with current bindings; pass in key binding menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "KeyBindings_FillInCurrent";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_KeyBindings_FillInCurrent";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788D20);
        b.m_pAdapter = (void*)&ui_ad_93;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Resets key bindings to default (cfg/config_default_pc.cfg); pass in key binding menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "KeyBindings_ResetToDefault";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_KeyBindings_ResetToDefault";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788D40);
        b.m_pAdapter = (void*)&ui_ad_94;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Tells the menu that if a tapped binding is bound, also bind its corresponding held binding";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "KeyBindings_AddTappedHeldPair";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_KeyBindings_AddTappedHeldPair";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A7160(&b, (void*)&ui_fn_140788D60);
        b.m_pAdapter = (void*)&ui_ad_95;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Clears all registered tapped-held pairs";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "KeyBindings_ClearTappedHeldPairs";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_KeyBindings_ClearTappedHeldPairs";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788E20);
        b.m_pAdapter = (void*)&ui_ad_96;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the keybindings menu's overlay is visible";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "KeyBindings_IsBindingOverlayPanelVisible";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_KeyBindings_IsBindingOverlayPanelVisible";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_14069B910(&b, (void*)&ui_fn_140788EE0);
        b.m_pAdapter = (void*)&ui_ad_97;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Fills video options menu with current settings; pass in video options menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_FillInCurrent";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_FillInCurrent";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788F10);
        b.m_pAdapter = (void*)&ui_ad_98;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Resets video options to recommended settings; pass in video options menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_ResetToRecommended";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_ResetToRecommended";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788F30);
        b.m_pAdapter = (void*)&ui_ad_99;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Applies video options in menu; pass in video options menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_Apply";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_Apply";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788F50);
        b.m_pAdapter = (void*)&ui_ad_100;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Changed the aspect ratio to native when the Full Screen video mode is selected.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_OnWindowedChanged";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_OnWindowedChanged";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788F70);
        b.m_pAdapter = (void*)&ui_ad_101;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Resets the resolution list (for when the aspect ratio changes)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_ResetResolutionList";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_ResetResolutionList";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140788FF0);
        b.m_pAdapter = (void*)&ui_ad_102;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Rejects the new settings (for use after UICodeCallback_VideoSettingsChangedDialog)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_RejectNewSettings";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_RejectNewSettings";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140789010);
        b.m_pAdapter = (void*)&ui_ad_103;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Retrieves the current gamma adjustment value.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_GetGammaAdjustment";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_GetGammaAdjustment";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_104;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Updates the current gamma adjustment value.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_SetGammaAdjustment";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_SetGammaAdjustment";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1406993D0(&b, (void*)&ui_fn_140789090);
        b.m_pAdapter = (void*)&ui_ad_105;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Notifies the video options menu that the resolution selection changed.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_ResolutionSelectionChanged";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_ResolutionSelectionChanged";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140789110);
        b.m_pAdapter = (void*)&ui_ad_106;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Notifies the video options menu that the adaptive resolution setting changed.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_AdaptiveResChanged";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_AdaptiveResChanged";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140789190);
        b.m_pAdapter = (void*)&ui_ad_107;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Notifies the video options menu that the adaptive resolution FPS text input changed.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_AdaptiveResTextChanged";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_AdaptiveResTextChanged";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_1407891B0);
        b.m_pAdapter = (void*)&ui_ad_108;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_FOVChanged";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_FOVChanged";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140789330);
        b.m_pAdapter = (void*)&ui_ad_109;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_FOVTextChanged";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_FOVTextChanged";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140789350);
        b.m_pAdapter = (void*)&ui_ad_110;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VideoOptions_TextureStreamBudgetChanged";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VideoOptions_TextureStreamBudgetChanged";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A6B70(&b, (void*)&ui_fn_140789430);
        b.m_pAdapter = (void*)&ui_ad_111;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Enable the background movie in the base panel";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "EnableBackgroundMovie";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_EnableBackgroundMovie";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_112;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Disable the background movie in the base panel";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DisableBackgroundMovie";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_DisableBackgroundMovie";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_113;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Whether the intro video has been viewed (convar intro_viewed)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetIntroViewedVersion";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetIntroViewedVersion";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_114;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets whether the intro video has been viewed (convar intro_viewed)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "int version";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "SetIntroViewedVersion";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Script_SetIntroViewedVersion";
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&ui_fn_1407894A0);
        b.m_pAdapter = (void*)&ui_ad_115;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets current version of the EULA";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetCurrentEULAVersion";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetCurrentEULAVersion";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_116;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets version of the EULA that the user has accepted (convar eula_version_accepted)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetEULAVersionAccepted";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetEULAVersionAccepted";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_117;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets version of the EULA that the user has accepted (convar eula_version_accepted)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetEULAVersionAccepted";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetEULAVersionAccepted";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&ui_fn_1407894E0);
        b.m_pAdapter = (void*)&ui_ad_118;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMenuWasMultiplayerPlayedLast";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetMenuWasMultiplayerPlayedLast";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_119;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetMenuWasMultiplayerPlayedLast";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SetMenuWasMultiplayerPlayedLast";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698EA0(&b, (void*)&ui_fn_140789520);
        b.m_pAdapter = (void*)&ui_ad_120;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets value of convar 'rankedplay_display_enabled'";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetRankedPlayDisplayEnabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetRankedPlayDisplayEnabled";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_121;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets value of convar 'rankedplay_voice_enabled'";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetRankedPlayVoiceEnabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetRankedPlayVoiceEnabled";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_122;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Save player config to storage.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SavePlayerSettings";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_SavePlayerSettings";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_123;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetDatacenter";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetDatacenter";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int datacenterIndex";
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&ui_fn_140789570);
        b.m_pAdapter = (void*)&ui_ad_124;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetRankedDatacenter";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetRankedDatacenter";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int datacenterIndex";
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&ui_fn_140789580);
        b.m_pAdapter = (void*)&ui_ad_125;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the name of the current datacenter";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDatacenterName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetCurrentDatacenterName";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_126;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the ping of the current datacenter";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDatacenterPing";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetCurrentDatacenterPing";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_127;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the minimum ping of the current datacenter";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDatacenterMinPing";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetCurrentDatacenterMinPing";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_128;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the packet loss of the current datacenter";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDatacenterPacketLoss";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetCurrentDatacenterPacketLoss";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_129;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDatacenterSelectedReasonSymbol";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetCurrentDatacenterSelectedReasonSymbol";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_130;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we're doing doing QoS on datacenters";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsSendingDatacenterPings";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsSendingDatacenterPings";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_131;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns HTTP-status code of datacenter download";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDatacenterDownloadStatusCode";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetDatacenterDownloadStatusCode";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_132;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we've a valid datacenter to matchmake with.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsDatacenterMatchmakingOk";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsDatacenterMatchmakingOk";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_133;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if you have bad rep";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DoIHaveBadRep";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_DoIHaveBadReputation";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_134;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the language the game is running at";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetLanguage";
        b.m_nParamCount = 0;
        b.m_pszFunction = "DetectLanguage";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_135;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPublicGameVersion";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetPublicGameVersion";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_136;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Clears all text from all hud chat panels";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "HudChat_ClearTextFromAllChatPanels";
        b.m_pszFunction = "HudChat_ClearTextFromAllChatPanels";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&ui_ad_137;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Has any text chat window been closed recently. Hack for stopping input duplication";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "HudChat_HasAnyMessageModeStoppedRecently";
        b.m_pszFunction = "HudChat_HasAnyMessageModeStoppedRecently";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ui_ad_138;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Brings up a player's profile card given that player's userId as a decimal string";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ShowPlayerProfileCardForUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_ShowPlayerProfileCardForUID";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&ui_fn_140789620);
        b.m_pAdapter = (void*)&ui_ad_139;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Toggles voice mute on a player.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "TogglePlayerVoiceMutedForUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_TogglePlayerVoiceMutedForUID";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&ui_fn_140772840);
        b.m_pAdapter = (void*)&ui_ad_140;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Is this player's voice muted.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsPlayerVoiceMutedForUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsPlayerVoiceMutedForUID";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140317360(&b, (void*)&ui_fn_140772880);
        b.m_pAdapter = (void*)&ui_ad_141;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Toggles text mute on a player.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "TogglePlayerTextMutedForUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_TogglePlayerTextMutedForUID";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&ui_fn_140772950);
        b.m_pAdapter = (void*)&ui_ad_142;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Is this player's text muted.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsPlayerTextMutedForUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsPlayerTextMutedForUID";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140317360(&b, (void*)&ui_fn_140772990);
        b.m_pAdapter = (void*)&ui_ad_143;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Do current settings or restrictions prevent voice chat.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VoiceIsRestricted";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VoiceIsRestricted";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_144;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns if local player has an entitlement";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "LocalPlayerHasEntitlement";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_LocalPlayerHasEntitlement";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698220(&b, (void*)&ui_fn_140772B00);
        b.m_pAdapter = (void*)&ui_ad_145;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Returns list of price strings for local currency";
        b.m_pszReturnType = "array< string >";
        b.m_pszScriptName = "GetEntitlementPricesAsStr";
        b.m_pszArgTypes = "array< int >";
        b.m_pszFunction = "Script_GetEntitlementPricesAsStr";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_146;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< int >";
        b.m_pszDescription = "Returns list of price ints, counted in 'cents'.";
        b.m_pszArgTypes = "array< int >";
        b.m_pszScriptName = "GetEntitlementPricesAsInt";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_GetEntitlementPricesAsInt";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_147;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< string >";
        b.m_pszDescription = "Returns list of undiscounted price strings, if the price was discounted, for local currency";
        b.m_pszArgTypes = "array< int >";
        b.m_pszScriptName = "GetEntitlementOriginalPricesAsStr";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_GetEntitlementOriginalPricesAsStr";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_148;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetEntitlementBalances";
        b.m_pszReturnType = "array< int >";
        b.m_pszFunction = "Script_GetEntitlementBalances";
        b.m_pszArgTypes = "array< int >";
        b.m_pAdapter = (void*)&ui_ad_149;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Purchase entitlement";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PurchaseEntitlement";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_PurchaseEntitlement";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&ui_fn_140789DE0);
        b.m_pAdapter = (void*)&ui_ad_150;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Show system dialog for DLC store not available";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ShowDLCStoreUnavailableNotice";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_ShowDLCStoreUnavailableNotice";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_151;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Check if DLC store initialization is complete";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsDLCStoreInitialized";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsDLCStoreInitialized";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_152;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Initialize ingame DLC store";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "InitDLCStore";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_InitDLCStore";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_153;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Open ingame DLC store";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "OnOpenDLCStore";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_OnOpenDLCStore";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_154;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Close ingame DLC store";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "OnCloseDLCStore";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_OnCloseDLCStore";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_155;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Opens the external platform store for purchasing the game";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ShowGamePurchaseStore";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_ShowGamePurchaseStore";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_156;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPlaylistDisplayName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetPlaylistDisplayName";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140699E40(&b, (void*)&ui_fn_1407896C0);
        b.m_pAdapter = (void*)&ui_ad_157;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    CSquirrelVM_RegisterConstant(vm, "MATCHVISIBILITY_PRIVATE", 2);
    CSquirrelVM_RegisterConstant(vm, "MATCHVISIBILITY_LOCKED", 1);
    CSquirrelVM_RegisterConstant(vm, "MATCHVISIBILITY_COUNT", 3);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPlaylistVarOverridesCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetPlaylistVarOverridesCount";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_161;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPlaylistVarOverrideNameByIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetPlaylistVarOverrideNameByIndex";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698DC0(&b, (void*)&ui_fn_140789700);
        b.m_pAdapter = (void*)&ui_ad_162;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the menu that the element is contained within";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetParentMenu";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetParentMenu";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A7330(&b, (void*)&ui_fn_140787260);
        b.m_pAdapter = (void*)&ui_ad_163;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns value of IsTestMap from the level's script list .rson file";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsTestMap";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_IsTestMap";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_164;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Reactivates the UI after an error dialog";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ReactivateUIAfterError";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_ReactivateUIAfterError";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_165;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the local player's hardware name";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPlayerHardware";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetPlayerHardware";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_166;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the local player's uid (platform_user_id) as a string";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPlayerUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetPlayerUID";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_167;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the local player's name";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPlayerName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetPlayerName";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_168;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the local player's name with clan tag";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPlayerNameWithClanTag";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetPlayerNameWithClanTag";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_169;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns an object representing the local player (with select functions available)";
        b.m_b28 = 0;
        b.m_pszReturnType = "entity";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetLocalClientPlayer";
        b.m_pszFunction = "UIScript_GetLocalClientPlayer";
        b.m_pAdapter = (void*)&ui_ad_170;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "returns true if we are the leader of our party, or true if we aren't in a party";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsPartyLeader";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIClientScript_IsPartyLeader";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_171;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "returns the number of players current in our party";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPartySize";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIClientScript_GetPartySize";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_172;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the name of the party leader";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPartyLeaderName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIClientScript_GetPartyLeaderName";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_173;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the name of the talker by index";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetChatroomTalkerName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetChatroomTalkerName";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698DC0(&b, (void*)&ui_fn_140789EB0);
        b.m_pAdapter = (void*)&ui_ad_174;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns mic status for a userid in a ChatRoom (passing in uid as string)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetChatroomMicStatus";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_ChatRoom_MicStatus";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1406981B0(&b, (void*)&ui_fn_14078D040);
        b.m_pAdapter = (void*)&ui_ad_175;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns mic status for a userid on the local players team (passing in uid as string)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetTeamMicStatus";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Team_MicStatus";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1406981B0(&b, (void*)&ui_fn_14078D120);
        b.m_pAdapter = (void*)&ui_ad_176;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the player's region";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "MyRegion";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_MyRegion";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_177;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the player's ping";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "MyPing";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_MyPing";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_178;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the player's current faction";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetCurrentFaction";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetCurrentFaction";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_179;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Requests the specified faction";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RequestFaction";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_RequestFaction";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&UIScript_RequestFaction);
        b.m_pAdapter = (void*)&ui_ad_180;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns the friends of the current player.";
        b.m_b28 = 0;
        b.m_pszReturnType = "CommunityFriends";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetFriendInfo";
        b.m_pszFunction = "UIScript_GetFriendInfo";
        b.m_pAdapter = (void*)&ui_ad_181;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns the friends of the current player and their presence.";
        b.m_b28 = 0;
        b.m_pszReturnType = "CommunityFriendsWithPresence";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetFriendInfoAndPresence";
        b.m_pszFunction = "UIScript_GetFriendInfoAndPresence";
        b.m_pAdapter = (void*)&ui_ad_182;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns the latest remote match info we've received";
        b.m_b28 = 0;
        b.m_pszReturnType = "RemoteMatchInfo";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetRemoteMatchInfo";
        b.m_pszFunction = "UIScript_GetRemoteMatchInfo";
        b.m_pAdapter = (void*)&ui_ad_183;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Attempts to join the party channel (passing in AccessToken, from id)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SubscribeToChatroomPartyChannel";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Communities_SubscribeToChatroomPartyChannel";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_14069C2C0(&b, (void*)&UIScript_Communities_SubscribeToChatroomPartyChannel);
        b.m_pAdapter = (void*)&ui_ad_184;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Resets text chat subscribed channel lastModifiedTime and etag";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ResetActiveChatroomLastModified";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "UIScript_Community_ResetActiveChatroomLastModified";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_185;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the current community's name, or nil if there is none.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetCurrentCommunityName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetCurrentCommunityName";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_186;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 42;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the current community's ID, or nil if there is none";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetCurrentCommunityId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetCurrentCommunityId";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_187;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the current number of players online in this community";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetCurrentCommunityPopulation";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetCurrentCommunityPopulation";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_188;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the current community supports inviting the network to a match";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DoesCurrentCommunitySupportInvites";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_DoesCurrentCommunitySupportInvites";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_189;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the current community supports chat";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DoesCurrentCommunitySupportChat";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_DoesCurrentCommunitySupportChat";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_190;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if Happy Hour for this community is in effect";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsCurrentCommunityInHappyHour";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_IsCurrentCommunityInHappyHour";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_191;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the player's membership level of the current community, or empty string if we don't know.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetCurrentCommunityMembershipLevel";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetCurrentCommunityMembership";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_192;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we are at least an admin in the current community";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "AreWeAdminInCurrentCommunity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_AreWeAdminInCurrentCommunity";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_193;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the current community is invite-only";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsCurrentCommunityInviteOnly";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_IsCurrentCommunityInviteOnly";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_194;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we are in a community (passing in communityId)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "AreWeInCommunity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_AreWeInCommunity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698220(&b, (void*)&UIScript_AreWeInCommunity);
        b.m_pAdapter = (void*)&ui_ad_195;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets this community as our active community (passing in communityId). Returns bool to show success";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetActiveCommunity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SetActiveCommunity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698220(&b, (void*)&UIScript_SetActiveCommunity);
        b.m_pAdapter = (void*)&ui_ad_196;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Reports this community as violating our acceptable standards";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ReportCommunity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_ReportCommunity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698F10(&b, (void*)&UIScript_ReportCommunity);
        b.m_pAdapter = (void*)&ui_ad_197;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Reports this inbox message as violating our acceptable standards";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ReportInboxMessage";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_ReportInboxMessage";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698F10(&b, (void*)&UIScript_ReportInboxMessage);
        b.m_pAdapter = (void*)&ui_ad_198;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Attempts to join this community (passing in communityId)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "JoinCommunity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_JoinCommunity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&UIScript_JoinCommunity);
        b.m_pAdapter = (void*)&ui_ad_199;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Attempts to leave this community (passing in communityId)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "LeaveCommunity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_LeaveCommunity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&UIScript_LeaveCommunity);
        b.m_pAdapter = (void*)&ui_ad_200;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the number of happy hour merits that the current user has left today";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetHappyHourMeritsLeft";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_HappyHourMeritsLeft";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_201;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the happy hour status string for the current community";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetHappyHourStatus";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetCurrentCommunityHappyHourStatus";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_202;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns the current open invite or null if there is none";
        b.m_b28 = 0;
        b.m_pszReturnType = "OpenInvite";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetOpenInvite";
        b.m_pszFunction = "UIScript_GetOpenInvite";
        b.m_pAdapter = (void*)&ui_ad_203;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns the current party";
        b.m_b28 = 0;
        b.m_pszReturnType = "Party";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetParty";
        b.m_pszFunction = "UIClientScript_GetParty";
        b.m_pAdapter = (void*)&ui_ad_204;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we're going to ATTEMPT to join it";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "JoinUserParty";
        b.m_nParamCount = 0;
        b.m_pszFunction = "SCRIPT_Party_JoinUserParty";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A75C0(&b, (void*)&ui_fn_14078DEA0);
        b.m_pAdapter = (void*)&ui_ad_205;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "indicates if you can issue an invite, if not return a reason.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CanInviteToparty";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_CanInviteToparty";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_206;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    CSquirrelVM_RegisterConstant(vm, "INVITE_OK", 0);
    CSquirrelVM_RegisterConstant(vm, "INVITE_ORIGIN_NOT_INITIALIZED", 1001);
    CSquirrelVM_RegisterConstant(vm, "INVITE_ORIGIN_IN_ERROR", 1002);
    CSquirrelVM_RegisterConstant(vm, "INVITE_ORIGIN_NOT_ENABLED", 1003);
    CSquirrelVM_RegisterConstant(vm, "INVITE_ORIGIN_NOT_READY", 1004);
    CSquirrelVM_RegisterConstant(vm, "INVITE_NOT_LOCAL_CLIENT_ACTIVE", 1005);
    CSquirrelVM_RegisterConstant(vm, "INVITE_NOT_MULTIPLAYER", 1006);
    CSquirrelVM_RegisterConstant(vm, "INVITE_NO_SESSION_ID", 1007);
    CSquirrelVM_RegisterConstant(vm, "INVITE_ORIGIN_FLAG_NOT_INVITABLE", 1008);
    CSquirrelVM_RegisterConstant(vm, "INVITE_CHAT_ROOM_NOT_MEMBER", 1009);
    CSquirrelVM_RegisterConstant(vm, "INVITE_CHAT_ROOM_FULL", 1010);
    CSquirrelVM_RegisterConstant(vm, "INVITE_PS4_NOT_LOGGED_IN", 1011);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Performs HTTP request for main menu promos";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RequestMainMenuPromos";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "UIScript_RequestMainMenuPromos";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_219;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns the promo data used on the main menu";
        b.m_b28 = 0;
        b.m_pszReturnType = "MainMenuPromos";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetMainMenuPromos";
        b.m_pszFunction = "UIScript_GetMainMenuPromos";
        b.m_pAdapter = (void*)&ui_ad_220;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we have new messages in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_HasNewMessages";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_HasNewMessages";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_221;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we have unread messages in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_HasUnreadMessages";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_HasUnreadMessages";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_222;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the total number of messages in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetTotalMessageCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetTotalMessageCount";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_223;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the message ID for the message index [0..n] from the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetMessageIdByIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetMessageIdByIndex";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetMessageIdByIndex);
        b.m_pAdapter = (void*)&ui_ad_224;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the message ID for the next message after the ID passed in";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetNextMessageId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetNextMessageId";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetNextMessageId);
        b.m_pAdapter = (void*)&ui_ad_225;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the message ID for the previous message before the ID passed in";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetPrevMessageId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetPrevMessageId";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetPrevMessageId);
        b.m_pAdapter = (void*)&ui_ad_226;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "int";
        b.m_pszDescription = "Returns the InboxMessage for this messageId";
        b.m_pszReturnType = "InboxMessage";
        b.m_pszScriptName = "Inbox_GetMessage";
        b.m_b28 = 0;
        b.m_pszFunction = "UIScript_GetMessageById";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_227;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Deletes the specified message, by message id";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_DeleteMessage";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_DeleteMessage";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&ui_fn_1407915B0);
        b.m_pAdapter = (void*)&ui_ad_228;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Executes the specified action for the message, by message id";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_ExecuteMessageAction";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_ExecuteMessageAction";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&ui_fn_1407915D0);
        b.m_pAdapter = (void*)&ui_ad_229;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Marks the specified message as read, by message id";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_MarkMessageRead";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_MarkMessageRead";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&UIScript_Inbox_MarkMessageRead);
        b.m_pAdapter = (void*)&ui_ad_230;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we have new notes in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_HasNewNotes";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_HasNewNotes";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_231;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we have unread notes in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_HasUnreadNotes";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_HasUnreadNotes";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_232;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the total number of notes in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetTotalNoteCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetTotalNoteCount";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_233;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the note ID for the next note after the ID passed in";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetNextNoteId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetNextNoteId";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetNextNoteId);
        b.m_pAdapter = (void*)&ui_ad_234;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the note ID for the previous note before the ID passed in";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetPrevNoteId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetPrevNoteId";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetPrevNoteId);
        b.m_pAdapter = (void*)&ui_ad_235;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the note ID for the note index [0..n] from the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetNoteIdByIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetNoteIdByIndex";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetNoteIdByIndex);
        b.m_pAdapter = (void*)&ui_ad_236;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "InboxMessage";
        b.m_pszDescription = "Returns the InboxMessage for this noteId";
        b.m_pszArgTypes = "int";
        b.m_pszScriptName = "Inbox_GetNote";
        b.m_b28 = 0;
        b.m_pszFunction = "UIScript_GetNoteById";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_237;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Marks the specified note as read, by note id";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_MarkNoteRead";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_MarkNoteRead";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&UIScript_Inbox_MarkNoteRead);
        b.m_pAdapter = (void*)&ui_ad_238;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we have new events in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_HasNewEvents";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_HasNewEvents";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_239;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if we have unread events in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_HasUnreadEvents";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_HasUnreadEvents";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_240;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the total number of events in the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetTotalEventCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetTotalEventCount";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_241;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the event ID for the next event after the ID passed in";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetNextEventId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetNextEventId";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetNextEventId);
        b.m_pAdapter = (void*)&ui_ad_242;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the event ID for the previous event before the ID passed in";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetPrevEventId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetPrevEventId";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetPrevEventId);
        b.m_pAdapter = (void*)&ui_ad_243;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the event ID for the event index [0..n] from the Inbox of this user";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_GetEventIdByIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_GetEventIdByIndex";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698D50(&b, (void*)&UIScript_Inbox_GetEventIdByIndex);
        b.m_pAdapter = (void*)&ui_ad_244;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "InboxMessage";
        b.m_pszDescription = "Returns the InboxMessage for this eventId";
        b.m_pszArgTypes = "int";
        b.m_pszScriptName = "Inbox_GetEvent";
        b.m_b28 = 0;
        b.m_pszFunction = "UIScript_GetEventById";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_245;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Marks the specified event as read, by event id";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Inbox_MarkEventRead";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_Inbox_MarkEventRead";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698290(&b, (void*)&UIScript_Inbox_MarkEventRead);
        b.m_pAdapter = (void*)&ui_ad_246;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "int";
        b.m_pszDescription = "Returns the CommunitySettings for the specified community";
        b.m_b28 = 0;
        b.m_pszReturnType = "CommunitySettings ornull";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetCommunitySettings";
        b.m_pszFunction = "UIScript_GetCommunitySettings";
        b.m_pAdapter = (void*)&ui_ad_247;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Saves the community settings";
        b.m_b28 = 0;
        b.m_pszArgTypes = "CommunitySettings";
        b.m_nFlags = 0;
        b.m_pszScriptName = "SaveCommunitySettings";
        b.m_pszFunction = "UIScript_SaveCommunitySettings";
        b.m_pAdapter = (void*)&ui_ad_248;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Updates the current browse filters for communities";
        b.m_b28 = 0;
        b.m_pszArgTypes = "BrowseFilters";
        b.m_nFlags = 0;
        b.m_pszScriptName = "UpdateBrowseFilters";
        b.m_pszFunction = "UIScript_UpdateBrowseFilters";
        b.m_pAdapter = (void*)&ui_ad_249;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the number of total results for the current browse filter settings";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetBrowseResultCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetBrowseResultCount";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_250;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the starting index for the current browse filter results";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetBrowseResultStartIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_GetBrowseResultStartIndex";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_251;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the browse filter results are being fetched currently";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsBrowserFetchingMoreData";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_IsBrowserFetchingMoreData";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_252;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sends the community message out to the current community";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "BroadcastCommunityMessage";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_BroadcastCommunityMessage";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698FB0(&b, (void*)&UIScript_BroadcastCommunityMessage);
        b.m_pAdapter = (void*)&ui_ad_253;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns the current BackendError string";
        b.m_b28 = 0;
        b.m_pszReturnType = "BackendError";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetBackendError";
        b.m_pszFunction = "UIScript_GetBackendError";
        b.m_pAdapter = (void*)&ui_ad_254;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    CSquirrelVM_RegisterConstant(vm, "MATCHBANREASON_NONE", 0);
    CSquirrelVM_RegisterConstant(vm, "MATCHBANREASON_AFK", 1);
    CSquirrelVM_RegisterConstant(vm, "MATCHBANREASON_ABANDONED", 2);
    CSquirrelVM_RegisterConstant(vm, "MATCHBANREASON_OTHER", 3);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "returns true if the chatroom is currently muted";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsChatroomMuted";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_IsChatroomMuted";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_259;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the cached user info state back to the initial state for the specified userId";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ResetCommunityUserInfoCacheState";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_ResetCommunityUserInfoCacheState";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_14069C2C0(&b, (void*)&ui_fn_14078D260);
        b.m_pAdapter = (void*)&ui_ad_260;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Returns the CommunityUserInfo for the specified hardware + userId";
        b.m_pszReturnType = "CommunityUserInfo ornull";
        b.m_pszArgTypes = "string, string";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetUserInfo";
        b.m_pszFunction = "UIClientScript_GetCommunityUserInfo";
        b.m_pAdapter = (void*)&ui_ad_261;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "CommunityUserInfo ornull";
        b.m_pszDescription = "Returns the CommunityUserInfo for the specified hardware + userId for the specified ranked period";
        b.m_pszArgTypes = "string, string, string";
        b.m_pszScriptName = "GetUserInfoForRankedPeriod";
        b.m_b28 = 0;
        b.m_pszFunction = "UIClientScript_GetCommunityUserInfoForRankedPeriod";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_262;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "CommunityUserInfo ornull";
        b.m_pszDescription = "Returns the CommunityUserInfo for the local player";
        b.m_pszArgTypes = "string, string, string";
        b.m_pszScriptName = "GetMyUserInfo";
        b.m_b28 = 0;
        b.m_pszFunction = "UIClientScript_GetMyUserInfo";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_263;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Creates a new RUI instance for a nested widget and assigns the new instance handle to an argument : ruiHandle, argName, uiName";
        b.m_pszReturnType = "var";
        b.m_pszArgTypes = "var ruiHandle, string argName, asset uiName";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiCreateNested";
        b.m_pszFunction = "Script_Rui_CreateNested";
        b.m_pAdapter = (void*)&ui_ad_264;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Destroys an existing RUI instance that is nested in another parent RUI instance: uiInstParent, argName";
        b.m_pszArgTypes = "var uiInstParent, string argName";
        b.m_pszScriptName = "RuiDestroyNested";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_DestroyNested";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_265;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Destroys an existing RUI instance that is nested in another parent RUI instance, and does nothing if the RUI was already destroyed: uiInstParent, argName";
        b.m_pszArgTypes = "var uiInstParent, string argName";
        b.m_pszScriptName = "RuiDestroyNestedIfAlive";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_DestroyNestedIfAlive";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_266;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a string argument: uiInst, argName, value";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var uiInst, string argName, string value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetString";
        b.m_pszFunction = "Script_Rui_SetString";
        b.m_pAdapter = (void*)&ui_ad_267;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets an asset argument: uiInst, argName, value";
        b.m_pszArgTypes = "var uiInst, string argName, asset value";
        b.m_pszScriptName = "RuiSetAsset";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetAsset";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_268;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets an image argument: uiInst, argName, value";
        b.m_pszArgTypes = "var uiInst, string argName, asset value";
        b.m_pszScriptName = "RuiSetImage";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetImage";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_269;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a bool argument: uiInst, argName, value";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var uiInst, string argName, bool value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetBool";
        b.m_pszFunction = "Script_Rui_SetBool";
        b.m_pAdapter = (void*)&ui_ad_270;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets an integer argument: uiInst, argName, value";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var uiInst, string argName, int value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetInt";
        b.m_pszFunction = "Script_Rui_SetInt";
        b.m_pAdapter = (void*)&ui_ad_271;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float argument: uiInst, argName, value";
        b.m_pszArgTypes = "var uiInst, string argName, float value";
        b.m_pszScriptName = "RuiSetFloat";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetFloat";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_272;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float2 argument: uiInst, argName, value";
        b.m_pszArgTypes = "var uiInst, string argName, vector value";
        b.m_pszScriptName = "RuiSetFloat2";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetFloat2";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_273;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float3 argument: uiInst, argName, value";
        b.m_pszArgTypes = "var uiInst, string argName, vector value";
        b.m_pszScriptName = "RuiSetFloat3";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetFloat3";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_274;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a game time argument: uiInst, argName, value";
        b.m_pszArgTypes = "var uiInst, string argName, float value";
        b.m_pszScriptName = "RuiSetGameTime";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetGameTime";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_275;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float4 argument from color/alpha: uiInst, argName, color, alpha";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var uiInst, string argName, vector color, float alpha";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetColorAlpha";
        b.m_pszFunction = "Script_Rui_SetColorAlpha";
        b.m_pAdapter = (void*)&ui_ad_276;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Checks if an asset exists for this image name";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RuiImageExists";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Rui_ImageExists";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140317360(&b, (void*)&ui_fn_140722950);
        b.m_pAdapter = (void*)&ui_ad_277;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "var";
        b.m_pszDescription = "Creates a new RUI macro that can be embedded in strings with the passed in macro name";
        b.m_b28 = 0;
        b.m_pszArgTypes = "asset uiName, string macroName";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiCreateEmbedded";
        b.m_pszFunction = "Script_Rui_CreateEmbeddedRui";
        b.m_pAdapter = (void*)&ui_ad_278;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "var";
        b.m_pszDescription = "Gets the embedded rui that will draw with the given substitution name";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string substitutionName";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiGetEmbeddedHandle";
        b.m_pszFunction = "Script_Rui_GetEmbeddedRuiHandle";
        b.m_pAdapter = (void*)&ui_ad_279;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a bool argument in a macro rui";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var embeddedHandle, string argName, bool value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetEmbeddedRuiBool";
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiBool";
        b.m_pAdapter = (void*)&ui_ad_280;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a int argument in a macro rui";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var embeddedHandle, string argName, int value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetEmbeddedRuiInt";
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiInt";
        b.m_pAdapter = (void*)&ui_ad_281;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float argument in a macro rui";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var embeddedHandle, string argName, float value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetEmbeddedRuiFloat";
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiFloat";
        b.m_pAdapter = (void*)&ui_ad_282;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float2 argument in a macro rui";
        b.m_pszArgTypes = "var embeddedHandle, string argName, vector value";
        b.m_pszScriptName = "RuiSetEmbeddedRuiFloat2";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiFloat2";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_283;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float3 argument in a macro rui";
        b.m_pszArgTypes = "var embeddedHandle, string argName, vector value";
        b.m_pszScriptName = "RuiSetEmbeddedRuiFloat3";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiFloat3";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_284;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a float4 argument from color/alpha in a macro rui";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var embeddedHandle, string argName, vector color, float alpha";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetEmbeddedRuiColorAlpha";
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiColorAlpha";
        b.m_pAdapter = (void*)&ui_ad_285;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a string argument in a macro rui";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var embeddedHandle, string argName, string value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetEmbeddedRuiString";
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiString";
        b.m_pAdapter = (void*)&ui_ad_286;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets a size of a macro rui";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var embeddedHandle, vector value";
        b.m_nFlags = 0;
        b.m_pszScriptName = "RuiSetEmbeddedRuiSize";
        b.m_pszFunction = "Script_Rui_SetEmbeddedRuiSize";
        b.m_pAdapter = (void*)&ui_ad_287;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsAutoSprintForced";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsAutoSprintForced";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_288;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "AutoSprintForcedValue";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetAutoSprintForcedValue";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_289;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Converts standard RGB to linear color";
        b.m_pszReturnType = "vector";
        b.m_pszScriptName = "SrgbToLinear";
        b.m_pszArgTypes = "vector";
        b.m_pszFunction = "Script_SrgbToLinear";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_290;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Converts a string to an asset. Caution: Do not use unless you understand vbspinfo.";
        b.m_nFlags = 0;
        b.m_pszReturnType = "asset";
        b.m_pszArgTypes = "string assetPath";
        b.m_pszScriptName = "GetAssetFromString";
        b.m_pszFunction = "Script_AssetDownloads_GetAssetFromString";
        b.m_pAdapter = (void*)&ui_ad_291;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Flashes the game window on the taskbar if it isn't focused.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "FlashGameWindow";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_FlashGameWindow";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_292;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "vector";
        b.m_pszDescription = "Returns the position of the cursor";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetCursorPosition";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_GetCursorPosition";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_293;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Sets the position of the cursor";
        b.m_pszArgTypes = "vector";
        b.m_pszScriptName = "SetCursorPosition";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_SetGameCursorPosition";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_294;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Forces VGUI to update mouse focus.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ForceVGUIFocusUpdate";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_ForceVGUIFocusUpdate";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_295;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "var";
        b.m_pszDescription = "Sets the rui for cursor tooltips";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string ruiPath";
        b.m_nFlags = 0;
        b.m_pszScriptName = "SetTooltipRui";
        b.m_pszFunction = "Script_GameCursor_SetTooltipRui";
        b.m_pAdapter = (void*)&ui_ad_296;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Hides the cursor tooltip";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "HideTooltipRui";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_GameCursor_HideTooltipRui";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_297;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Shows the cursor tooltip";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ShowTooltipRui";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_GameCursor_ShowTooltipRui";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_298;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "var";
        b.m_pszDescription = "Returns the rui for cursor tooltips";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetTooltipRui";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_GameCursor_GetTooltipRui";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_299;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "var";
        b.m_pszDescription = "Returns the rui for the game cursor";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetCursorRui";
        b.m_b28 = 0;
        b.m_pszFunction = "Script_GameCursor_GetCursorRui";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ui_ad_300;
        CSquirrelVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Hides the cursor while in a menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "HideGameCursor";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_HideGameCursor";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_301;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Shows the cursor while in a menu";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ShowGameCursor";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_ShowGameCursor";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_302;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Prevents game cursor movement and dpad navigation in menus while disabled.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetMenuNavigationDisabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetMenuNavigationDisabled";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698EA0(&b, (void*)&Script_SetMenuNavigationDisabled);
        b.m_pAdapter = (void*)&ui_ad_303;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Update spinner. You should call this every 50ms or so if you have a script function called during loading that takes more than 50ms.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "UpdateLoadingProgress";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "UpdateLoadingProgress_SuppressPumpMessages";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_304;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Clears the state of the key repeater. Useful when input is suspended.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ResetKeyRepeater";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "UIScript_ResetKeyRepeater";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ui_ad_305;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszReturnType = "bool";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "IsPvELoadingForcedOn";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Script_IsPvELoadingForcedOn";
        b.m_pszArgTypes = "";
        b.m_pAdapter = (void*)&ui_ad_306;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Play text as speech audio.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PlayTextToSpeech";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_PlayTextToSpeech";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_140698E30(&b, (void*)&ui_fn_140791780);
        b.m_pAdapter = (void*)&ui_ad_307;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets a custom load screen asset to be displayed when levels load.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetCustomLoadScreen";
        b.m_nParamCount = 0;
        b.m_pszFunction = "UIScript_SetCustomLoadScreen";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ui_bind_1407A7E40(&b, (void*)&ui_fn_1407918B0);
        b.m_pAdapter = (void*)&ui_ad_308;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    ui_reg_tail_14088B690(vm, true);
}
