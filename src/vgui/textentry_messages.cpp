// @decomp-flags /Od
// vgui::TextEntry message-map entry registration thunks (/Od static initialization)
#include "tier0/platform.h"

namespace
{
struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

struct PanelMap
{
    void* entries;
};
}

extern "C" PanelMap* Panel_LookupMessageMap(const char*);
extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" const char TextEntry_14136E218[];
extern "C" const char DoCutSelected_141386558[];
extern "C" bool g_Registered_1696CCBB4;
extern "C" void TextEntry_DoCutSelected_14022926C();
extern "C" const char DoCopySelected_141386568[];
extern "C" bool g_Registered_1696CCBD9;
extern "C" void TextEntry_DoCopySelected_140229224();
extern "C" const char DoPaste_14138E1E8[];
extern "C" bool g_Registered_1696CCBB0;
extern "C" void TextEntry_DoPaste_140229278();
extern "C" const char DoLanguageChanged_14138E1F8[];
extern "C" bool g_Registered_1696CCBDC;
extern "C" void TextEntry_DoLanguageChanged_140229230();
extern "C" const char handle_14138E1F0[];
extern "C" const char DoConversionModeChanged_14138E210[];
extern "C" bool g_Registered_1696CCBDB;
extern "C" void TextEntry_DoConversionModeChanged_140229290();
extern "C" const char DoSentenceModeChanged_14138E228[];
extern "C" bool g_Registered_1696CCBE4;
extern "C" void TextEntry_DoSentenceModeChanged_1404A8198();
extern "C" const char DoCompositionString_14138E240[];
extern "C" bool g_Registered_1696CCBB1;
extern "C" void TextEntry_DoCompositionString_1404FE494();
extern "C" const char string_1413533EC[];
extern "C" const char DoIMECompositionUpdate_14138E258[];
extern "C" bool g_Registered_1696CCBDD;
extern "C" void TextEntry_DoIMECompositionUpdate_1404FE47C();
extern "C" const char DoIMECompositionEnd_14138E270[];
extern "C" bool g_Registered_1696CCBDA;
extern "C" void TextEntry_DoIMECompositionEnd_1404FE4A0();
extern "C" const char DoShowIMECandidates_14138E090[];
extern "C" bool g_Registered_1696CCBC8;
extern "C" void TextEntry_DoShowIMECandidates_1404FE488();
extern "C" const char DoHideIMECandidates_14138E0A8[];
extern "C" bool g_Registered_1696CCBB3;
extern "C" void TextEntry_DoHideIMECandidates_1404FE4AC();
extern "C" const char DoUpdateIMECandidates_14138E0C0[];
extern "C" bool g_Registered_1696CCBB2;
extern "C" void TextEntry_DoUpdateIMECandidates_1404AE3C4();
extern "C" const char SetText_14136E210[];
extern "C" bool g_Registered_1696CCBB7;
extern "C" void TextEntry_SetText_140496BE8();
extern "C" const char text_1413350C4[];
extern "C" const char ScrollBarSliderMoved_14133FA90[];
extern "C" bool g_Registered_1696CCBD8;
extern "C" void TextEntry_ScrollBarSliderMoved_140496C54();
extern "C" const char SetState_141370B48[];
extern "C" bool g_Registered_1696CCBB8;
extern "C" void TextEntry_SetState_1404BC2E8();
extern "C" const char state_141325D88[];

// @decomp va=0x1404ee310 symbol=TextEntry_Register_DoCutSelected status=cleaned name=TextEntry_Register_DoCutSelected subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoCutSelected()
{
    if (!g_Registered_1696CCBB4)
    {
        g_Registered_1696CCBB4 = true;
        PanelMethod raw = { TextEntry_DoCutSelected_14022926C, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoCutSelected_141386558;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ee410 symbol=TextEntry_Register_DoCopySelected status=cleaned name=TextEntry_Register_DoCopySelected subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoCopySelected()
{
    if (!g_Registered_1696CCBD9)
    {
        g_Registered_1696CCBD9 = true;
        PanelMethod raw = { TextEntry_DoCopySelected_140229224, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoCopySelected_141386568;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ee510 symbol=TextEntry_Register_DoPaste status=cleaned name=TextEntry_Register_DoPaste subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoPaste()
{
    if (!g_Registered_1696CCBB0)
    {
        g_Registered_1696CCBB0 = true;
        PanelMethod raw = { TextEntry_DoPaste_140229278, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoPaste_14138E1E8;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ee610 symbol=TextEntry_Register_DoLanguageChanged status=cleaned name=TextEntry_Register_DoLanguageChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoLanguageChanged()
{
    if (!g_Registered_1696CCBDC)
    {
        g_Registered_1696CCBDC = true;
        PanelMethod raw = { TextEntry_DoLanguageChanged_140229230, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoLanguageChanged_14138E1F8;
        message.method = member;
        message.count = 1;
        message.type1 = 2;
        message.key1 = handle_14138E1F0;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ee720 symbol=TextEntry_Register_DoConversionModeChanged status=cleaned name=TextEntry_Register_DoConversionModeChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoConversionModeChanged()
{
    if (!g_Registered_1696CCBDB)
    {
        g_Registered_1696CCBDB = true;
        PanelMethod raw = { TextEntry_DoConversionModeChanged_140229290, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoConversionModeChanged_14138E210;
        message.method = member;
        message.count = 1;
        message.type1 = 3;
        message.key1 = handle_14138E1F0;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ee830 symbol=TextEntry_Register_DoSentenceModeChanged status=cleaned name=TextEntry_Register_DoSentenceModeChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoSentenceModeChanged()
{
    if (!g_Registered_1696CCBE4)
    {
        g_Registered_1696CCBE4 = true;
        PanelMethod raw = { TextEntry_DoSentenceModeChanged_1404A8198, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoSentenceModeChanged_14138E228;
        message.method = member;
        message.count = 1;
        message.type1 = 3;
        message.key1 = handle_14138E1F0;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ee940 symbol=TextEntry_Register_DoCompositionString status=cleaned name=TextEntry_Register_DoCompositionString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoCompositionString()
{
    if (!g_Registered_1696CCBB1)
    {
        g_Registered_1696CCBB1 = true;
        PanelMethod raw = { TextEntry_DoCompositionString_1404FE494, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoCompositionString_14138E240;
        message.method = member;
        message.count = 1;
        message.type1 = 8;
        message.key1 = string_1413533EC;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404eea50 symbol=TextEntry_Register_DoIMECompositionUpdate status=cleaned name=TextEntry_Register_DoIMECompositionUpdate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoIMECompositionUpdate()
{
    if (!g_Registered_1696CCBDD)
    {
        g_Registered_1696CCBDD = true;
        PanelMethod raw = { TextEntry_DoIMECompositionUpdate_1404FE47C, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoIMECompositionUpdate_14138E258;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404eeb50 symbol=TextEntry_Register_DoIMECompositionEnd status=cleaned name=TextEntry_Register_DoIMECompositionEnd subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoIMECompositionEnd()
{
    if (!g_Registered_1696CCBDA)
    {
        g_Registered_1696CCBDA = true;
        PanelMethod raw = { TextEntry_DoIMECompositionEnd_1404FE4A0, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoIMECompositionEnd_14138E270;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404eec50 symbol=TextEntry_Register_DoShowIMECandidates status=cleaned name=TextEntry_Register_DoShowIMECandidates subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoShowIMECandidates()
{
    if (!g_Registered_1696CCBC8)
    {
        g_Registered_1696CCBC8 = true;
        PanelMethod raw = { TextEntry_DoShowIMECandidates_1404FE488, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoShowIMECandidates_14138E090;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404eed50 symbol=TextEntry_Register_DoHideIMECandidates status=cleaned name=TextEntry_Register_DoHideIMECandidates subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoHideIMECandidates()
{
    if (!g_Registered_1696CCBB3)
    {
        g_Registered_1696CCBB3 = true;
        PanelMethod raw = { TextEntry_DoHideIMECandidates_1404FE4AC, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoHideIMECandidates_14138E0A8;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404eee50 symbol=TextEntry_Register_DoUpdateIMECandidates status=cleaned name=TextEntry_Register_DoUpdateIMECandidates subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_DoUpdateIMECandidates()
{
    if (!g_Registered_1696CCBB2)
    {
        g_Registered_1696CCBB2 = true;
        PanelMethod raw = { TextEntry_DoUpdateIMECandidates_1404AE3C4, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = DoUpdateIMECandidates_14138E0C0;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404eef50 symbol=TextEntry_Register_SetText status=cleaned name=TextEntry_Register_SetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_SetText()
{
    if (!g_Registered_1696CCBB7)
    {
        g_Registered_1696CCBB7 = true;
        PanelMethod raw = { TextEntry_SetText_140496BE8, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = SetText_14136E210;
        message.method = member;
        message.count = 1;
        message.type1 = 8;
        message.key1 = text_1413350C4;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ef060 symbol=TextEntry_Register_ScrollBarSliderMoved status=cleaned name=TextEntry_Register_ScrollBarSliderMoved subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_ScrollBarSliderMoved()
{
    if (!g_Registered_1696CCBD8)
    {
        g_Registered_1696CCBD8 = true;
        PanelMethod raw = { TextEntry_ScrollBarSliderMoved_140496C54, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = ScrollBarSliderMoved_14133FA90;
        message.method = member;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}

// @decomp va=0x1404ef160 symbol=TextEntry_Register_SetState status=cleaned name=TextEntry_Register_SetState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Register_SetState()
{
    if (!g_Registered_1696CCBB8)
    {
        g_Registered_1696CCBB8 = true;
        PanelMethod raw = { TextEntry_SetState_1404BC2E8, 0, 0, 0 };
        PanelMethod member = raw;
        auto* map = Panel_LookupMessageMap(TextEntry_14136E218);
        PanelMessage message;
        message.name = SetState_141370B48;
        message.method = member;
        message.count = 1;
        message.type1 = 2;
        message.key1 = state_141325D88;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(&map->entries, &message);
    }
}
