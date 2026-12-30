#include <cstring>
#include <intrin.h>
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

struct IMELanguageEntry
{
    u16 m_nLanguageID;
    u8 m_pad02[0x06];
    const char* m_pszShortCode;        // 0x08
    const wchar_t* m_pwszName;         // 0x10
    bool m_bInvertComposition;         // 0x18
    u8 m_pad19[0x07];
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

struct InputEvent_t
{
    int m_nType;                       // 0x00
    int m_nTick;                       // 0x04
    int m_nData;                       // 0x08
    int m_nData2;                      // 0x0C
    int m_nData3;                      // 0x10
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
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual int GetIMECandidateListCount() = 0;                                // 0x58
    virtual void GetIMECandidate(int num, int maxChars, wchar_t* dest) = 0;    // 0x60
};

class IMemAllocInput
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void Free(void* pMem) = 0;                                         // 0x28
};

class IVPanelInput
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
    virtual bool HasParent(IVPanelInput* potentialParent) = 0;                 // 0x180
};

class IVGuiInput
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
    virtual void PostMessage(VPANEL target, void* params, VPANEL from, float delaySeconds) = 0; // 0xB8
    virtual void DispatchMessages() = 0;                                       // 0xC0
};

class IInputSystemCursor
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
    virtual void SetCursorPosition(void* hCursor) = 0;                         // 0x48
};

class ISurfaceInputEvents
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
    virtual void SetCursorAlwaysVisible(bool visible) = 0;                     // 0x228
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
    virtual void SolveTraverse(VPANEL panel) = 0;                              // 0x2A0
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
    virtual void EnableMouseCapture(VPANEL panel, bool state) = 0;             // 0x398
    virtual void pad_116() = 0;
    virtual void pad_117() = 0;
    virtual void pad_118() = 0;
    virtual void pad_119() = 0;
    virtual void pad_120() = 0;
    virtual bool HasCursorPosFunctions() = 0;                                  // 0x3C8
    virtual void SurfaceGetCursorPos(int& x, int& y) = 0;                      // 0x3D0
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
    virtual void FreeKeyValuesMemory(void* pMem) = 0;                          // 0x10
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
    union
    {
        void* m_pValue;
        int m_iValue;
    };                                 // 0x18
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
    intp m_nAllocationCount;           // 0x08
    intp m_nGrowSize;                  // 0x10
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
    const void* vftable;                     // 0x000
    int m_nInputFlag08;                // 0x008
    u32 m_pad00C;                      // 0x00C
    const char* m_KeyNames[107]; // 0x010
    u8 m_DefaultContextBase[0x5D8];    // 0x368..0x940
    HInputContext m_hContext;          // 0x940
    u32 m_pad944;                      // 0x944
    InputContextList m_Contexts;       // 0x948
    int m_State970;
    int m_Index974;
    u64 m_State978;                 // 0x970
    void* m_hIMEWindow;                // 0x980
    void* m_pIMECandidateList;         // 0x988
    int m_Index990;                    // 0x990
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
extern vgui::ISurfaceInputEvents* g_pSurfaceInput;
extern vgui::ISurfaceInputEvents* g_pSurfaceCursor;
extern vgui::ISurfaceInputEvents* g_pSurfaceMat;
extern vgui::ISurfaceInputEvents* g_pSurfaceWin;
extern vgui::IInputSystemCursor* g_pInputSystem;
extern vgui::IMemAllocInput* g_pMemAlloc;
extern u8 g_KeyValuesSystemInput[];
extern u8 g_VGuiInput[];
extern u8 g_InputThreadFlags;
extern void* g_pPendingCursor;

extern vgui::IMemAllocInput* CreateGlobalMemAlloc();
extern void CInputWin32_Destructor(vgui::CInputWin32Layout* self);
extern void operator_delete_sized(void* p, size_t sz);
extern void CInputWin32_RunFrameInternal(vgui::CInputWin32Layout* self);
extern void CInputWin32_UpdateMouseFocus(vgui::CInputWin32Layout* self, int x, int y);
extern void CInputWin32_UpdateFocusForPanel(vgui::CInputWin32Layout* self);
extern vgui::KeyValuesRaw* KeyValues_CtorInt(vgui::KeyValuesRaw* mem, const char* name, const char* key, int value);
extern vgui::KeyValuesRaw* KeyValues_CtorStr(vgui::KeyValuesRaw* mem, const char* name, const char* key, const char* value);
extern vgui::KeyValuesRaw* KeyValues_CtorTwoInts(vgui::KeyValuesRaw* mem, const char* name, const char* k1, int v1, const char* k2, int v2);
extern vgui::KeyValuesRaw* KeyValues_FindKey(vgui::KeyValuesRaw* kv, const char* name, bool bCreate);
extern void KeyValues_RemoveEverything(vgui::KeyValuesRaw* kv);
extern int InputContextList_AllocInternal(vgui::InputContextList* list);
extern void InputContextList_Unlink(vgui::InputContextList* list, int elem);
extern void* __cdecl memmove(void* dst, const void* src, size_t n);
extern void* __cdecl memset(void* dst, int val, size_t n);
__declspec(dllimport) int __stdcall GetCursorPos(vgui::Point2D* lpPoint);
}

// @decomp va=0x14051e070 symbol=CInputWin32_SetInputFlag08 status=cleaned name=CInputWin32::vfunc_14 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetInputFlag08(vgui::CInputWin32Layout* self, int value)
{
    self->m_nInputFlag08 = value;
}

// @decomp va=0x14051da00 symbol=CInputWin32_RunFrame status=cleaned name=CInputWin32::vfunc_5 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_RunFrame(vgui::CInputWin32Layout* self)
{
    CInputWin32_RunFrameInternal(self);
}

extern "C" bool CInputWin32_IsChildOfModalPanel(vgui::CInputWin32Layout* self, vgui::IVPanelInput* panel, bool checkModalSubTree);

// @decomp va=0x14051bad0 symbol=CInputWin32_ResetInputContextInternal status=cleaned name=CInputWin32::ResetInputContextInternal subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_ResetInputContextInternal(vgui::CInputWin32Layout* self, vgui::InputContext_t* pContext)
{
    (void)self;
    pContext->m_nExternallySetCursorY = -9999;
    pContext->m_pRootPanel = 0;
    pContext->m_pKeyFocus = 0;
    pContext->m_pOldKeyFocus = 0;
    pContext->m_pMouseFocus = 0;
    pContext->m_pMouseOver = 0;
    pContext->m_pMouseCapture = 0;
    pContext->m_pAppModal = 0;
    pContext->m_nCursorX = 0;
    pContext->m_nCursorY = 0;
    pContext->m_nPendingCursorX = 0;
    pContext->m_nPendingCursorY = 0;
    pContext->m_bPendingCursorPos = false;
    pContext->m_bModalSubTreeReceiveMessages = false;
    pContext->m_nExternallySetCursorX = -9999;
    memset(&pContext->m_MousePressed[0], 0, 0x4F4);
    pContext->m_nMouseCaptureStartCode = -1;
    pContext->m_UnhandledListeners.m_Size = 0;
    pContext->m_pModalSubTree = 0;
    pContext->m_pModalSubTreeUnhandled = 0;
    pContext->m_bRestrictMessagesToModalSubTree = false;
    pContext->m_bRestrictMouseToModalSubTree = false;
}

// @decomp va=0x14051d730 symbol=CInputWin32_SetMouseCapture status=cleaned name=CInputWin32::vfunc_2 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetMouseCapture(vgui::CInputWin32Layout* self, vgui::VPANEL panel)
{
    if (!CInputWin32_IsChildOfModalPanel(self, reinterpret_cast<vgui::IVPanelInput*>(panel), true))
        return;

    vgui::InputContext_t* pContext = vgui::GetCurrentInputContext(self);
    vgui::VPANEL oldCapture = pContext->m_pMouseCapture;
    pContext->m_nMouseCaptureStartCode = -1;

    if (oldCapture && panel != oldCapture)
    {
        vgui::KeyValuesRaw* kv = vgui::AllocNamedKeyValues(
            reinterpret_cast<vgui::IKeyValuesSystemInput*>(g_KeyValuesSystemInput),
            "MouseCaptureLost");
        reinterpret_cast<vgui::IVGuiInput*>(g_VGuiInput)->PostMessage(pContext->m_pMouseCapture, kv, 0, 0.0f);
    }

    if (!panel)
    {
        if (pContext->m_pMouseCapture)
            g_pSurfaceMat->EnableMouseCapture(pContext->m_pMouseCapture, false);
    }
    else
    {
        g_pSurfaceMat->EnableMouseCapture(panel, true);
    }

    pContext->m_pMouseCapture = panel;
}

extern "C" const byte InputVTable_1413994F0[];
extern "C" __declspec(align(16)) vgui::CInputWin32Layout g_Input_1641E58D0;

static_assert(offsetof(vgui::CInputWin32Layout, m_Contexts) == 0x948, "Input context list");
static_assert(offsetof(vgui::CInputWin32Layout, m_Index990) == 0x990, "Input state");

// @decomp va=0x14051b180 symbol=ConstructInputWin32 status=cleaned name=CInputWin32::CInputWin32 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::CInputWin32Layout* ConstructInputWin32()
{
    auto* self = &g_Input_1641E58D0;
    self->vftable = InputVTable_1413994F0;
    auto* context = vgui::GetDefaultInputContext(self);
    auto& listeners = context->m_UnhandledListeners;
    listeners.m_pElements = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(&listeners.m_nAllocationCount), _mm_setzero_si128());
    listeners.m_Size = 0;
    memset(context->m_KeyRepeater.m_bAliasDown, 0, sizeof(context->m_KeyRepeater.m_bAliasDown));
    context->m_KeyRepeater.m_bHaveKeyDown = false;
    self->m_Contexts.m_pMemory = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(self->m_Contexts.m_pad08), _mm_setzero_si128());
    self->m_Contexts.m_Head = -1;
    self->m_Contexts.m_Tail = -1;
    self->m_Contexts.m_FirstFree = -1;
    self->m_Contexts.m_ElementCount = 0;
    self->m_State970 = 0;
    self->m_Index974 = -1;
    self->m_State978 = 0;
    self->m_hIMEWindow = nullptr;
    self->m_pIMECandidateList = nullptr;
    self->m_Index990 = -1;
    CInputWin32_ResetInputContextInternal(nullptr, context);
    self->m_hContext = -1;

    // Each key record starts with the normal and shifted characters, then its name.
    auto& keys = self->m_KeyNames;
    keys[1] = "0)KEY_0";
    keys[2] = "1!KEY_1";
    keys[3] = "2@KEY_2";
    keys[4] = "3#KEY_3";
    keys[5] = "4$KEY_4";
    keys[6] = "5%KEY_5";
    keys[7] = "6^KEY_6";
    keys[8] = "7&KEY_7";
    keys[9] = "8*KEY_8";
    keys[10] = "9(KEY_9";
    keys[11] = "aAKEY_A";
    keys[12] = "bBKEY_B";
    keys[13] = "cCKEY_C";
    keys[14] = "dDKEY_D";
    keys[15] = "eEKEY_E";
    keys[16] = "fFKEY_F";
    keys[17] = "gGKEY_G";
    keys[18] = "hHKEY_H";
    keys[19] = "iIKEY_I";
    keys[20] = "jJKEY_J";
    keys[21] = "kKKEY_K";
    keys[22] = "lLKEY_L, L";
    keys[23] = "mMKEY_M";
    keys[24] = "nNKEY_N";
    keys[25] = "oOKEY_O";
    keys[26] = "pPKEY_P";
    keys[27] = "qQKEY_Q";
    keys[28] = "rRKEY_R";
    keys[29] = "sSKEY_S";
    keys[30] = "tTKEY_T";
    keys[31] = "uUKEY_U";
    keys[32] = "vVKEY_V";
    keys[33] = "wWKEY_W";
    keys[34] = "xXKEY_X";
    keys[35] = "yYKEY_Y";
    keys[36] = "zZKEY_Z";
    keys[37] = "0\0KEY_PAD_0";
    keys[38] = "1\0KEY_PAD_1";
    keys[39] = "2\0KEY_PAD_2";
    keys[40] = "3\0KEY_PAD_3";
    keys[41] = "4\0KEY_PAD_4";
    keys[42] = "5\0KEY_PAD_5";
    keys[43] = "6\0KEY_PAD_6";
    keys[44] = "7\0KEY_PAD_7";
    keys[45] = "8\0KEY_PAD_8";
    keys[46] = "9\0KEY_PAD_9";
    keys[47] = "//KEY_PAD_DIVIDE";
    keys[48] = "**KEY_PAD_MULTIPLY";
    keys[49] = "--KEY_PAD_MINUS";
    keys[50] = "++KEY_PAD_PLUS";
    keys[51] = "\0\0KEY_PAD_ENTER";
    keys[52] = ".\0KEY_PAD_DECIMAL, L";
    keys[53] = "[{KEY_LBRACKET";
    keys[54] = "]}KEY_RBRACKET";
    keys[55] = ";:KEY_SEMICOLON";
    keys[56] = "'\"KEY_APOSTROPHE";
    keys[57] = "`~KEY_BACKQUOTE";
    keys[58] = ",<KEY_COMMA";
    keys[59] = ".>KEY_PERIOD";
    keys[60] = "/?KEY_SLASH";
    keys[61] = "\\|KEY_BACKSLASH";
    keys[62] = "-_KEY_MINUS";
    keys[63] = "=+KEY_EQUAL, L";
    keys[64] = "\0\0KEY_ENTER";
    keys[65] = "  KEY_SPACE";
    keys[66] = "\0\0KEY_BACKSPACE";
    keys[67] = "\0\0KEY_TAB";
    keys[68] = "\0\0KEY_CAPSLOCK";
    keys[69] = "\0\0KEY_NUMLOCK";
    keys[70] = "\0\0KEY_ESCAPE";
    keys[71] = "\0\0KEY_SCROLLLOCK";
    keys[72] = "\0\0KEY_INSERT";
    keys[73] = "\0\0KEY_DELETE";
    keys[74] = "\0\0KEY_HOME";
    keys[75] = "\0\0KEY_END";
    keys[76] = "\0\0KEY_PAGEUP";
    keys[77] = "\0\0KEY_PAGEDOWN";
    keys[78] = "\0\0KEY_BREAK";
    keys[79] = "\0\0KEY_LSHIFT";
    keys[80] = "\0\0KEY_RSHIFT";
    keys[81] = "\0\0KEY_LALT";
    keys[82] = "\0\0KEY_RALT";
    keys[83] = "\0\0KEY_LCONTROL, L";
    keys[84] = "\0\0KEY_RCONTROL, L";
    keys[85] = "\0\0KEY_LWIN";
    keys[86] = "\0\0KEY_RWIN";
    keys[87] = "\0\0KEY_APP";
    keys[88] = "\0\0KEY_UP";
    keys[89] = "\0\0KEY_LEFT";
    keys[90] = "\0\0KEY_DOWN";
    keys[91] = "\0\0KEY_RIGHT";
    keys[92] = "\0\0KEY_F1";
    keys[93] = "\0\0KEY_F2";
    keys[94] = "\0\0KEY_F3";
    keys[95] = "\0\0KEY_F4";
    keys[96] = "\0\0KEY_F5";
    keys[97] = "\0\0KEY_F6";
    keys[98] = "\0\0KEY_F7";
    keys[99] = "\0\0KEY_F8";
    keys[100] = "\0\0KEY_F9";
    keys[101] = "\0\0KEY_F10";
    keys[102] = "\0\0KEY_F11";
    keys[103] = "\0\0KEY_F12";
    return self;
}
