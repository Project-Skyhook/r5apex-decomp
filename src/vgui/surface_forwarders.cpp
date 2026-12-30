#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Control
{
    const void* const* methods;

    template<class Result, class... Args>
    FORCEINLINE Result Invoke(size_t slot, Args... args)
    {
        using Method = Result (*)(Control*, Args...);
        return reinterpret_cast<Method>(methods[slot])(this, args...);
    }
};

struct SurfaceState
{
    byte reserved[0x40];
    Control* target;
};

struct Surface
{
    byte reserved[0x58];
    SurfaceState* state;
};

struct PanelFlags
{
    byte reserved[0x320];
    unsigned short : 7;
    unsigned short highBit : 1;
};
}

extern "C" Control* g_pSurface_14d40b3b0;

// @decomp va=0x1404a60d0 symbol=Panel_Forward303 status=cleaned name=shared_vfunc_4a60d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_Forward303(Control* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->Invoke<u64>(303, a, b, c, d);
}

// @decomp va=0x140515190 symbol=Win32Surface_Forward9 status=cleaned name=CWin32Surface::vfunc_178 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Win32Surface_Forward9(Surface* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->state->target->Invoke<u64>(9, a, b, c, d);
}

// @decomp va=0x1404a8bd0 symbol=Image_DrawSetColor status=cleaned name=vgui::Image::DrawSetColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawSetColor(void*, int red, int green, int blue, int alpha)
{
    g_pSurface_14d40b3b0->Invoke<void>(14, red, green, blue, alpha);
}

// @decomp va=0x140519260 symbol=Win32Surface_SupportsMode status=cleaned name=CWin32Surface::vfunc_20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Win32Surface_SupportsMode(void*, int mode)
{
    if (mode != 1)
        return false;
    _ReadWriteBarrier();
    return true;
}

// @decomp va=0x140497fb0 symbol=Panel_HasHighBit status=cleaned name=shared_vfunc_497fb0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_HasHighBit(const PanelFlags* self)
{
    return self->highBit;
}

namespace
{
struct SchemeGroups
{
    byte pad00[0x68];
    void* groups;
    void* children;
};
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
}

// @decomp va=0x140527810 symbol=CScheme_GetButtonChildGroup status=cleaned name=CScheme::GetButtonChildGroup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CScheme_GetButtonChildGroup(SchemeGroups* self, const char* name)
{
    if (!self->groups)
        return nullptr;
    return FindKey_1404744E0(self->children, name, false);
}
