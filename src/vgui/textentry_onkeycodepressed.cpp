// @decomp-remove-flags /O2 /Ob2 /Oi /Ot /GL /fp:fast
// @decomp-flags /Od
// Source Engine: vgui::TextEntry::OnKeyCodePressed keyboard navigation and editing handler.

#include "tier0/platform.h"

struct KeyValues;

struct IInput
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17();
    virtual bool IsKeyDown(int code); // 0x90 (18)
};

struct ScrollBar
{
    virtual void S000(); virtual void S001(); virtual void S002(); virtual void S003();
    virtual void S004(); virtual void S005(); virtual void S006(); virtual void S007();
    virtual void S008(); virtual void S009(); virtual void S010(); virtual void S011();
    virtual void S012(); virtual void S013(); virtual void S014(); virtual void S015();
    virtual void S016(); virtual void S017(); virtual void S018(); virtual void S019();
    virtual void S020(); virtual void S021(); virtual void S022(); virtual void S023();
    virtual void S024(); virtual void S025(); virtual void S026(); virtual void S027();
    virtual void S028(); virtual void S029(); virtual void S030(); virtual void S031();
    virtual void S032(); virtual void S033(); virtual void S034(); virtual void S035();
    virtual void S036(); virtual void S037(); virtual void S038(); virtual void S039();
    virtual void S040(); virtual void S041(); virtual void S042(); virtual void S043();
    virtual void S044(); virtual void S045(); virtual void S046(); virtual void S047();
    virtual void S048(); virtual void S049(); virtual void S050(); virtual void S051();
    virtual void S052(); virtual void S053(); virtual void S054(); virtual void S055();
    virtual void S056(); virtual void S057(); virtual void S058(); virtual void S059();
    virtual void S060(); virtual void S061(); virtual void S062(); virtual void S063();
    virtual void S064(); virtual void S065(); virtual void S066(); virtual void S067();
    virtual void S068(); virtual void S069(); virtual void S070(); virtual void S071();
    virtual void S072(); virtual void S073(); virtual void S074(); virtual void S075();
    virtual void S076(); virtual void S077(); virtual void S078(); virtual void S079();
    virtual void S080(); virtual void S081(); virtual void S082(); virtual void S083();
    virtual void S084(); virtual void S085(); virtual void S086(); virtual void S087();
    virtual void S088(); virtual void S089(); virtual void S090(); virtual void S091();
    virtual void S092(); virtual void S093(); virtual void S094(); virtual void S095();
    virtual void S096(); virtual void S097(); virtual void S098(); virtual void S099();
    virtual void S100(); virtual void S101(); virtual void S102(); virtual void S103();
    virtual void S104(); virtual void S105(); virtual void S106(); virtual void S107();
    virtual void S108(); virtual void S109(); virtual void S110(); virtual void S111();
    virtual void S112(); virtual void S113(); virtual void S114(); virtual void S115();
    virtual void S116(); virtual void S117(); virtual void S118(); virtual void S119();
    virtual void S120(); virtual void S121(); virtual void S122(); virtual void S123();
    virtual void S124(); virtual void S125(); virtual void S126(); virtual void S127();
    virtual void S128(); virtual void S129(); virtual void S130(); virtual void S131();
    virtual void S132(); virtual void S133(); virtual void S134(); virtual void S135();
    virtual void S136(); virtual void S137(); virtual void S138(); virtual void S139();
    virtual void S140(); virtual void S141(); virtual void S142(); virtual void S143();
    virtual void S144(); virtual void S145(); virtual void S146(); virtual void S147();
    virtual void S148(); virtual void S149(); virtual void S150(); virtual void S151();
    virtual void S152(); virtual void S153(); virtual void S154(); virtual void S155();
    virtual void S156(); virtual void S157(); virtual void S158(); virtual void S159();
    virtual void S160(); virtual void S161(); virtual void S162(); virtual void S163();
    virtual void S164(); virtual void S165(); virtual void S166(); virtual void S167();
    virtual void S168(); virtual void S169(); virtual void S170(); virtual void S171();
    virtual void S172(); virtual void S173(); virtual void S174(); virtual void S175();
    virtual void S176(); virtual void S177(); virtual void S178(); virtual void S179();
    virtual void S180(); virtual void S181(); virtual void S182(); virtual void S183();
    virtual void S184(); virtual void S185(); virtual void S186(); virtual void S187();
    virtual void S188(); virtual void S189(); virtual void S190(); virtual void S191();
    virtual void S192(); virtual void S193(); virtual void S194(); virtual void S195();
    virtual void S196(); virtual void S197(); virtual void S198(); virtual void S199();
    virtual void S200(); virtual void S201(); virtual void S202(); virtual void S203();
    virtual void S204(); virtual void S205(); virtual void S206(); virtual void S207();
    virtual void S208(); virtual void S209(); virtual void S210(); virtual void S211();
    virtual void S212(); virtual void S213(); virtual void S214(); virtual void S215();
    virtual void S216(); virtual void S217(); virtual void S218(); virtual void S219();
    virtual void S220(); virtual void S221(); virtual void S222(); virtual void S223();
    virtual void S224(); virtual void S225(); virtual void S226(); virtual void S227();
    virtual void S228(); virtual void S229(); virtual void S230(); virtual void S231();
    virtual void S232(); virtual void S233(); virtual void S234(); virtual void S235();
    virtual void S236(); virtual void S237(); virtual void S238();
    virtual void SetValue(int value);   // 0x778 (239)
    virtual int GetValue();             // 0x780 (240)
    virtual void S241(); virtual void S242(); virtual void S243();
    virtual int GetRangeWindow();       // 0x7a0 (244)
};

struct ISurface
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
    virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31();
    virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35();
    virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
    virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43();
    virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47();
    virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51();
    virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55();
    virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59();
    virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63();
    virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67();
    virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71();
    virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75();
    virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79();
    virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83();
    virtual void S84(); virtual void S85(); virtual void S86(); virtual void S87();
    virtual int GetFontTall(u32 font); // 0x2c0 (88)
};

struct TextEntryVTable
{
    u8 pad000[0x1c0];
    void (*PostActionSignal)(void*, KeyValues*);        // 0x1c0
    u8 pad1c8[0x3f0];
    void* (*GetPrevFocus)(void*);                       // 0x5b8
    void* (*GetNextFocus)(void*);                       // 0x5c0
    u8 pad5c8[0x1e0];
    void (*GotoLeft)(void*);                            // 0x7a8
    void (*GotoRight)(void*);                           // 0x7b0
    void (*GotoUp)(void*);                              // 0x7b8
    void (*GotoDown)(void*);                            // 0x7c0
    void (*GotoWordLeft)(void*);                        // 0x7c8
    void (*GotoWordRight)(void*);                       // 0x7d0
    void (*GotoTextStart)(void*);                       // 0x7d8
    void (*GotoTextEnd)(void*);                         // 0x7e0
    void (*GotoFirstOfLine)(void*);                     // 0x7e8
    void (*GotoEndOfLine)(void*);                       // 0x7f0
    u8 pad7f8[0x8];
    void (*InsertChar)(void*, u16, bool);               // 0x800
    u8 pad808[0x10];
    void (*Backspace)(void*);                           // 0x818
    void (*Delete)(void*);                              // 0x820
    u8 pad828[0x20];
    void (*CutSelected)(void*);                         // 0x848
    void (*Paste)(void*);                               // 0x850
    u8 pad858[0x48];
    void (*DeleteSelected)(void*);                      // 0x8a0
    void (*Undo)(void*);                                // 0x8a8
    void (*SaveUndoState)(void*);                       // 0x8b0
    u8 pad8b8[0x108];
    bool (*GetSelectedRange)(void*, int&, int&);        // 0x9c0
};

struct TextEntry
{
    TextEntryVTable* vtable;        // 0x000
    u8 pad008[0x297];
    bool m_bTabNavigates;           // 0x29f
    u8 pad2a0[0x180];
    bool m_bAllowIME;               // 0x420
    u8 pad421[0x67];
    int m_iCursorPos;               // 0x488
    bool m_bLastSelect;             // 0x48c
    bool m_bSelectMode;             // 0x48d
    u8 pad48e[0x16];
    int m_iCursorState[2];          // 0x4a4
    u8 pad4ac[0xc];
    u32 m_hFont;                    // 0x4b8
    u8 pad4bc[0x14];
    bool m_bNeedsLayout;            // 0x4d0
    bool m_bMultiline;              // 0x4d1
    u8 pad4d2[0x6];
    ScrollBar* m_pVertScrollBar;    // 0x4d8
    u8 pad4e0[0x29];
    bool m_bCatchEnterKey;          // 0x509
    bool m_bAllowTab;               // 0x50a
    u8 pad50b[0x1];
    bool m_bSendNewLines;           // 0x50c
    u8 pad50d[0x7];
    int m_iTabSpaces;               // 0x514
};

extern "C" IInput* GetInput_1401FD8C0();
extern "C" ISurface* GetSurface_1401FD8E0();
extern "C" void* __cdecl KeyValues_Alloc_140477E70(size_t size);
extern "C" KeyValues* KeyValues_InitCmd_140472D40(void* self, const char* name);
extern "C" void Panel_OnKeyCodePressed_1404C76A0(TextEntry* self, int code);
extern "C" int Panel_GetTall_1404C8D40(TextEntry* self);
extern "C" void TextEntry_Layout_1404FB710(TextEntry* self);
extern "C" void TextEntry_SelectAll_1404FC680(TextEntry* self, bool b);
extern "C" void TextEntry_SelectText_1404FCB00(TextEntry* self, bool forward);
extern "C" void TextEntry_ToggleIME_1404FD6E0(TextEntry* self);

// @decomp va=0x1404f6560 symbol=TextEntry_OnKeyCodePressed_1404F6560 status=cleaned name=CVmtTextEntry::OnKeyCodePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_OnKeyCodePressed_1404F6560(TextEntry* self, int code)
{
    int x0, x1;
    self->m_bLastSelect = self->m_bSelectMode;
    self->m_bSelectMode = false;

    bool bShift = (GetInput_1401FD8C0()->IsKeyDown(0x4f) || GetInput_1401FD8C0()->IsKeyDown(0x50)) ? true : false;
    bool bCtrl = (GetInput_1401FD8C0()->IsKeyDown(0x53) || GetInput_1401FD8C0()->IsKeyDown(0x54)) ? true : false;
    bool bAlt = (GetInput_1401FD8C0()->IsKeyDown(0x51) || GetInput_1401FD8C0()->IsKeyDown(0x52)) ? true : false;
    bool bWin = (GetInput_1401FD8C0()->IsKeyDown(0x55) || GetInput_1401FD8C0()->IsKeyDown(0x56)) ? true : false;

    bool bFallThrough = false;

    if (bCtrl && !bAlt)
    {
        switch (code)
        {
        case 0x0b: // A
            TextEntry_SelectAll_1404FC680(self, false);
            self->m_iCursorPos = self->m_iCursorState[1];
            break;
        case 0x0d: // C
        case 0x48: // INSERT
            self->vtable->CutSelected(self);
            break;
        case 0x20: // V
            self->vtable->DeleteSelected(self);
            self->vtable->Paste(self);
            break;
        case 0x22: // X
            self->vtable->CutSelected(self);
            self->vtable->DeleteSelected(self);
            break;
        case 0x24: // Z
            self->vtable->Undo(self);
            break;
        case 0x5b: // RIGHT
            self->vtable->GotoWordLeft(self);
            break;
        case 0x59: // LEFT
            self->vtable->GotoWordRight(self);
            break;
        case 0x40: // ENTER
            if (self->m_bMultiline)
            {
                self->vtable->DeleteSelected(self);
                self->vtable->SaveUndoState(self);
                self->vtable->InsertChar(self, '\n', false);
            }
            if (self->m_bSendNewLines)
            {
                void* kvMem = KeyValues_Alloc_140477E70(0x50);
                self->vtable->PostActionSignal(self, kvMem ? KeyValues_InitCmd_140472D40(kvMem, "TextNewLine") : nullptr);
            }
            break;
        case 0x4a: // HOME
            self->vtable->GotoFirstOfLine(self);
            break;
        case 0x4b: // END
            self->vtable->GotoEndOfLine(self);
            break;
        case 0x4c: // PAGEUP
            TextEntry_SelectText_1404FCB00(self, true);
            break;
        case 0x4d: // PAGEDOWN
            TextEntry_SelectText_1404FCB00(self, false);
            break;
        case 0x58: // UP
        case 0x5a: // DOWN
            if (self->m_bAllowIME)
                TextEntry_ToggleIME_1404FD6E0(self);
            else
                bFallThrough = true;
            break;
        default:
            bFallThrough = true;
            break;
        }
    }
    else if (bAlt)
    {
        if (!self->m_bAllowIME || code != 0x39)
            bFallThrough = true;
    }
    else
    {
        switch (code)
        {
        case 0x43: // TAB
            if (self->m_bAllowTab)
            {
                self->vtable->DeleteSelected(self);
                self->vtable->SaveUndoState(self);
                for (int i = 0; i < self->m_iTabSpaces; ++i)
                    self->vtable->InsertChar(self, ' ', false);
            }
            else
                bFallThrough = true;
            break;
        case 0x46: // ESCAPE
        case 0x4f: // LSHIFT
        case 0x50: // RSHIFT
            bFallThrough = true;
            break;
        case 0x48: // INSERT
            if (bShift)
            {
                self->vtable->DeleteSelected(self);
                self->vtable->Paste(self);
            }
            else
                bFallThrough = true;
            break;
        case 0x49: // DELETE
            if (bShift)
            {
                self->vtable->CutSelected(self);
                self->vtable->DeleteSelected(self);
            }
            else
                self->vtable->Delete(self);
            break;
        case 0x59: // LEFT
            self->vtable->GotoLeft(self);
            break;
        case 0x5b: // RIGHT
            self->vtable->GotoRight(self);
            break;
        case 0x58: // UP
            if (self->m_bMultiline)
                self->vtable->GotoUp(self);
            else if (self->m_bTabNavigates)
                bFallThrough = self->vtable->GetPrevFocus(self) == nullptr;
            else
                bFallThrough = true;
            break;
        case 0x5a: // DOWN
            if (self->m_bMultiline)
                self->vtable->GotoDown(self);
            else if (self->m_bTabNavigates)
                bFallThrough = self->vtable->GetNextFocus(self) == nullptr;
            else
                bFallThrough = true;
            break;
        case 0x4a: // HOME
            if (self->m_bMultiline)
                self->vtable->GotoTextStart(self);
            else
                self->vtable->GotoFirstOfLine(self);
            break;
        case 0x4b: // END
            self->vtable->GotoTextEnd(self);
            break;
        case 0x42: // BACKSPACE
            if (self->vtable->GetSelectedRange(self, x0, x1))
                self->vtable->DeleteSelected(self);
            else
                self->vtable->Backspace(self);
            break;
        case 0x40: // ENTER
            if (self->m_bMultiline && self->m_bCatchEnterKey)
            {
                self->vtable->DeleteSelected(self);
                self->vtable->SaveUndoState(self);
                self->vtable->InsertChar(self, '\n', false);
            }
            else
                bFallThrough = true;
            if (self->m_bSendNewLines)
            {
                void* kvMem = KeyValues_Alloc_140477E70(0x50);
                self->vtable->PostActionSignal(self, kvMem ? KeyValues_InitCmd_140472D40(kvMem, "TextNewLine") : nullptr);
            }
            break;
        case 0x4c: // PAGEUP
        {
            int oldVal = 0;
            bFallThrough = !self->m_bMultiline && !self->m_pVertScrollBar;
            if (self->m_pVertScrollBar)
                oldVal = self->m_pVertScrollBar->GetValue();
            if (self->m_bMultiline)
            {
                int fontTall = GetSurface_1401FD8E0()->GetFontTall(self->m_hFont);
                int lines = Panel_GetTall_1404C8D40(self) / (fontTall + 1);
                for (int i = 0; i < lines; ++i)
                    self->vtable->GotoUp(self);
            }
            if (self->m_pVertScrollBar)
            {
                int range = self->m_pVertScrollBar->GetRangeWindow();
                int newVal = self->m_pVertScrollBar->GetValue();
                int delta = range - (oldVal - newVal);
                self->m_pVertScrollBar->SetValue(oldVal - delta - 1);
            }
            break;
        }
        case 0x4d: // PAGEDOWN
        {
            int oldVal = 0;
            bFallThrough = !self->m_bMultiline && !self->m_pVertScrollBar;
            if (self->m_pVertScrollBar)
                oldVal = self->m_pVertScrollBar->GetValue();
            if (self->m_bMultiline)
            {
                int fontTall = GetSurface_1401FD8E0()->GetFontTall(self->m_hFont);
                int lines = Panel_GetTall_1404C8D40(self) / (fontTall + 1);
                for (int i = 0; i < lines; ++i)
                    self->vtable->GotoDown(self);
            }
            if (self->m_pVertScrollBar)
            {
                int range = self->m_pVertScrollBar->GetRangeWindow();
                int newVal = self->m_pVertScrollBar->GetValue();
                int delta = range - (newVal - oldVal);
                self->m_pVertScrollBar->SetValue(oldVal + delta + 1);
            }
            break;
        }
        case 0x5c: case 0x5d: case 0x5e: case 0x5f:
        case 0x60: case 0x61: case 0x62: case 0x63:
        case 0x64: case 0x65: case 0x66: case 0x67:
            bFallThrough = true;
            break;
        default:
            return;
        }
    }

    self->m_iCursorState[1] = self->m_iCursorPos;
    if (self->m_bNeedsLayout)
        TextEntry_Layout_1404FB710(self);

    if (bFallThrough)
    {
        self->m_bSelectMode = self->m_bLastSelect;
        Panel_OnKeyCodePressed_1404C76A0(self, code);
    }
}
