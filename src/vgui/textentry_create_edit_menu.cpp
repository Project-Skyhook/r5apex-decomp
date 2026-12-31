// @decomp-ltcg
// @decomp-remove-flags /O2 /Ob2 /Oi /Ot /GL /fp:fast
// @decomp-flags /Od
// Source Engine: Builds the right-click edit context menu for vgui::TextEntry.

#include "tier0/platform.h"

struct IInput;
struct KeyValues;
struct Menu;
struct TextEntry;

struct IInput
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
    virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31();
    virtual int GetIMELanguageList(void* dest, int num);    // 0x100 (32)
    virtual int GetIMEConversionModes(void* dest, int num); // 0x108 (33)
    virtual int GetIMESentenceModes(void* dest, int num);   // 0x110 (34)
};

extern "C" void* __cdecl operator_new_1401B31C0(size_t size);
extern "C" void __cdecl operator_delete_1402B01C0(void* ptr);

struct LanguageItem
{
    static void* __cdecl operator new[](size_t size) { return operator_new_1401B31C0(size); }
    static void __cdecl operator delete[](void* ptr) noexcept { operator_delete_1402B01C0(ptr); }
    u8 pad0[0x8];
    char name[0x100];
    u32 handle;
    bool active;
    u8 pad10d[0x3];
};

struct ConversionModeItem
{
    static void* __cdecl operator new[](size_t size) { return operator_new_1401B31C0(size); }
    static void __cdecl operator delete[](void* ptr) noexcept { operator_delete_1402B01C0(ptr); }
    char name[0x100];
    u64 handle;
    bool active;
    u8 pad109[0x7];
};

struct TextEntry
{
    u8 pad0[0x420];
    bool m_bAllowIME;
    u8 pad421[0x74];
    bool m_bHideText;
    bool m_bEditable;
    u8 pad497[0x21];
    u32 m_hFont;
    u8 pad4bc[0x64];
    Menu* m_pEditMenu;
};




extern "C" void* __cdecl KeyValues_Alloc_140477E70(size_t size);
extern "C" KeyValues* KeyValues_InitCmd_140472D40(void* self, const char* name);
extern "C" KeyValues* KeyValues_InitPtr_140472F10(void* self, const char* name, const char* key, u64 value);
extern "C" KeyValues* KeyValues_InitInt_140472FB0(void* self, const char* name, const char* key, int value);
extern "C" Menu* Menu_Ctor_14050C1B0(void* self, TextEntry* parent, const char* name);
extern "C" void Menu_SetItemChecked_1405113A0(Menu* self, int itemID, bool checked);
extern "C" IInput* GetInput_1401FD8C0();
extern "C" const char* LookupLocalized_1404F51C0(const void* data);
extern "C" const char g_EmptyString_141324120[];

struct Menu
{
    static void* __cdecl operator new(size_t size) { return operator_new_1401B31C0(size); }
    static void __cdecl operator delete(void* ptr) noexcept { operator_delete_1402B01C0(ptr); }
    u8 pad0[0x590];
    Menu(TextEntry* parent, const char* name);
    // 0x000..0x120 (slots 0..36)
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
    virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31();
    virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35();
    virtual void S36();
    virtual ~Menu();                                                                // 0x128 (37)
    virtual void SetVisible(bool visible);                                          // 0x130 (38)
    virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42();
    virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46();
    virtual void S47(); virtual void S48();
    virtual void SetParent(TextEntry* parent);                                      // 0x188 (49)
    virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53();
    virtual void AddActionSignalTarget(TextEntry* target);                          // 0x1b0 (54)
    // 0x1b8..0x788 (slots 55..241)
    virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59();
    virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64();
    virtual void S65(); virtual void S66(); virtual void S67(); virtual void S68(); virtual void S69();
    virtual void S70(); virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74();
    virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79();
    virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83(); virtual void S84();
    virtual void S85(); virtual void S86(); virtual void S87(); virtual void S88(); virtual void S89();
    virtual void S90(); virtual void S91(); virtual void S92(); virtual void S93(); virtual void S94();
    virtual void S95(); virtual void S96(); virtual void S97(); virtual void S98(); virtual void S99();
    virtual void S100(); virtual void S101(); virtual void S102(); virtual void S103(); virtual void S104();
    virtual void S105(); virtual void S106(); virtual void S107(); virtual void S108(); virtual void S109();
    virtual void S110(); virtual void S111(); virtual void S112(); virtual void S113(); virtual void S114();
    virtual void S115(); virtual void S116(); virtual void S117(); virtual void S118(); virtual void S119();
    virtual void S120(); virtual void S121(); virtual void S122(); virtual void S123(); virtual void S124();
    virtual void S125(); virtual void S126(); virtual void S127(); virtual void S128(); virtual void S129();
    virtual void S130(); virtual void S131(); virtual void S132(); virtual void S133(); virtual void S134();
    virtual void S135(); virtual void S136(); virtual void S137(); virtual void S138(); virtual void S139();
    virtual void S140(); virtual void S141(); virtual void S142(); virtual void S143(); virtual void S144();
    virtual void S145(); virtual void S146(); virtual void S147(); virtual void S148(); virtual void S149();
    virtual void S150(); virtual void S151(); virtual void S152(); virtual void S153(); virtual void S154();
    virtual void S155(); virtual void S156(); virtual void S157(); virtual void S158(); virtual void S159();
    virtual void S160(); virtual void S161(); virtual void S162(); virtual void S163(); virtual void S164();
    virtual void S165(); virtual void S166(); virtual void S167(); virtual void S168(); virtual void S169();
    virtual void S170(); virtual void S171(); virtual void S172(); virtual void S173(); virtual void S174();
    virtual void S175(); virtual void S176(); virtual void S177(); virtual void S178(); virtual void S179();
    virtual void S180(); virtual void S181(); virtual void S182(); virtual void S183(); virtual void S184();
    virtual void S185(); virtual void S186(); virtual void S187(); virtual void S188(); virtual void S189();
    virtual void S190(); virtual void S191(); virtual void S192(); virtual void S193(); virtual void S194();
    virtual void S195(); virtual void S196(); virtual void S197(); virtual void S198(); virtual void S199();
    virtual void S200(); virtual void S201(); virtual void S202(); virtual void S203(); virtual void S204();
    virtual void S205(); virtual void S206(); virtual void S207(); virtual void S208(); virtual void S209();
    virtual void S210(); virtual void S211(); virtual void S212(); virtual void S213(); virtual void S214();
    virtual void S215(); virtual void S216(); virtual void S217(); virtual void S218(); virtual void S219();
    virtual void S220(); virtual void S221(); virtual void S222(); virtual void S223(); virtual void S224();
    virtual void S225(); virtual void S226(); virtual void S227(); virtual void S228(); virtual void S229();
    virtual void S230(); virtual void S231(); virtual void S232(); virtual void S233(); virtual void S234();
    virtual void S235(); virtual void S236(); virtual void S237(); virtual void S238(); virtual void S239();
    virtual void S240(); virtual void S241();
    virtual int AddMenuItem(const char* name, KeyValues* message, TextEntry* target, const KeyValues* userData); // 0x790 (242)
    virtual void S243(); virtual void S244(); virtual void S245(); virtual void S246();
    virtual void S247(); virtual void S248(); virtual void S249(); virtual void S250();
    virtual int AddCheckableMenuItem(const char* name, const char* text, KeyValues* message, TextEntry* target, const KeyValues* userData); // 0x7d8 (251)
    virtual void S252(); virtual void S253(); virtual void S254(); virtual void S255();
    virtual void S256(); virtual void S257(); virtual void S258(); virtual void S259(); virtual void S260();
    virtual int AddCascadingMenuItem(const char* name, const char* text, const char* command, TextEntry* target, Menu* subMenu, const KeyValues* userData); // 0x828 (261)
    virtual void S262(); virtual void S263(); virtual void S264(); virtual void S265(); virtual void S266();
    virtual void S267(); virtual void S268(); virtual void S269(); virtual void S270(); virtual void S271();
    virtual void S272(); virtual void S273(); virtual void S274(); virtual void S275(); virtual void S276();
    virtual void S277(); virtual void S278(); virtual void S279(); virtual void S280(); virtual void S281();
    virtual void S282(); virtual void S283();
    virtual void SetFont(u32 font);                                                 // 0x8e0 (284)
};

Menu::Menu(TextEntry* parent, const char* name)
{
    Menu_Ctor_14050C1B0(this, parent, name);
}

// @decomp va=0x1404f5280 symbol=TextEntry_CreateEditMenu_1404F5280 status=cleaned name=vgui::TextEntry::CreateEditMenu subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_CreateEditMenu_1404F5280(TextEntry* self)
{
    if (self->m_pEditMenu)
    {
        delete self->m_pEditMenu;
    }

    self->m_pEditMenu = new Menu(self, "EditMenu");
    self->m_pEditMenu->SetFont(self->m_hFont);

    if (self->m_bEditable && !self->m_bHideText)
    {
        void* kvMem = KeyValues_Alloc_140477E70(0x50);
        self->m_pEditMenu->AddMenuItem("#TextEntry_Cut", kvMem ? KeyValues_InitCmd_140472D40(kvMem, "DoCutSelected") : nullptr, self, nullptr);
    }

    if (!self->m_bHideText)
    {
        void* kvMem = KeyValues_Alloc_140477E70(0x50);
        self->m_pEditMenu->AddMenuItem("#TextEntry_Copy", kvMem ? KeyValues_InitCmd_140472D40(kvMem, "DoCopySelected") : nullptr, self, nullptr);
    }

    if (self->m_bEditable)
    {
        void* kvMem = KeyValues_Alloc_140477E70(0x50);
        self->m_pEditMenu->AddMenuItem("#TextEntry_Paste", kvMem ? KeyValues_InitCmd_140472D40(kvMem, "DoPaste") : nullptr, self, nullptr);
    }

    if (self->m_bAllowIME)
    {
        int count;
        LanguageItem* languages = nullptr;
        count = GetInput_1401FD8C0()->GetIMELanguageList(nullptr, 0);
        if (count > 0)
        {
            languages = new LanguageItem[count];
            GetInput_1401FD8C0()->GetIMELanguageList(languages, count);

            Menu* langMenu = new Menu(self, "LanguageMenu");
            langMenu->SetFont(self->m_hFont);

            for (int i = 0; i < count; ++i)
            {
                void* kvMem = KeyValues_Alloc_140477E70(0x50);
                int id = langMenu->AddCheckableMenuItem("Language", LookupLocalized_1404F51C0(languages[i].name), kvMem ? KeyValues_InitInt_140472FB0(kvMem, "DoLanguageChanged", "handle", languages[i].handle) : nullptr, self, nullptr);
                if (languages[i].active)
                    Menu_SetItemChecked_1405113A0(langMenu, id, true);
            }

            self->m_pEditMenu->AddCascadingMenuItem("Language", "#TextEntry_Language", g_EmptyString_141324120, self, langMenu, nullptr);
            delete[] languages;
        }

        ConversionModeItem* convModes = nullptr;
        count = GetInput_1401FD8C0()->GetIMEConversionModes(nullptr, 0);
        if (count > 0)
        {
            convModes = new ConversionModeItem[count];
            GetInput_1401FD8C0()->GetIMEConversionModes(convModes, count);

            Menu* convMenu = new Menu(self, "ConversionModeMenu");
            convMenu->SetFont(self->m_hFont);

            for (int i = 0; i < count; ++i)
            {
                void* kvMem = KeyValues_Alloc_140477E70(0x50);
                int id = convMenu->AddCheckableMenuItem("ConversionMode", LookupLocalized_1404F51C0(convModes[i].name), kvMem ? KeyValues_InitPtr_140472F10(kvMem, "DoConversionModeChanged", "handle", convModes[i].handle) : nullptr, self, nullptr);
                if (convModes[i].active)
                    Menu_SetItemChecked_1405113A0(convMenu, id, true);
            }

            self->m_pEditMenu->AddCascadingMenuItem("ConversionMode", "#TextEntry_ConversionMode", g_EmptyString_141324120, self, convMenu, nullptr);
            delete[] convModes;
        }

        ConversionModeItem* sentModes = nullptr;
        count = GetInput_1401FD8C0()->GetIMESentenceModes(nullptr, 0);
        if (count > 0)
        {
            sentModes = new ConversionModeItem[count];
            GetInput_1401FD8C0()->GetIMESentenceModes(sentModes, count);

            Menu* sentMenu = new Menu(self, "SentenceModeMenu");
            sentMenu->SetFont(self->m_hFont);

            for (int i = 0; i < count; ++i)
            {
                void* kvMem = KeyValues_Alloc_140477E70(0x50);
                int id = sentMenu->AddCheckableMenuItem("SentenceMode", LookupLocalized_1404F51C0(sentModes[i].name), kvMem ? KeyValues_InitPtr_140472F10(kvMem, "DoSentenceModeChanged", "handle", sentModes[i].handle) : nullptr, self, nullptr);
                if (convModes[i].active)
                    Menu_SetItemChecked_1405113A0(sentMenu, id, true);
            }

            self->m_pEditMenu->AddCascadingMenuItem("SentenceMode", "#TextEntry_SentenceMode", g_EmptyString_141324120, self, sentMenu, nullptr);
            delete[] sentModes;
        }
    }

    self->m_pEditMenu->SetVisible(false);
    self->m_pEditMenu->SetParent(self);
    self->m_pEditMenu->AddActionSignalTarget(self);
}
