// @decomp-flags /fp:precise
// W14 VGUI2 CWin32Surface helper compiled with precise IEEE-754 float comparison semantics.

#include <stdint.h>

struct CWin32SurfaceFP
{
    void** vtable;
    void OnModeChanged()
    {
        typedef void (*Fn)(CWin32SurfaceFP*);
        (*(Fn*)((uint8_t*)vtable + 0x118))(this);
    }
};

// @decomp va=0x140515ce0 symbol=CWin32Surface_vfunc_36_fp status=matched name=CWin32Surface::vfunc_36 subsys=vgui_and_input
extern "C" void CWin32Surface_vfunc_36_fp(CWin32SurfaceFP* self, int a, float alpha)
{
    (void)a;
    if (alpha == 1.0f)
        self->OnModeChanged();
}
