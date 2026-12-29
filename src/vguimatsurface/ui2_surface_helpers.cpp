// Source Engine vguimatsurface: CSurfaceDragDropTarget::QueryInterface and CWin32Surface::vfunc_34 (DrawNullTerminatedText) implementations.
#include "tier0/platform.h"
#include <wchar.h>

namespace
{
struct InterfaceId
{
    u64 first;
    u64 second;
};
extern "C" const InterfaceId IID_IDropTarget;

struct Surface
{
    struct Methods
    {
        void* reserved[30];
        void (*DrawText)(Surface*, const wchar_t*, size_t);
    }* methods;
};
}

// @decomp va=0x1405130f0 symbol=QueryDropTarget_1405130F0 status=cleaned name=CSurfaceDragDropTarget::QueryInterface subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int QueryDropTarget_1405130F0(void* self, const volatile InterfaceId& iid, void** out)
{
    if (iid.first != IID_IDropTarget.first || iid.second != IID_IDropTarget.second)
        return 0x80004002;
    *out = self;
    return 0;
}

// @decomp va=0x140515ae0 symbol=DrawNullTerminatedText_140515AE0 status=cleaned name=CWin32Surface::vfunc_34 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawNullTerminatedText_140515AE0(Surface* surface, int, const wchar_t* text)
{
    surface->methods->DrawText(surface, text, wcslen(text));
}
