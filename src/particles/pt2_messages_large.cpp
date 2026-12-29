// Source Engine particles: RegisterUserMessages implementation.
#include "tier0/platform.h"

namespace
{
// The registration function ignores the first argument slot.
using RegistryTag = float;
extern "C" RegistryTag RegisterMessage_140C40C70(RegistryTag, const char*, int);
}

// @decomp va=0x140f7feb0 symbol=RegisterUserMessages_140F7FEB0 status=cleaned name=RegisterUserMessages subsys=particles
extern "C" DECOMP_NOINLINE RegistryTag RegisterUserMessages_140F7FEB0(RegistryTag tag)
{
    tag = RegisterMessage_140C40C70(tag, "Geiger", 1);
    tag = RegisterMessage_140C40C70(tag, "Train", 1);
    tag = RegisterMessage_140C40C70(tag, "HudText", -1);
    tag = RegisterMessage_140C40C70(tag, "SayText", -1);
    tag = RegisterMessage_140C40C70(tag, "AnnounceText", -1);
    tag = RegisterMessage_140C40C70(tag, "TextMsg", -1);
    tag = RegisterMessage_140C40C70(tag, "HudMsg", -1);
    tag = RegisterMessage_140C40C70(tag, "ResetHUD", 1);
    tag = RegisterMessage_140C40C70(tag, "ItemPickup", -1);
    tag = RegisterMessage_140C40C70(tag, "ShowMenu", -1);
    tag = RegisterMessage_140C40C70(tag, "Shake", 13);
    tag = RegisterMessage_140C40C70(tag, "Fade", 10);
    tag = RegisterMessage_140C40C70(tag, "VGUIMenu", -1);
    tag = RegisterMessage_140C40C70(tag, "Rumble", 3);
    tag = RegisterMessage_140C40C70(tag, "Damage", -1);
    tag = RegisterMessage_140C40C70(tag, "VoiceMask", 33);
    tag = RegisterMessage_140C40C70(tag, "RequestState", 0);
    tag = RegisterMessage_140C40C70(tag, "WeapProjFireCB", 66);
    tag = RegisterMessage_140C40C70(tag, "PredSVEvent", -1);
    tag = RegisterMessage_140C40C70(tag, "CreditsMsg", 1);
    tag = RegisterMessage_140C40C70(tag, "LogoTimeMsg", 4);
    tag = RegisterMessage_140C40C70(tag, "AchievementEvent", -1);
    tag = RegisterMessage_140C40C70(tag, "UpdateJalopyRadar", -1);
    tag = RegisterMessage_140C40C70(tag, "CurrentTimescale", 4);
    tag = RegisterMessage_140C40C70(tag, "DesiredTimescale", 13);
    tag = RegisterMessage_140C40C70(tag, "CreditsPortalMsg", 1);
    tag = RegisterMessage_140C40C70(tag, "InventoryFlash", 5);
    tag = RegisterMessage_140C40C70(tag, "IndicatorFlash", 5);
    tag = RegisterMessage_140C40C70(tag, "ControlHelperAnimate", 2);
    tag = RegisterMessage_140C40C70(tag, "TakePhoto", 5);
    tag = RegisterMessage_140C40C70(tag, "Flash", 16);
    tag = RegisterMessage_140C40C70(tag, "HudPingIndicator", 12);
    tag = RegisterMessage_140C40C70(tag, "OpenRadialMenu", -1);
    tag = RegisterMessage_140C40C70(tag, "AddLocator", -1);
    tag = RegisterMessage_140C40C70(tag, "MPMapCompleted", 2);
    tag = RegisterMessage_140C40C70(tag, "MPMapIncomplete", 2);
    tag = RegisterMessage_140C40C70(tag, "MPMapCompletedData", -1);
    tag = RegisterMessage_140C40C70(tag, "MPTauntEarned", -1);
    tag = RegisterMessage_140C40C70(tag, "MPTauntUnlocked", -1);
    tag = RegisterMessage_140C40C70(tag, "MPTauntLocked", -1);
    tag = RegisterMessage_140C40C70(tag, "MPAllTauntsLocked", -1);
    tag = RegisterMessage_140C40C70(tag, "PortalFX_Surface", -1);
    tag = RegisterMessage_140C40C70(tag, "ChangePaintColor", 5);
    tag = RegisterMessage_140C40C70(tag, "StartSurvey", 4);
    tag = RegisterMessage_140C40C70(tag, "ApplyHitBoxDamageEffect", 6);
    tag = RegisterMessage_140C40C70(tag, "SetMixLayerTriggerFactor", -1);
    tag = RegisterMessage_140C40C70(tag, "TransitionFade", 4);
    tag = RegisterMessage_140C40C70(tag, "HudElemSetVisibility", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemLabelSetText", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemImageSet", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemSetColor", -1);
    tag = RegisterMessage_140C40C70(tag, "HudElemSetColorBG", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteUntypedFunctionCall", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteFunctionCall", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteFunctionCallsChecksum", -1);
    tag = RegisterMessage_140C40C70(tag, "PlayerNotifyDidDamage", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteBulletFired", -1);
    tag = RegisterMessage_140C40C70(tag, "RemoteWeaponReload", -1);
    return tag;
}
