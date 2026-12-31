#pragma once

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

static_assert(sizeof(InputContext_t) == 0x5e0, "Input context stride");
}
