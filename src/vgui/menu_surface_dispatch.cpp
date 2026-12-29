// @decomp-flags /d2SSAOptimizer-
// VGUI Menu, CWin32Surface, ImageBorder, and CTextureDictionary virtual dispatch forwarders
#include "tier0/platform.h"

namespace
{
template<class... Args>
struct Interface
{
    using Method = u64 (*)(void*, Args...);
    Method* methods;
};
}

// @decomp va=0x140515d50 symbol=Forward_140515D50 status=cleaned name=CWin32Surface::vfunc_42 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_140515D50(Interface<u64, u64, u64, int, int>* self, u64 a, u64 b, u64 c, int w)
{
    return self->methods[0x498 / 8](self, a, b, c, w, 0);
}

// @decomp va=0x14051a3a0 symbol=Forward_14051A3A0 status=cleaned name=ImageBorder::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14051A3A0(Interface<u64, u64, u64, int, int, int, int>* self, u64 a, u64 b, u64 c, int w)
{
    return self->methods[8 / 8](self, a, b, c, w, -1, 0, 0);
}

// @decomp va=0x140539e90 symbol=Forward_140539E90 status=cleaned name=CTextureDictionary::vfunc_10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_140539E90(Interface<u64, u64, u64, int, int, int>* self, u64 a, u64 b, u64 c, int w)
{
    return self->methods[0x58 / 8](self, a, b, c, w, 0, 2);
}

// @decomp va=0x140539f30 symbol=Forward_140539F30 status=cleaned name=CTextureDictionary::vfunc_13 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_140539F30(Interface<u64, u64, u64, u64, int, int, int>* self, u64 a, u64 b, u64 c, u64 d, int w, int h)
{
    return self->methods[0x70 / 8](self, a, b, c, d, w, h, 0);
}

// @decomp va=0x14050d070 symbol=Forward_14050D070 status=cleaned name=vgui::Menu::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14050D070(Interface<u64, u64, u64, u64, u64>* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->methods[0x7b8 / 8](self, a, a, b, c, d);
}

// @decomp va=0x14050d1e0 symbol=Forward_14050D1E0 status=cleaned name=vgui::Menu::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14050D1E0(Interface<u64, u64, u64, u64, u64>* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->methods[0x7a8 / 8](self, a, a, b, c, d);
}

// @decomp va=0x14050d3d0 symbol=Forward_14050D3D0 status=cleaned name=vgui::Menu::vfunc_250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14050D3D0(Interface<u64, u64, u64, u64, u64>* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->methods[0x7f0 / 8](self, a, a, b, c, d);
}

// @decomp va=0x14050d540 symbol=Forward_14050D540 status=cleaned name=vgui::Menu::vfunc_249 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14050D540(Interface<u64, u64, u64, u64, u64>* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->methods[0x7e0 / 8](self, a, a, b, c, d);
}

// @decomp va=0x14050d730 symbol=Forward_14050D730 status=cleaned name=vgui::Menu::vfunc_257 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14050D730(Interface<u64, u64, u64, u64, u64, u64>* self, u64 a, u64 b, u64 c, u64 d, u64 e)
{
    return self->methods[0x828 / 8](self, a, a, b, c, d, e);
}

// @decomp va=0x14050d8d0 symbol=Forward_14050D8D0 status=cleaned name=vgui::Menu::vfunc_256 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14050D8D0(Interface<u64, u64, u64, u64, u64, u64>* self, u64 a, u64 b, u64 c, u64 d, u64 e)
{
    return self->methods[0x818 / 8](self, a, a, b, c, d, e);
}

// @decomp va=0x14050d910 symbol=Forward_14050D910 status=cleaned name=vgui::Menu::vfunc_255 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Forward_14050D910(Interface<u64, u64, u64, u64, u64>* self, u64 a, u64 b, u64 c, u64 d)
{
    return self->methods[0x808 / 8](self, a, a, b, c, d);
}
