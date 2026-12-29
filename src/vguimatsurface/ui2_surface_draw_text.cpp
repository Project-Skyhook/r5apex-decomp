// Source Engine vguimatsurface: CWin32Surface::vfunc_30 (DrawSurfaceText) implementation.
#include "tier0/platform.h"


namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[35];
        void (*DrawCharacter)(Surface*, wchar_t);
    }* methods;
};
}

// @decomp va=0x140515a70 symbol=DrawSurfaceText_140515A70 status=cleaned name=CWin32Surface::vfunc_30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawSurfaceText_140515A70(Surface* surface, const wchar_t* text, intp length)
{
    if (text)
    {
        if (length >= 1)
            for (intp index = 0; index < length; ++index)
                surface->methods->DrawCharacter(surface, text[index]);
    }
}
