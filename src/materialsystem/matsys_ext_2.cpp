// Source Engine materialsystem: RenderDispatch::SetTexture, RenderDispatch::SetMode, RenderDispatch::DispatchSlot44, and 3 more helpers.
#include "tier0/platform.h"

struct RenderDispatch
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void SetTexture(void*, u16) = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void SetMode(int) = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Slot44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;
    virtual void Reserved52() = 0;
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;
    virtual void Reserved55() = 0;
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;
    virtual void Reserved60() = 0;
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;
    virtual void Reserved75() = 0;
    virtual void Reserved76() = 0;
    virtual void Reserved77() = 0;
    virtual void Reserved78() = 0;
    virtual void Reserved79() = 0;
    virtual void Reserved80() = 0;
    virtual void Reserved81() = 0;
    virtual void Reserved82() = 0;
    virtual void Reserved83() = 0;
    virtual void Reserved84() = 0;
    virtual void Reserved85() = 0;
    virtual void Reserved86() = 0;
    virtual void Reserved87() = 0;
    virtual void Reserved88() = 0;
    virtual void Reserved89() = 0;
    virtual void Reserved90() = 0;
    virtual void Reserved91() = 0;
    virtual void Reserved92() = 0;
    virtual void Reserved93() = 0;
    virtual void Reserved94() = 0;
    virtual void Reserved95() = 0;
    virtual void Reserved96() = 0;
    virtual void Reserved97() = 0;
    virtual void Reserved98() = 0;
    virtual void Reserved99() = 0;
    virtual void Reserved100() = 0;
    virtual void Reserved101() = 0;
    virtual void Reserved102() = 0;
    virtual void Reserved103() = 0;
    virtual void Reserved104() = 0;
    virtual void Reserved105() = 0;
    virtual void Reserved106() = 0;
    virtual void Reserved107() = 0;
    virtual void Reserved108() = 0;
    virtual void Reserved109() = 0;
    virtual void Reserved110() = 0;
    virtual void Reserved111() = 0;
    virtual void Reserved112() = 0;
    virtual void Reserved113() = 0;
    virtual void Reserved114() = 0;
    virtual void Reserved115() = 0;
    virtual void Reserved116() = 0;
    virtual void Reserved117() = 0;
    virtual void Reserved118() = 0;
    virtual void Reserved119() = 0;
    virtual void Reserved120() = 0;
    virtual void Reserved121() = 0;
    virtual void Reserved122() = 0;
    virtual void Reserved123() = 0;
    virtual void Reserved124() = 0;
    virtual void Reserved125() = 0;
    virtual void Reserved126() = 0;
    virtual void Reserved127() = 0;
    virtual void Reserved128() = 0;
    virtual void Reserved129() = 0;
    virtual void Reserved130() = 0;
    virtual void Reserved131() = 0;
    virtual void Reserved132() = 0;
    virtual void Reserved133() = 0;
    virtual void Reserved134() = 0;
    virtual void Reserved135() = 0;
    virtual void Reserved136() = 0;
    virtual void Reserved137() = 0;
    virtual void Reserved138() = 0;
    virtual void Reserved139() = 0;
    virtual void Reserved140() = 0;
    virtual void Reserved141() = 0;
    virtual void Reserved142() = 0;
    virtual void Reserved143() = 0;
    virtual void Reserved144() = 0;
    virtual void Reserved145() = 0;
    virtual void Reserved146() = 0;
    virtual void Slot147(u32) = 0;
    virtual void Reserved148() = 0;
    virtual void Reserved149() = 0;
    virtual void Reserved150() = 0;
    virtual void Slot151() = 0;
    virtual void Reserved152() = 0;
    virtual void Reserved153() = 0;
    virtual void Slot154(bool) = 0;
};

// @decomp va=0x1403cc3b0 symbol=??_9RenderDispatch@@$BBA@AA status=cleaned name=RenderDispatch::SetTexture subsys=rendering
auto g_SetTextureDispatch = &RenderDispatch::SetTexture;

// @decomp va=0x1403cc230 symbol=??_9RenderDispatch@@$BFI@AA status=cleaned name=RenderDispatch::SetMode subsys=rendering
auto g_SetModeDispatch = &RenderDispatch::SetMode;

// @decomp va=0x1403cc244 symbol=??_9RenderDispatch@@$BBGA@AA status=cleaned name=RenderDispatch::DispatchSlot44 subsys=rendering
auto g_Slot44Dispatch = &RenderDispatch::Slot44;

// @decomp va=0x1403cc32c symbol=??_9RenderDispatch@@$BELI@AA status=cleaned name=RenderDispatch::DispatchSlot151 subsys=rendering
auto g_Slot151Dispatch = &RenderDispatch::Slot151;

// @decomp va=0x1403d0598 symbol=??_9RenderDispatch@@$BEJI@AA status=cleaned name=RenderDispatch::DispatchSlot147 subsys=rendering
auto g_Slot147Dispatch = &RenderDispatch::Slot147;

// @decomp va=0x1403d0628 symbol=??_9RenderDispatch@@$BENA@AA status=cleaned name=RenderDispatch::DispatchSlot154 subsys=rendering
auto g_Slot154Dispatch = &RenderDispatch::Slot154;
