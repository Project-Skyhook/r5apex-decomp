#include "tier0/platform.h"

// The animation controller queries a panel member address when given a panel,
// or its offset from the complete HUD object when registering the property.
namespace
{
template<size_t Offset>
FORCEINLINE void* HudProperty(byte* panel)
{
    constexpr size_t panelOffset = 0x50;
    const size_t base = reinterpret_cast<size_t>(panel);
    return reinterpret_cast<void*>((panel ? base - panelOffset : 0) + Offset + panelOffset);
}
}

// @decomp va=0x1406f4f30 symbol=CHudCloseCaption_GetBackgroundAlpha status=cleaned name=CHudCloseCaption::GetBackgroundAlpha subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetBackgroundAlpha(byte* panel)
{
    return HudProperty<0x32c>(panel);
}

// @decomp va=0x1406f4f50 symbol=CHudCloseCaption_GetGrowTime status=cleaned name=CHudCloseCaption::GetGrowTime subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetGrowTime(byte* panel)
{
    return HudProperty<0x334>(panel);
}

// @decomp va=0x1406f4f70 symbol=CHudCloseCaption_GetItemHiddenTime status=cleaned name=CHudCloseCaption::GetItemHiddenTime subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetItemHiddenTime(byte* panel)
{
    return HudProperty<0x33c>(panel);
}

// @decomp va=0x1406f4f90 symbol=CHudCloseCaption_GetItemFadeInTime status=cleaned name=CHudCloseCaption::GetItemFadeInTime subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetItemFadeInTime(byte* panel)
{
    return HudProperty<0x344>(panel);
}

// @decomp va=0x1406f4fb0 symbol=CHudCloseCaption_GetItemFadeOutTime status=cleaned name=CHudCloseCaption::GetItemFadeOutTime subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetItemFadeOutTime(byte* panel)
{
    return HudProperty<0x34c>(panel);
}

// @decomp va=0x1406f4fd0 symbol=CHudCloseCaption_GetTopOffset status=cleaned name=CHudCloseCaption::GetTopOffset subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetTopOffset(byte* panel)
{
    return HudProperty<0x354>(panel);
}

// @decomp va=0x1406f4ff0 symbol=CHudCloseCaption_GetAnchoredToTop status=cleaned name=CHudCloseCaption::GetAnchoredToTop subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetAnchoredToTop(byte* panel)
{
    return HudProperty<0x35c>(panel);
}

// @decomp va=0x1406f5010 symbol=CHudCloseCaption_GetXPosSP status=cleaned name=CHudCloseCaption::GetXPosSP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetXPosSP(byte* panel)
{
    return HudProperty<0x364>(panel);
}

// @decomp va=0x1406f5030 symbol=CHudCloseCaption_GetYPosSP status=cleaned name=CHudCloseCaption::GetYPosSP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetYPosSP(byte* panel)
{
    return HudProperty<0x36c>(panel);
}

// @decomp va=0x1406f5050 symbol=CHudCloseCaption_GetWideSP status=cleaned name=CHudCloseCaption::GetWideSP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetWideSP(byte* panel)
{
    return HudProperty<0x374>(panel);
}

// @decomp va=0x1406f5070 symbol=CHudCloseCaption_GetTallSP status=cleaned name=CHudCloseCaption::GetTallSP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetTallSP(byte* panel)
{
    return HudProperty<0x37c>(panel);
}

// @decomp va=0x1406f5090 symbol=CHudCloseCaption_GetXPosMP status=cleaned name=CHudCloseCaption::GetXPosMP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetXPosMP(byte* panel)
{
    return HudProperty<0x384>(panel);
}

// @decomp va=0x1406f50b0 symbol=CHudCloseCaption_GetYPosMP status=cleaned name=CHudCloseCaption::GetYPosMP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetYPosMP(byte* panel)
{
    return HudProperty<0x38c>(panel);
}

// @decomp va=0x1406f50d0 symbol=CHudCloseCaption_GetWideMP status=cleaned name=CHudCloseCaption::GetWideMP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetWideMP(byte* panel)
{
    return HudProperty<0x394>(panel);
}

// @decomp va=0x1406f50f0 symbol=CHudCloseCaption_GetTallMP status=cleaned name=CHudCloseCaption::GetTallMP subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_GetTallMP(byte* panel)
{
    return HudProperty<0x39c>(panel);
}

// @decomp va=0x140723e90 symbol=CHudMenu_GetClassName status=cleaned name=CHudMenu::GetClassName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* CHudMenu_GetClassName()
{
    return "CHudMenu";
}

// @decomp va=0x140723ea0 symbol=CHudMenu_GetOpenCloseTime status=cleaned name=CHudMenu::GetOpenCloseTime subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetOpenCloseTime(byte* panel)
{
    return HudProperty<0x2c8>(panel);
}

// @decomp va=0x140723ec0 symbol=CHudMenu_GetBlur status=cleaned name=CHudMenu::GetBlur subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetBlur(byte* panel)
{
    return HudProperty<0x2d0>(panel);
}

// @decomp va=0x140723ee0 symbol=CHudMenu_GetTextScan status=cleaned name=CHudMenu::GetTextScan subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetTextScan(byte* panel)
{
    return HudProperty<0x2d8>(panel);
}

// @decomp va=0x140723f00 symbol=CHudMenu_GetAlphaOverride status=cleaned name=CHudMenu::GetAlphaOverride subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetAlphaOverride(byte* panel)
{
    return HudProperty<0x2e0>(panel);
}

// @decomp va=0x140723f20 symbol=CHudMenu_GetSelectionAlphaOverride status=cleaned name=CHudMenu::GetSelectionAlphaOverride subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetSelectionAlphaOverride(byte* panel)
{
    return HudProperty<0x2e8>(panel);
}

// @decomp va=0x140723f40 symbol=CHudMenu_GetTextFont status=cleaned name=CHudMenu::GetTextFont subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetTextFont(byte* panel)
{
    return HudProperty<0x2f0>(panel);
}

// @decomp va=0x140723f60 symbol=CHudMenu_GetItemFont status=cleaned name=CHudMenu::GetItemFont subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetItemFont(byte* panel)
{
    return HudProperty<0x2f8>(panel);
}

// @decomp va=0x140723f80 symbol=CHudMenu_GetItemFontPulsing status=cleaned name=CHudMenu::GetItemFontPulsing subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetItemFontPulsing(byte* panel)
{
    return HudProperty<0x300>(panel);
}

// @decomp va=0x140723fa0 symbol=CHudMenu_GetMenuColor status=cleaned name=CHudMenu::GetMenuColor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetMenuColor(byte* panel)
{
    return HudProperty<0x305>(panel);
}

// @decomp va=0x140723fc0 symbol=CHudMenu_GetItemColor status=cleaned name=CHudMenu::GetItemColor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetItemColor(byte* panel)
{
    return HudProperty<0x30a>(panel);
}

// @decomp va=0x140723fe0 symbol=CHudMenu_GetBoxColor status=cleaned name=CHudMenu::GetBoxColor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_GetBoxColor(byte* panel)
{
    return HudProperty<0x30f>(panel);
}

// @decomp va=0x140974da0 symbol=CHudDamageIndicator_GetClassName status=cleaned name=CHudDamageIndicator::GetClassName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* CHudDamageIndicator_GetClassName()
{
    return "CHudDamageIndicator";
}

// @decomp va=0x140974db0 symbol=CHudDamageIndicator_GetFadeOutPercentage status=cleaned name=CHudDamageIndicator::GetFadeOutPercentage subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetFadeOutPercentage(byte* panel)
{
    return panel + 0x27c;
}

// @decomp va=0x140974dc0 symbol=CHudDamageIndicator_GetNoise status=cleaned name=CHudDamageIndicator::GetNoise subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetNoise(byte* panel)
{
    return panel + 0x284;
}

// @decomp va=0x140974dd0 symbol=CHudDamageIndicator_GetDamageIndicatorTextureId status=cleaned name=CHudDamageIndicator::GetDamageIndicatorTextureId subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetDamageIndicatorTextureId(byte* panel)
{
    return panel + 0x28c;
}

// @decomp va=0x140974de0 symbol=CHudDamageIndicator_GetGrenadeIndicatorTextureId status=cleaned name=CHudDamageIndicator::GetGrenadeIndicatorTextureId subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetGrenadeIndicatorTextureId(byte* panel)
{
    return panel + 0x294;
}

// @decomp va=0x140974df0 symbol=CHudDamageIndicator_GetGrenadeIconTextureId status=cleaned name=CHudDamageIndicator::GetGrenadeIconTextureId subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetGrenadeIconTextureId(byte* panel)
{
    return panel + 0x29c;
}

// @decomp va=0x140974e00 symbol=CHudDamageIndicator_GetDamageIndicatorSize status=cleaned name=CHudDamageIndicator::GetDamageIndicatorSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetDamageIndicatorSize(byte* panel)
{
    return panel + 0x2ac;
}

// @decomp va=0x140974e10 symbol=CHudDamageIndicator_GetGrenadeIndicatorSize status=cleaned name=CHudDamageIndicator::GetGrenadeIndicatorSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetGrenadeIndicatorSize(byte* panel)
{
    return panel + 0x2b4;
}

// @decomp va=0x140974e20 symbol=CHudDamageIndicator_GetGrenadeIconSize status=cleaned name=CHudDamageIndicator::GetGrenadeIconSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetGrenadeIconSize(byte* panel)
{
    return panel + 0x2bc;
}

// @decomp va=0x140974e30 symbol=CHudDamageIndicator_GetGrenadeRadiusScale status=cleaned name=CHudDamageIndicator::GetGrenadeRadiusScale subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetGrenadeRadiusScale(byte* panel)
{
    return panel + 0x2c4;
}

// @decomp va=0x140974e40 symbol=CHudDamageIndicator_GetDamageRadiusScale status=cleaned name=CHudDamageIndicator::GetDamageRadiusScale subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetDamageRadiusScale(byte* panel)
{
    return panel + 0x2cc;
}
