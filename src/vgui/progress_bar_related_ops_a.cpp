#include "tier0/platform.h"

namespace vgui
{
struct ProgressBarScheme
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void* GetBorder(const char* name) = 0;
};

struct ProgressColor
{
    ProgressColor() {}
    u32 rgba;
};

struct ContinuousProgressBar
{
    virtual void Reserved0() = 0; virtual void Reserved1() = 0; virtual void Reserved2() = 0;
    virtual void Reserved3() = 0; virtual void Reserved4() = 0; virtual void Reserved5() = 0;
    virtual void Reserved6() = 0; virtual void Reserved7() = 0; virtual void Reserved8() = 0;
    virtual void Reserved9() = 0; virtual void Reserved10() = 0; virtual void Reserved11() = 0;
    virtual void Reserved12() = 0; virtual void Reserved13() = 0; virtual void Reserved14() = 0;
    virtual void Reserved15() = 0; virtual void Reserved16() = 0; virtual void Reserved17() = 0;
    virtual void Reserved18() = 0; virtual void Reserved19() = 0; virtual void Reserved20() = 0;
    virtual void Reserved21() = 0; virtual void Reserved22() = 0; virtual void Reserved23() = 0;
    virtual void Reserved24() = 0; virtual void Reserved25() = 0; virtual void Reserved26() = 0;
    virtual void Reserved27() = 0; virtual void Reserved28() = 0; virtual void Reserved29() = 0;
    virtual void Reserved30() = 0; virtual void Reserved31() = 0; virtual void Reserved32() = 0;
    virtual void Reserved33() = 0; virtual void Reserved34() = 0; virtual void Reserved35() = 0;
    virtual void Reserved36() = 0; virtual void Reserved37() = 0; virtual void Reserved38() = 0;
    virtual void Reserved39() = 0; virtual void Reserved40() = 0; virtual void Reserved41() = 0;
    virtual void Reserved42() = 0; virtual void Reserved43() = 0; virtual void Reserved44() = 0;
    virtual void Reserved45() = 0; virtual void Reserved46() = 0; virtual void Reserved47() = 0;
    virtual void Reserved48() = 0; virtual void Reserved49() = 0; virtual void Reserved50() = 0;
    virtual void Reserved51() = 0; virtual void Reserved52() = 0; virtual void Reserved53() = 0;
    virtual void Reserved54() = 0; virtual void Reserved55() = 0; virtual void Reserved56() = 0;
    virtual void Reserved57() = 0; virtual void Reserved58() = 0; virtual void Reserved59() = 0;
    virtual void Reserved60() = 0; virtual void Reserved61() = 0; virtual void Reserved62() = 0;
    virtual void Reserved63() = 0; virtual void Reserved64() = 0; virtual void Reserved65() = 0;
    virtual void SetBgColor(ProgressColor) = 0;
    virtual void SetFgColor(ProgressColor) = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0; virtual void Reserved70() = 0; virtual void Reserved71() = 0;
    virtual void Reserved72() = 0; virtual void Reserved73() = 0;
    virtual void SetBorder(void*) = 0;
    virtual void Reserved75() = 0; virtual void Reserved76() = 0; virtual void Reserved77() = 0;
    virtual void Reserved78() = 0; virtual void Reserved79() = 0; virtual void Reserved80() = 0;
    virtual void Reserved81() = 0; virtual void Reserved82() = 0; virtual void Reserved83() = 0;
    virtual void Reserved84() = 0; virtual void Reserved85() = 0; virtual void Reserved86() = 0;
    virtual void Reserved87() = 0; virtual void Reserved88() = 0; virtual void Reserved89() = 0;
    virtual void Reserved90() = 0; virtual void Reserved91() = 0; virtual void Reserved92() = 0;
    virtual ProgressColor GetSchemeColor(const char*, ProgressBarScheme*) = 0;
};
}

using namespace vgui;
extern "C" void Panel_ApplySchemeSettings(ContinuousProgressBar*, ProgressBarScheme*);

// @decomp va=0x1404d8160 symbol=ContinuousProgressBar_ApplySchemeSettings status=cleaned name=vgui::ContinuousProgressBar::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ContinuousProgressBar_ApplySchemeSettings(ContinuousProgressBar* self, ProgressBarScheme* scheme)
{
    Panel_ApplySchemeSettings(self, scheme);
    self->SetFgColor(self->GetSchemeColor("ProgressBar.FgColor", scheme));
    self->SetBgColor(self->GetSchemeColor("ProgressBar.BgColor", scheme));
    self->SetBorder(scheme->GetBorder("ButtonDepressedBorder"));
}
