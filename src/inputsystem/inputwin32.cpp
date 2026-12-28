#include "tier0/platform.h"

namespace vgui
{

typedef u64 VPANEL;
typedef s32 HInputContext;

enum
{
    MOUSE_FIRST = 107,
    MOUSE_COUNT = 7,
};

struct IMELanguageEntry
{
    u16 m_nLanguageID;
    u8 m_pad02[0x0E];
    const wchar_t* m_pwszName;         // 0x10
    bool m_bInvertComposition;         // 0x18
    u8 m_pad19[0x07];
};

struct ConVarInput
{
    u8 m_pad[0x6C];
    int m_nValue;
};

class IIMEController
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
    virtual int GetIMEPos() = 0;                                               // 0x58
    virtual void pad_12() = 0;
    virtual int GetIMECompositionLen() = 0;                                    // 0x68
    virtual int GetIMECandidateListCount() = 0;                                // 0x70
    virtual int GetIMECandidateListPageStart() = 0;                            // 0x78
};

struct InputContext_t
{
    u8 m_pad000[0x007];
    bool m_MousePressed[MOUSE_COUNT];       // 0x007
    bool m_MouseDoublePressed[MOUSE_COUNT]; // 0x00E
    bool m_MouseDown[MOUSE_COUNT];          // 0x015
    bool m_MouseReleased[MOUSE_COUNT];      // 0x01C
    u8 m_pad023;                            // 0x023
    bool m_KeyPressed[0x4DC];               // 0x024
    VPANEL m_pKeyFocus;                     // 0x500
    u8 m_pad508[0x058];
    VPANEL m_pCurrentKeyFocus;              // 0x560
    u8 m_pad568[0x078];
};                                          // sizeof == 0x5E0

struct CInputWin32Layout
{
    void* vftable;
    u8 m_pad008[0x360];
    u8 m_DefaultContextBase[0x5D8];    // 0x368..0x940 (InputContext_t)
    HInputContext m_hContext;          // 0x940
    u32 m_pad944;
    InputContext_t* m_Contexts;        // 0x948
    u8 m_pad950[0x30];
    void* m_hIMEWindow;                // 0x980
};

FORCEINLINE InputContext_t* GetDefaultInputContext(CInputWin32Layout* self)
{
    return reinterpret_cast<InputContext_t*>(self->m_DefaultContextBase);
}

} // namespace vgui

extern "C"
{
extern vgui::IMELanguageEntry g_IMELanguageList[];
extern const wchar_t g_wszDefaultIMEName[];
extern vgui::ConVarInput* g_pConVarIME;
extern vgui::IIMEController* g_pIMEController;

extern void CInputWin32_OnChangeIMEByLangID(u16 langId);
extern void CInputWin32_ResetInputContextInternal(vgui::CInputWin32Layout* self, vgui::InputContext_t* pContext);
extern wchar_t* __cdecl wcsncpy(wchar_t* dst, const wchar_t* src, size_t count);

__declspec(dllimport) void* __stdcall ActivateKeyboardLayout(void* hkl, u32 flags);
__declspec(dllimport) void* __stdcall GetKeyboardLayout(u32 idThread);
}

// @decomp va=0x140520160 symbol=CInputWin32_GetEnglishIMEHandle status=cleaned name=CInputWin32::GetEnglishIMEHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 CInputWin32_GetEnglishIMEHandle(vgui::CInputWin32Layout* self)
{
    (void)self;
    return 0x04090409;
}

// @decomp va=0x14051be60 symbol=CInputWin32_ActivateInputContext status=cleaned name=CInputWin32::ActivateInputContext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_ActivateInputContext(vgui::CInputWin32Layout* self, vgui::HInputContext context)
{
    self->m_hContext = context;
}

// @decomp va=0x14051fe10 symbol=CInputWin32_SetIMEWindow status=cleaned name=CInputWin32::SetIMEWindow subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetIMEWindow(vgui::CInputWin32Layout* self, void* hwnd)
{
    self->m_hIMEWindow = hwnd;
}

// @decomp va=0x14051fe20 symbol=CInputWin32_GetIMEWindow status=cleaned name=CInputWin32::GetIMEWindow subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CInputWin32_GetIMEWindow(vgui::CInputWin32Layout* self)
{
    return self->m_hIMEWindow;
}

// @decomp va=0x140520170 symbol=CInputWin32_OnChangeIMEByHandle status=cleaned name=CInputWin32::OnChangeIMEByHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_OnChangeIMEByHandle(vgui::CInputWin32Layout* self, int handleValue)
{
    (void)self;
    void* hkl = (void*)(intp)handleValue;
    ActivateKeyboardLayout(hkl, 0);
    CInputWin32_OnChangeIMEByLangID((u16)(intp)hkl);
}

// @decomp va=0x1405212d0 symbol=CInputWin32_GetIMEPos status=cleaned name=CInputWin32::vfunc_49 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CInputWin32_GetIMEPos(vgui::CInputWin32Layout* self)
{
    (void)self;
    if (g_pConVarIME->m_nValue && g_pIMEController)
        return g_pIMEController->GetIMEPos();
    return 0;
}

// @decomp va=0x1405213a0 symbol=CInputWin32_GetIMECompositionLen status=cleaned name=CInputWin32::vfunc_51 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CInputWin32_GetIMECompositionLen(vgui::CInputWin32Layout* self)
{
    (void)self;
    if (g_pConVarIME->m_nValue && g_pIMEController)
        return g_pIMEController->GetIMECompositionLen();
    return 0;
}

// @decomp va=0x1405213d0 symbol=CInputWin32_GetIMECandidateListPageStart status=cleaned name=CInputWin32::vfunc_52 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CInputWin32_GetIMECandidateListPageStart(vgui::CInputWin32Layout* self)
{
    (void)self;
    if (g_pConVarIME->m_nValue && g_pIMEController)
        return g_pIMEController->GetIMECandidateListPageStart();
    return 0;
}

// @decomp va=0x140521400 symbol=CInputWin32_GetIMECandidateListCount status=cleaned name=CInputWin32::vfunc_53 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CInputWin32_GetIMECandidateListCount(vgui::CInputWin32Layout* self)
{
    (void)self;
    if (g_pConVarIME->m_nValue && g_pIMEController)
        return g_pIMEController->GetIMECandidateListCount();
    return 0;
}

// @decomp va=0x14051bb80 symbol=CInputWin32_ResetInputContext status=cleaned name=CInputWin32::ResetInputContext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_ResetInputContext(vgui::CInputWin32Layout* self, vgui::HInputContext context)
{
    if (context == -1)
        CInputWin32_ResetInputContextInternal(self, vgui::GetDefaultInputContext(self));
    else
        CInputWin32_ResetInputContextInternal(self, &self->m_Contexts[context]);
}

// @decomp va=0x140521ca0 symbol=CInputWin32_GetCurrentKeyFocus status=cleaned name=CInputWin32::GetCurrentKeyFocus subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPANEL CInputWin32_GetCurrentKeyFocus(vgui::CInputWin32Layout* self)
{
    vgui::InputContext_t* ctx = (self->m_hContext == -1)
        ? vgui::GetDefaultInputContext(self)
        : &self->m_Contexts[self->m_hContext];
    if (!ctx)
        return 0;
    return ctx->m_pCurrentKeyFocus;
}

// @decomp va=0x1405201a0 symbol=CInputWin32_GetIMELanguageName status=cleaned name=CInputWin32::GetIMELanguageName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_GetIMELanguageName(vgui::CInputWin32Layout* self, wchar_t* buf, int unicodeBufferSizeInBytes)
{
    (void)self;
    u16 langId = (u16)(uintptr_t)GetKeyboardLayout(0);
    const wchar_t* name = g_wszDefaultIMEName;
    for (u32 i = 0; i < 168; i++)
    {
        if (g_IMELanguageList[i].m_nLanguageID == langId)
        {
            name = g_IMELanguageList[i].m_pwszName;
            break;
        }
    }
    size_t maxChars = (size_t)(intp)unicodeBufferSizeInBytes >> 1;
    wcsncpy(buf, name, maxChars - 1);
    buf[maxChars - 1] = 0;
}
