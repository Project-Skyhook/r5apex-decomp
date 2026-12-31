// @decomp-ltcg
#include "inputsystem/input_context.h"
#include <cstring>
#include <intrin.h>

// @decomp va=0x14051bad0 symbol=ResetInputContext_14051BAD0 linkage=internal status=cleaned name=CInputWin32::ResetInputContextInternal subsys=vgui_and_input
static DECOMP_NOINLINE void ResetInputContext_14051BAD0(vgui::CInputWin32Layout* self, vgui::InputContext_t* pContext)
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
    std::memset(&pContext->m_MousePressed[0], 0, 0x4F4);
    pContext->m_nMouseCaptureStartCode = -1;
    pContext->m_UnhandledListeners.m_Size = 0;
    pContext->m_pModalSubTree = 0;
    pContext->m_pModalSubTreeUnhandled = 0;
    pContext->m_bRestrictMessagesToModalSubTree = false;
    pContext->m_bRestrictMouseToModalSubTree = false;
}

// @decomp va=0x14051bdc0 symbol=InputWin32_AssociatePanel_14051BDC0 status=cleaned name=CInputWin32::AssociatePanelWithInputContext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InputWin32_AssociatePanel_14051BDC0(vgui::CInputWin32Layout* self, vgui::HInputContext context, vgui::VPANEL panel)
{
    auto* slot = vgui::GetInputContext(self, context);
    if (slot->m_pRootPanel != panel)
    {
        ResetInputContext_14051BAD0(self, vgui::GetInputContext(self, context));
        vgui::GetInputContext(self, context)->m_pRootPanel = panel;
    }
}

// @decomp va=0x14051bb80 symbol=CInputWin32_ResetInputContext status=cleaned name=CInputWin32::ResetInputContext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_ResetInputContext(vgui::CInputWin32Layout* self, vgui::HInputContext context)
{
    if (context == -1)
        ResetInputContext_14051BAD0(self, vgui::GetDefaultInputContext(self));
    else
        ResetInputContext_14051BAD0(self, &self->m_Contexts.m_pMemory[context]);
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
    ResetInputContext_14051BAD0(nullptr, context);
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
