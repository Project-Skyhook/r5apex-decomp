#include "tier0/platform.h"

namespace vgui
{

typedef u64 VPANEL;
typedef s32 HInputContext;

enum
{
    MOUSE_FIRST = 108,
    MOUSE_COUNT = 7,
    KEY_COUNT = 310,
};

struct KeyCodeNameEntry
{
    u8 m_pad00[2];
    char m_szName[1];
};

struct IMELanguageEntry
{
    u16 m_nLanguageID;
    u8 m_pad02[0x06];
    const char* m_pszShortCode;        // 0x08
    const wchar_t* m_pwszName;         // 0x10
    bool m_bInvertComposition;         // 0x18
    u8 m_pad19[0x07];
};

struct IMEConversionModeEntry
{
    u32 m_dwClearConversion;           // 0x00
    u32 m_dwSetConversion;             // 0x04
    u32 m_dwClearSentence;             // 0x08
    u32 m_dwSetSentence;               // 0x0C
};

struct ConVarInput
{
    u8 m_pad[0x6C];
    int m_nValue;
};

struct Point2D
{
    int x;
    int y;
};

struct Rect2D
{
    int left;
    int top;
    int right;
    int bottom;
};

struct CandidateForm
{
    u32 dwIndex;
    u32 dwStyle;
    Point2D ptCurrentPos;
    Rect2D rcArea;
};

class IIMEController
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual u16 GetCurrentLanguageID() = 0;                                    // 0x10
    virtual void pad_03() = 0;
    virtual void FormatLanguageShortCode(const char* shortCode, char* buf, int bufSize) = 0; // 0x20
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual const wchar_t* GetCompositionString(int* outLen) = 0;              // 0x38
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual int GetIMECandidateListCount() = 0;                                // 0x58
    virtual void GetIMECandidate(int num, int maxChars, wchar_t* dest) = 0;    // 0x60
};

class ISurfaceInput
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual void pad_92() = 0;
    virtual void pad_93() = 0;
    virtual void pad_94() = 0;
    virtual void pad_95() = 0;
    virtual void pad_96() = 0;
    virtual void pad_97() = 0;
    virtual void pad_98() = 0;
    virtual void pad_99() = 0;
    virtual void pad_100() = 0;
    virtual void pad_101() = 0;
    virtual void pad_102() = 0;
    virtual void pad_103() = 0;
    virtual void pad_104() = 0;
    virtual void pad_105() = 0;
    virtual void pad_106() = 0;
    virtual void pad_107() = 0;
    virtual void pad_108() = 0;
    virtual void pad_109() = 0;
    virtual void pad_110() = 0;
    virtual void pad_111() = 0;
    virtual void pad_112() = 0;
    virtual void pad_113() = 0;
    virtual void pad_114() = 0;
    virtual void pad_115() = 0;
    virtual void pad_116() = 0;
    virtual void pad_117() = 0;
    virtual void pad_118() = 0;
    virtual void pad_119() = 0;
    virtual void pad_120() = 0;
    virtual void pad_121() = 0;
    virtual void pad_122() = 0;
    virtual void pad_123() = 0;
    virtual void pad_124() = 0;
    virtual void pad_125() = 0;
    virtual void pad_126() = 0;
    virtual void pad_127() = 0;
    virtual void pad_128() = 0;
    virtual void pad_129() = 0;
    virtual void pad_130() = 0;
    virtual void pad_131() = 0;
    virtual void pad_132() = 0;
    virtual void pad_133() = 0;
    virtual void pad_134() = 0;
    virtual void pad_135() = 0;
    virtual void pad_136() = 0;
    virtual void pad_137() = 0;
    virtual void pad_138() = 0;
    virtual void pad_139() = 0;
    virtual void pad_140() = 0;
    virtual void pad_141() = 0;
    virtual void pad_142() = 0;
    virtual void pad_143() = 0;
    virtual void pad_144() = 0;
    virtual void pad_145() = 0;
    virtual void pad_146() = 0;
    virtual void GetProportionalScaledCoord(int& x, int& y) = 0;               // 0x498
    virtual void pad_148() = 0;
    virtual void pad_149() = 0;
    virtual void pad_150() = 0;
    virtual void pad_151() = 0;
    virtual void pad_152() = 0;
    virtual void pad_153() = 0;
    virtual void pad_154() = 0;
    virtual void pad_155() = 0;
    virtual void pad_156() = 0;
    virtual void pad_157() = 0;
    virtual void pad_158() = 0;
    virtual void pad_159() = 0;
    virtual void pad_160() = 0;
    virtual void pad_161() = 0;
    virtual void pad_162() = 0;
    virtual void pad_163() = 0;
    virtual void pad_164() = 0;
    virtual void pad_165() = 0;
    virtual void pad_166() = 0;
    virtual void pad_167() = 0;
    virtual void pad_168() = 0;
    virtual void pad_169() = 0;
    virtual void pad_170() = 0;
    virtual void pad_171() = 0;
    virtual void pad_172() = 0;
    virtual void pad_173() = 0;
    virtual void pad_174() = 0;
    virtual void pad_175() = 0;
    virtual void pad_176() = 0;
    virtual void pad_177() = 0;
    virtual void pad_178() = 0;
    virtual void pad_179() = 0;
    virtual void pad_180() = 0;
    virtual void pad_181() = 0;
    virtual void pad_182() = 0;
    virtual void pad_183() = 0;
    virtual void pad_184() = 0;
    virtual void pad_185() = 0;
    virtual void pad_186() = 0;
    virtual void pad_187() = 0;
    virtual bool IsCursorVisible() = 0;                                        // 0x5E0
};

class IKeyValuesSystemInput
{
public:
    virtual void pad_00() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0;                          // 0x08
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual int GetSymbolForStringCaseSensitive(int& caseInsensitiveSymbol, const char* name, bool bCreate) = 0; // 0x50
};

struct KeyValuesRaw
{
    u32 m_iKeyName : 24;               // 0x00
    u32 m_iKeyNameCaseSensitive1 : 8;  // 0x03
    u32 m_pad04;                       // 0x04
    char* m_sValue;                    // 0x08
    wchar_t* m_wsValue;                // 0x10
    void* m_pValue;                    // 0x18
    u8 m_pad20[0x08];                  // 0x20
    union
    {
        struct
        {
            u8 m_iDataType;            // 0x28
            u8 m_bHasEscapeSequences;  // 0x29
            u16 m_iKeyNameCaseSensitive2; // 0x2A
        };
        u32 m_nDataTypeFlags;          // 0x28
    };
    u32 m_pad2C;                       // 0x2C
    KeyValuesRaw* m_pPeer;             // 0x30
    KeyValuesRaw* m_pSub;              // 0x38
    KeyValuesRaw* m_pChain;            // 0x40
    u64 m_pad48;                       // 0x48
};

struct PanelHandleVector
{
    VPANEL* m_pElements;               // 0x00
    int m_nAllocationCount;            // 0x08
    int m_nGrowSize;                   // 0x0C
    u64 m_pad10;                       // 0x10
    int m_Size;                        // 0x18
    u32 m_pad1C;                       // 0x1C
};

struct KeyRepeatHandler
{
    u64 m_bAliasDown[6];               // 0x00..0x2F
    u8 m_pad30[0x10];                  // 0x30..0x3F
    bool m_bHaveKeyDown;               // 0x40
    u8 m_pad41[0x07];                  // 0x41..0x47
};

struct InputContext_t
{
    VPANEL m_pRootPanel;                    // 0x000
    bool m_MousePressed[MOUSE_COUNT];       // 0x008
    bool m_MouseDoublePressed[MOUSE_COUNT]; // 0x00F
    bool m_MouseDown[MOUSE_COUNT];          // 0x016
    bool m_MouseReleased[MOUSE_COUNT];      // 0x01D
    bool m_KeyPressed[KEY_COUNT];           // 0x024
    bool m_KeyTyped[KEY_COUNT];             // 0x15A
    bool m_KeyDown[KEY_COUNT];              // 0x290
    bool m_KeyReleased[KEY_COUNT];          // 0x3C6
    u8 m_pad4FC[4];                         // 0x4FC
    VPANEL m_pKeyFocus;                     // 0x500
    VPANEL m_pOldKeyFocus;                  // 0x508
    VPANEL m_pMouseFocus;                   // 0x510
    VPANEL m_pMouseOver;                    // 0x518
    VPANEL m_pMouseCapture;                 // 0x520
    int m_nMouseCaptureStartCode;           // 0x528
    u32 m_pad52C;                           // 0x52C
    VPANEL m_pAppModal;                     // 0x530
    int m_nCursorX;                         // 0x538
    int m_nCursorY;                         // 0x53C
    int m_nLastPostedCursorX;               // 0x540
    int m_nLastPostedCursorY;               // 0x544
    int m_nExternallySetCursorX;            // 0x548
    int m_nExternallySetCursorY;            // 0x54C
    int m_nPendingCursorX;                  // 0x550
    int m_nPendingCursorY;                  // 0x554
    bool m_bPendingCursorPos;               // 0x558
    bool m_bModalSubTreeReceiveMessages;    // 0x559
    bool m_bRestrictMessagesToModalSubTree; // 0x55A
    bool m_bRestrictMouseToModalSubTree;    // 0x55B
    u32 m_pad55C;                           // 0x55C
    VPANEL m_pModalSubTree;                 // 0x560
    VPANEL m_pModalSubTreeUnhandled;        // 0x568
    PanelHandleVector m_UnhandledListeners; // 0x570
    KeyRepeatHandler m_KeyRepeater;         // 0x590
    int m_Previous;                         // 0x5D8
    int m_Next;                             // 0x5DC
};                                          // sizeof == 0x5E0

struct InputContextList
{
    InputContext_t* m_pMemory;         // 0x00
    u8 m_pad08[0x10];                  // 0x08
    int m_Head;                        // 0x18
    int m_Tail;                        // 0x1C
    int m_FirstFree;                   // 0x20
    int m_ElementCount;                // 0x24
};

struct CInputWin32Layout
{
    void* vftable;                     // 0x000
    u8 m_pad008[0x08];                 // 0x008
    KeyCodeNameEntry* m_KeyNames[107]; // 0x010
    u8 m_DefaultContextBase[0x5D8];    // 0x368..0x940
    HInputContext m_hContext;          // 0x940
    u32 m_pad944;                      // 0x944
    InputContextList m_Contexts;       // 0x948
    u8 m_pad970[0x10];                 // 0x970
    void* m_hIMEWindow;                // 0x980
};

FORCEINLINE InputContext_t* GetDefaultInputContext(CInputWin32Layout* self)
{
    return reinterpret_cast<InputContext_t*>(self->m_DefaultContextBase);
}

FORCEINLINE InputContext_t* GetInputContext(CInputWin32Layout* self, HInputContext context)
{
    if (context == -1)
        return GetDefaultInputContext(self);
    return &self->m_Contexts.m_pMemory[context];
}

FORCEINLINE InputContext_t* GetCurrentInputContext(CInputWin32Layout* self)
{
    return GetInputContext(self, self->m_hContext);
}

FORCEINLINE KeyValuesRaw* AllocNamedKeyValues(IKeyValuesSystemInput* kvSys, const char* name)
{
    KeyValuesRaw* kv = static_cast<KeyValuesRaw*>(kvSys->AllocKeyValuesMemory(sizeof(KeyValuesRaw)));
    if (kv)
    {
        kv->m_iKeyName = 0;
        kv->m_iKeyNameCaseSensitive1 = 0;
        int caseInsensitive = -1;
        kv->m_nDataTypeFlags = 0;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        kv->m_sValue = nullptr;
        kv->m_wsValue = nullptr;
        kv->m_pValue = nullptr;
        int caseSensitive = kvSys->GetSymbolForStringCaseSensitive(caseInsensitive, name, true);
        kv->m_iKeyName = (u32)caseInsensitive;
        kv->m_iKeyNameCaseSensitive1 = (u8)caseSensitive;
        kv->m_iKeyNameCaseSensitive2 = (u16)(caseSensitive >> 8);
        return kv;
    }
    return nullptr;
}

} // namespace vgui

extern "C"
{
extern vgui::IMELanguageEntry g_IMELanguageList[];
extern vgui::ConVarInput* g_pConVarIME;
extern vgui::IIMEController* g_pIMEController;
extern vgui::ISurfaceInput* g_pSurfaceInput;
extern vgui::ISurfaceInput* g_pSurfaceCursor;
extern u8 g_KeyValuesSystemInput[];
extern u8 g_InputThreadFlags;

extern void CInputWin32_SetCursorPosInternal(vgui::CInputWin32Layout* self, int x, int y);
extern void CInputWin32_NotifyModalSubTreeChange(vgui::CInputWin32Layout* self, vgui::VPANEL panel, bool enter);
extern void CInputWin32_SetMouseCapture(vgui::CInputWin32Layout* self, vgui::VPANEL panel);
extern bool CInputWin32_IsPanelValid(vgui::CInputWin32Layout* self, vgui::VPANEL panel, bool bCheck);
extern bool CInputWin32_PostKeyMessage(vgui::CInputWin32Layout* self, vgui::KeyValuesRaw* msg);
extern vgui::KeyValuesRaw* KeyValues_CtorInt(vgui::KeyValuesRaw* kv, const char* name, const char* key, int value);
extern vgui::KeyValuesRaw* KeyValues_CtorWStr(vgui::KeyValuesRaw* kv, const char* name, const char* key, const wchar_t* value);
extern void CInputWin32_InternalCursorMoved(vgui::CInputWin32Layout* self, int x, int y);
extern void PanelHandleVector_Grow(vgui::PanelHandleVector* vec, int num);
extern void KeyRepeatHandler_KeyUp(vgui::KeyRepeatHandler* handler, int code);

__declspec(dllimport) void* __stdcall GetKeyboardLayout(u32 idThread);
__declspec(dllimport) void* __stdcall ImmGetContext(void* hwnd);
__declspec(dllimport) int __stdcall ImmReleaseContext(void* hwnd, void* himc);
__declspec(dllimport) int __stdcall ImmSetCandidateWindow(void* himc, vgui::CandidateForm* lpCandidate);
__declspec(dllimport) int __stdcall ImmGetConversionStatus(void* himc, u32* lpdwConversion, u32* lpdwSentence);
__declspec(dllimport) int __stdcall ImmSetConversionStatus(void* himc, u32 fdwConversion, u32 fdwSentence);
}

// @decomp va=0x14051d700 symbol=CInputWin32_GetMouseCapture status=cleaned name=CInputWin32::GetMouseCapture subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CInputWin32_GetMouseCapture(vgui::CInputWin32Layout* self)
{
    return vgui::GetCurrentInputContext(self)->m_pMouseCapture;
}

// @decomp va=0x14051d9d0 symbol=CInputWin32_GetFocus status=cleaned name=CInputWin32::GetFocus subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CInputWin32_GetFocus(vgui::CInputWin32Layout* self)
{
    return vgui::GetCurrentInputContext(self)->m_pKeyFocus;
}

// @decomp va=0x14051da10 symbol=CInputWin32_GetMouseOver status=cleaned name=CInputWin32::GetMouseOver subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CInputWin32_GetMouseOver(vgui::CInputWin32Layout* self)
{
    return vgui::GetCurrentInputContext(self)->m_pMouseOver;
}

// @decomp va=0x14051da40 symbol=CInputWin32_GetMouseFocus status=cleaned name=CInputWin32::GetMouseFocus subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CInputWin32_GetMouseFocus(vgui::CInputWin32Layout* self)
{
    return vgui::GetCurrentInputContext(self)->m_pMouseFocus;
}

// @decomp va=0x14051fd70 symbol=CInputWin32_GetAppModalSurface status=cleaned name=CInputWin32::GetAppModalSurface subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CInputWin32_GetAppModalSurface(vgui::CInputWin32Layout* self)
{
    return vgui::GetCurrentInputContext(self)->m_pAppModal;
}

// @decomp va=0x140521e10 symbol=CInputWin32_SetModalSubTreeReceiveMessages status=cleaned name=CInputWin32::SetModalSubTreeReceiveMessages subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetModalSubTreeReceiveMessages(vgui::CInputWin32Layout* self, bool state)
{
    vgui::GetCurrentInputContext(self)->m_bModalSubTreeReceiveMessages = state;
}

// @decomp va=0x14051fda0 symbol=CInputWin32_SetAppModalSurface status=cleaned name=CInputWin32::SetAppModalSurface subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetAppModalSurface(vgui::CInputWin32Layout* self, vgui::VPANEL panel)
{
    vgui::GetCurrentInputContext(self)->m_pAppModal = panel;
}

// @decomp va=0x140521d20 symbol=CInputWin32_IsModalSubTreeRestrictingMessages status=cleaned name=CInputWin32::IsModalSubTreeRestrictingMessages subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CInputWin32_IsModalSubTreeRestrictingMessages(vgui::CInputWin32Layout* self)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (!ctx)
        return true;
    return ctx->m_bRestrictMessagesToModalSubTree;
}

// @decomp va=0x140521da0 symbol=CInputWin32_IsModalSubTreeRestrictingMouse status=cleaned name=CInputWin32::IsModalSubTreeRestrictingMouse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CInputWin32_IsModalSubTreeRestrictingMouse(vgui::CInputWin32Layout* self)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (!ctx)
        return true;
    return ctx->m_bRestrictMouseToModalSubTree;
}

// @decomp va=0x14051fdd0 symbol=CInputWin32_ReleaseAppModalSurface status=cleaned name=CInputWin32::ReleaseAppModalSurface subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_ReleaseAppModalSurface(vgui::CInputWin32Layout* self)
{
    vgui::GetCurrentInputContext(self)->m_pAppModal = 0;
}

// @decomp va=0x14051df90 symbol=CInputWin32_SetCursorPosDirect status=cleaned name=CInputWin32::SetCursorPosDirect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetCursorPosDirect(vgui::CInputWin32Layout* self, int x, int y)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    ctx->m_nLastPostedCursorX = x;
    ctx->m_nLastPostedCursorY = y;
}

// @decomp va=0x140521ce0 symbol=CInputWin32_SetModalSubTreeRestrictMessages status=cleaned name=CInputWin32::SetModalSubTreeRestrictMessages subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetModalSubTreeRestrictMessages(vgui::CInputWin32Layout* self, bool restrict)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (ctx && ctx->m_pModalSubTree)
        ctx->m_bRestrictMessagesToModalSubTree = restrict;
}

// @decomp va=0x140521d60 symbol=CInputWin32_SetModalSubTreeRestrictMouse status=cleaned name=CInputWin32::SetModalSubTreeRestrictMouse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetModalSubTreeRestrictMouse(vgui::CInputWin32Layout* self, bool restrict)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (ctx && ctx->m_pModalSubTree)
        ctx->m_bRestrictMouseToModalSubTree = restrict;
}

// @decomp va=0x14051dd10 symbol=CInputWin32_SetCursorPos status=cleaned name=CInputWin32::SetCursorPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetCursorPos(vgui::CInputWin32Layout* self, int x, int y)
{
    if (g_InputThreadFlags & 4)
    {
        vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
        ctx->m_nPendingCursorX = x;
        ctx->m_nPendingCursorY = y;
        ctx->m_bPendingCursorPos = true;
    }
    else
    {
        CInputWin32_SetCursorPosInternal(self, x, y);
    }
}

// @decomp va=0x140521750 symbol=CInputWin32_GetShouldInvertCompositionString status=cleaned name=CInputWin32::GetShouldInvertCompositionString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CInputWin32_GetShouldInvertCompositionString(vgui::CInputWin32Layout* self)
{
    (void)self;
    u16 langId = (u16)(uintptr_t)GetKeyboardLayout(0);
    vgui::IMELanguageEntry* found = nullptr;
    for (u32 i = 0; i < 168; i++)
    {
        if (g_IMELanguageList[i].m_nLanguageID == langId)
        {
            found = &g_IMELanguageList[i];
            break;
        }
    }
    if (!found)
        return false;
    return found->m_bInvertComposition;
}

// @decomp va=0x14051e080 symbol=CInputWin32_ResetKeyRepeat status=cleaned name=CInputWin32::ResetKeyRepeat subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_ResetKeyRepeat(vgui::CInputWin32Layout* self)
{
    volatile vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    ctx->m_KeyRepeater.m_bAliasDown[0] = 0;
    ctx->m_KeyRepeater.m_bAliasDown[1] = 0;
    ctx->m_KeyRepeater.m_bAliasDown[2] = 0;
    ctx->m_KeyRepeater.m_bAliasDown[3] = 0;
    ctx->m_KeyRepeater.m_bAliasDown[4] = 0;
    ctx->m_KeyRepeater.m_bAliasDown[5] = 0;
    ctx->m_KeyRepeater.m_bHaveKeyDown = false;
}

// @decomp va=0x14051f5e0 symbol=CInputWin32_InternalKeyCodeState status=cleaned name=CInputWin32::InternalKeyCodeState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_InternalKeyCodeState(vgui::CInputWin32Layout* self, int code, bool down)
{
    if ((u32)code <= 107 || (u32)(code - 115) <= 193)
    {
        vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
        if (down)
            ctx->m_KeyPressed[code] = true;
        else
            ctx->m_KeyReleased[code] = true;
        ctx->m_KeyDown[code] = down;
    }
}

// @decomp va=0x140521c40 symbol=CInputWin32_ReleaseModalSubTree status=cleaned name=CInputWin32::ReleaseModalSubTree subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_ReleaseModalSubTree(vgui::CInputWin32Layout* self, vgui::VPANEL unused)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (!ctx)
        return;

    if (ctx->m_pModalSubTree)
        CInputWin32_NotifyModalSubTreeChange(self, unused, false);

    ctx->m_pModalSubTree = 0;
    ctx->m_pModalSubTreeUnhandled = 0;
    ctx->m_bRestrictMessagesToModalSubTree = false;
    ctx->m_bRestrictMouseToModalSubTree = false;
}

// @decomp va=0x14051d690 symbol=CInputWin32_SetMouseCaptureEx status=cleaned name=CInputWin32::SetMouseCaptureEx subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetMouseCaptureEx(vgui::CInputWin32Layout* self, vgui::VPANEL panel, int captureStartMouseCode)
{
    CInputWin32_SetMouseCapture(self, panel);
    if (CInputWin32_IsPanelValid(self, panel, true))
    {
        vgui::GetCurrentInputContext(self)->m_nMouseCaptureStartCode = captureStartMouseCode;
    }
}

// @decomp va=0x1405216d0 symbol=CInputWin32_SetCandidateWindowPos status=cleaned name=CInputWin32::SetCandidateWindowPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetCandidateWindowPos(vgui::CInputWin32Layout* self, int x, int y)
{
    void* himc = ImmGetContext(self->m_hIMEWindow);
    if (himc)
    {
        vgui::CandidateForm form;
        form.dwIndex = 0;
        form.dwStyle = 0x20;
        form.ptCurrentPos.x = x;
        form.ptCurrentPos.y = y;
        ImmSetCandidateWindow(himc, &form);
        ImmReleaseContext(self->m_hIMEWindow, himc);
    }
}

// @decomp va=0x14051f550 symbol=CInputWin32_InternalMouseCodeState status=cleaned name=CInputWin32::InternalMouseCodeState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_InternalMouseCodeState(vgui::CInputWin32Layout* self, int code, int state)
{
    if ((u32)(code - vgui::MOUSE_FIRST) <= 6)
    {
        vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
        switch (state)
        {
        case 0:
            ctx->m_MouseReleased[code - vgui::MOUSE_FIRST] = true;
            break;
        case 1:
            ctx->m_MousePressed[code - vgui::MOUSE_FIRST] = true;
            break;
        case 2:
            ctx->m_MouseDoublePressed[code - vgui::MOUSE_FIRST] = true;
            break;
        }
        ctx->m_MouseDown[code - vgui::MOUSE_FIRST] = (state != 0);
    }
}

// @decomp va=0x14051deb0 symbol=CInputWin32_GetCursorPosition status=cleaned name=CInputWin32::GetCursorPosition subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_GetCursorPosition(vgui::CInputWin32Layout* self, int& x, int& y)
{
    if (!g_pSurfaceInput->IsCursorVisible())
    {
        x = -1;
        y = -1;
        return;
    }
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    x = ctx->m_nCursorX;
    y = ctx->m_nCursorY;
}

// @decomp va=0x14051e6a0 symbol=CInputWin32_UpdateCursorPosInternal status=cleaned name=CInputWin32::UpdateCursorPosInternal subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_UpdateCursorPosInternal(vgui::CInputWin32Layout* self)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (ctx->m_bPendingCursorPos)
    {
        int x = ctx->m_nPendingCursorX;
        int y = ctx->m_nPendingCursorY;
        ctx->m_nCursorX = x;
        ctx->m_nCursorY = y;
        ctx->m_bPendingCursorPos = false;
        ctx->m_nExternallySetCursorY = -9999;
        ctx->m_nExternallySetCursorX = -9999;
        CInputWin32_SetCursorPosInternal(self, x, y);
        CInputWin32_InternalCursorMoved(self, ctx->m_nCursorX, ctx->m_nCursorY);
    }
}

// @decomp va=0x14051f910 symbol=CInputWin32_InternalKeyCodeTyped status=cleaned name=CInputWin32::InternalKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_InternalKeyCodeTyped(vgui::CInputWin32Layout* self, int code)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if ((u32)code <= 107 || (u32)(code - 115) <= 193)
    {
        ctx->m_KeyTyped[code] = true;
        vgui::IKeyValuesSystemInput* kvSys = reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput);
        vgui::KeyValuesRaw* kv = static_cast<vgui::KeyValuesRaw*>(kvSys->AllocKeyValuesMemory(0x50));
        if (kv)
            kv = KeyValues_CtorInt(kv, "KeyCodeTyped", "code", code);
        CInputWin32_PostKeyMessage(self, kv);
    }
}

// @decomp va=0x1405217a0 symbol=CInputWin32_RegisterKeyCodeUnhandledListener status=cleaned name=CInputWin32::RegisterKeyCodeUnhandledListener subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_RegisterKeyCodeUnhandledListener(vgui::CInputWin32Layout* self, vgui::VPANEL panel)
{
    if (!panel)
        return;

    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (!ctx)
        return;

    vgui::PanelHandleVector* list = &ctx->m_UnhandledListeners;
    int count = list->m_Size;
    int idx = -1;
    for (int i = 0; i < count; i++)
    {
        if (list->m_pElements[i] == panel)
        {
            idx = i;
            break;
        }
    }
    if (idx == -1)
    {
        PanelHandleVector_Grow(list, 1);
        list->m_pElements[count] = panel;
    }
}

// @decomp va=0x14051dc70 symbol=CInputWin32_InternalCursorMovedScaled status=cleaned name=CInputWin32::InternalCursorMovedScaled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_InternalCursorMovedScaled(vgui::CInputWin32Layout* self, int x, int y, bool force)
{
    g_pSurfaceCursor->GetProportionalScaledCoord(x, y);
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (force || ctx->m_nCursorX != x || ctx->m_nCursorY != y)
    {
        ctx->m_nCursorX = x;
        ctx->m_nCursorY = y;
        CInputWin32_InternalCursorMoved(self, x, y);
    }
}

// @decomp va=0x14051fa40 symbol=CInputWin32_InternalKeyCodeReleased status=cleaned name=CInputWin32::InternalKeyCodeReleased subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CInputWin32_InternalKeyCodeReleased(vgui::CInputWin32Layout* self, int code)
{
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if ((u32)code > 107 && (u32)(code - 115) > 193)
        return false;

    KeyRepeatHandler_KeyUp(&ctx->m_KeyRepeater, code);
    vgui::IKeyValuesSystemInput* kvSys = reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput);
    vgui::KeyValuesRaw* kv = static_cast<vgui::KeyValuesRaw*>(kvSys->AllocKeyValuesMemory(0x50));
    if (kv)
        kv = KeyValues_CtorInt(kv, "KeyCodeReleased", "code", code);
    return CInputWin32_PostKeyMessage(self, kv);
}

// @decomp va=0x140520de0 symbol=CInputWin32_OnIMEComposition status=cleaned name=CInputWin32::OnIMEComposition subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_OnIMEComposition(vgui::CInputWin32Layout* self, int flags)
{
    (void)flags;
    if (!g_pConVarIME->m_nValue || !g_pIMEController)
        return;

    int len;
    const wchar_t* compStr = g_pIMEController->GetCompositionString(&len);
    vgui::InputContext_t* ctx = vgui::GetCurrentInputContext(self);
    if (!ctx)
        return;

    vgui::IKeyValuesSystemInput* kvSys = reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput);
    vgui::KeyValuesRaw* kv = static_cast<vgui::KeyValuesRaw*>(kvSys->AllocKeyValuesMemory(0x50));
    if (kv)
        kv = KeyValues_CtorWStr(kv, "DoCompositionString", "string", compStr);
    CInputWin32_PostKeyMessage(self, kv);
}

// @decomp va=0x140520d30 symbol=CInputWin32_OnChangeIMEConversionModeByHandle status=cleaned name=CInputWin32::OnChangeIMEConversionModeByHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_OnChangeIMEConversionModeByHandle(vgui::CInputWin32Layout* self, const vgui::IMEConversionModeEntry* mode)
{
    if (!mode)
        return;

    void* hwnd = self->m_hIMEWindow;
    void* himc = ImmGetContext(hwnd);
    if (!himc)
        return;

    u32 conv;
    u32 sent;
    ImmGetConversionStatus(himc, &conv, &sent);
    conv &= ~mode->m_dwClearConversion;
    sent &= ~mode->m_dwClearSentence;
    ImmSetConversionStatus(himc, conv, sent);
    conv |= mode->m_dwSetConversion;
    sent |= mode->m_dwSetSentence;
    ImmSetConversionStatus(himc, conv, sent);
    ImmReleaseContext(hwnd, himc);
}

// @decomp va=0x140520e90 symbol=CInputWin32_OnIMECompositionEnd status=cleaned name=CInputWin32::OnIMECompositionEnd subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_OnIMECompositionEnd(vgui::CInputWin32Layout* self)
{
    if (!vgui::GetCurrentInputContext(self))
        return;
    CInputWin32_PostKeyMessage(self, vgui::AllocNamedKeyValues(reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput), "DoIMECompositionEnd"));
}

// @decomp va=0x140521430 symbol=CInputWin32_OnIMEStateUpdate status=cleaned name=CInputWin32::OnIMEStateUpdate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_OnIMEStateUpdate(vgui::CInputWin32Layout* self)
{
    if (!vgui::GetCurrentInputContext(self))
        return;
    CInputWin32_PostKeyMessage(self, vgui::AllocNamedKeyValues(reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput), "DoIMEStateUpdate"));
}

// @decomp va=0x140521510 symbol=CInputWin32_OnIMECompositionUpdate status=cleaned name=CInputWin32::OnIMECompositionUpdate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_OnIMECompositionUpdate(vgui::CInputWin32Layout* self)
{
    if (!vgui::GetCurrentInputContext(self))
        return;
    CInputWin32_PostKeyMessage(self, vgui::AllocNamedKeyValues(reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput), "DoIMECompositionUpdate"));
}

// @decomp va=0x1405215f0 symbol=CInputWin32_OnIMEStyleUpdate status=cleaned name=CInputWin32::OnIMEStyleUpdate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_OnIMEStyleUpdate(vgui::CInputWin32Layout* self)
{
    if (!vgui::GetCurrentInputContext(self))
        return;
    CInputWin32_PostKeyMessage(self, vgui::AllocNamedKeyValues(reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput), "DoIMEStyleUpdate"));
}
