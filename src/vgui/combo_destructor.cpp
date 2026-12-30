#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Combo4a4cd0 {
    void** vtable;
    u8 pad_08[0x60];
    void* m_pPanel;     // 0x68
    u8 pad_70[0x288];
    void* m_pSub;       // 0x2f8
    u8 pad_300[0x90];
    void* m_pFocus;     // 0x390
};
extern "C" {
    void BaseDtor_14049e930(void* p);
    extern void* g_pVGui_14d40b3b8;
    extern u8 g_vtable_141377ae8[];
}
}

// @decomp va=0x1404a4cd0 symbol=Combo_dtor_4a4cd0 status=cleaned name=Combo_dtor_4a4cd0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Combo_dtor_4a4cd0(Combo4a4cd0* self)
{
    self->vtable = (void**)g_vtable_141377ae8;

    typedef void* (*FnGet)(void*);
    typedef void (*FnVoid)(void*);
    typedef void (*FnArg)(void*, void*);
    typedef void (*FnDel)(void*, s32);

    auto* gui = g_pVGui_14d40b3b8;
    void* panel = self->m_pPanel;
    if (((FnGet)(*(void***)gui)[0xa8 / 8])(gui) == panel) {
        ((FnVoid)(*(void***)g_pVGui_14d40b3b8)[0xb8 / 8])(g_pVGui_14d40b3b8);
        if (self->m_pFocus) {
            ((FnArg)(*(void***)g_pVGui_14d40b3b8)[0xb0 / 8])(g_pVGui_14d40b3b8, self->m_pFocus);
            self->m_pFocus = nullptr;
        }
    }
    if (self->m_pSub) {
        ((FnDel)(*(void***)self->m_pSub)[0x30 / 8])(self->m_pSub, 1);
    }
    BaseDtor_14049e930(self);
}
