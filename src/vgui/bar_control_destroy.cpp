// VGUI AnalogBar and ProgressBar destruction helpers
#include "tier1/utl_buffer_purge.h"

namespace BarControls
{
using namespace BufferCleanup;
struct Bar
{
    const char* table;
    byte panel[0x290];
    void* text;
};
extern const char AnalogTable_14136BF58[];
extern const char ProgressTable_141384738[];
extern void PanelDestructor_1404C3050(void*);
extern void SizedDelete_14117FCF0(void*, size_t);

static FORCEINLINE void* Destroy(Bar* self, unsigned flags, const char* table, size_t size)
{
    self->table = table;
    void* text = self->text;
    auto alloc = g_pMemAlloc;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    alloc->Free(text);
    PanelDestructor_1404C3050(self);
    if (flags & 1)
        SizedDelete_14117FCF0(self, size);
    return self;
}
}
using namespace BarControls;

// @decomp va=0x1404831d0 symbol=AnalogBar_Delete_1404831D0 status=cleaned name=vgui::AnalogBar::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* AnalogBar_Delete_1404831D0(Bar* self, unsigned flags)
{
    return Destroy(self, flags, AnalogTable_14136BF58, 0x2a8);
}

// @decomp va=0x140483b00 symbol=ContinuousAnalogBar_Delete_140483B00 status=cleaned name=vgui::ContinuousAnalogBar::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ContinuousAnalogBar_Delete_140483B00(Bar* self, unsigned flags)
{
    return Destroy(self, flags, AnalogTable_14136BF58, 0x2b0);
}

// @decomp va=0x1404d7e60 symbol=ProgressBar_Delete_1404D7E60 status=cleaned name=vgui::ProgressBar::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ProgressBar_Delete_1404D7E60(Bar* self, unsigned flags)
{
    return Destroy(self, flags, ProgressTable_141384738, 0x2a0);
}

// @decomp va=0x1404d8500 symbol=ContinuousProgressBar_Delete_1404D8500 status=cleaned name=vgui::ContinuousProgressBar::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ContinuousProgressBar_Delete_1404D8500(Bar* self, unsigned flags)
{
    return Destroy(self, flags, ProgressTable_141384738, 0x2a8);
}
