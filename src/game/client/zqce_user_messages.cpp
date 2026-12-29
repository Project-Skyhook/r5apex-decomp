// Register client user messages with their payload sizes.
#include "tier0/platform.h"

namespace
{
// The registration function ignores the first argument slot.
using RegistryTag = float;
extern "C" RegistryTag RegisterMessage_1408AC810(RegistryTag, const char*, int);
}

// @decomp va=0x140922090 symbol=RegisterUserMessages_140922090 status=cleaned name=RegisterUserMessages subsys=client_entities
extern "C" DECOMP_NOINLINE RegistryTag RegisterUserMessages_140922090(RegistryTag tag)
{
    tag = RegisterMessage_1408AC810(tag, "Geiger", 1);
    tag = RegisterMessage_1408AC810(tag, "Train", 1);
    tag = RegisterMessage_1408AC810(tag, "HudText", -1);
    tag = RegisterMessage_1408AC810(tag, "SayText", -1);
    tag = RegisterMessage_1408AC810(tag, "AnnounceText", -1);
    tag = RegisterMessage_1408AC810(tag, "TextMsg", -1);
    tag = RegisterMessage_1408AC810(tag, "HudMsg", -1);
    tag = RegisterMessage_1408AC810(tag, "ResetHUD", 1);
    tag = RegisterMessage_1408AC810(tag, "ItemPickup", -1);
    tag = RegisterMessage_1408AC810(tag, "ShowMenu", -1);
    tag = RegisterMessage_1408AC810(tag, "Shake", 13);
    tag = RegisterMessage_1408AC810(tag, "Fade", 10);
    tag = RegisterMessage_1408AC810(tag, "VGUIMenu", -1);
    tag = RegisterMessage_1408AC810(tag, "Rumble", 3);
    tag = RegisterMessage_1408AC810(tag, "Damage", -1);
    tag = RegisterMessage_1408AC810(tag, "VoiceMask", 33);
    tag = RegisterMessage_1408AC810(tag, "RequestState", 0);
    tag = RegisterMessage_1408AC810(tag, "WeapProjFireCB", 66);
    tag = RegisterMessage_1408AC810(tag, "PredSVEvent", -1);
    tag = RegisterMessage_1408AC810(tag, "CreditsMsg", 1);
    tag = RegisterMessage_1408AC810(tag, "LogoTimeMsg", 4);
    tag = RegisterMessage_1408AC810(tag, "AchievementEvent", -1);
    tag = RegisterMessage_1408AC810(tag, "UpdateJalopyRadar", -1);
    tag = RegisterMessage_1408AC810(tag, "CurrentTimescale", 4);
    tag = RegisterMessage_1408AC810(tag, "DesiredTimescale", 13);
    tag = RegisterMessage_1408AC810(tag, "CreditsPortalMsg", 1);
    tag = RegisterMessage_1408AC810(tag, "InventoryFlash", 5);
    tag = RegisterMessage_1408AC810(tag, "IndicatorFlash", 5);
    tag = RegisterMessage_1408AC810(tag, "ControlHelperAnimate", 2);
    tag = RegisterMessage_1408AC810(tag, "TakePhoto", 5);
    tag = RegisterMessage_1408AC810(tag, "Flash", 16);
    tag = RegisterMessage_1408AC810(tag, "HudPingIndicator", 12);
    tag = RegisterMessage_1408AC810(tag, "OpenRadialMenu", -1);
    tag = RegisterMessage_1408AC810(tag, "AddLocator", -1);
    tag = RegisterMessage_1408AC810(tag, "MPMapCompleted", 2);
    tag = RegisterMessage_1408AC810(tag, "MPMapIncomplete", 2);
    tag = RegisterMessage_1408AC810(tag, "MPMapCompletedData", -1);
    tag = RegisterMessage_1408AC810(tag, "MPTauntEarned", -1);
    tag = RegisterMessage_1408AC810(tag, "MPTauntUnlocked", -1);
    tag = RegisterMessage_1408AC810(tag, "MPTauntLocked", -1);
    tag = RegisterMessage_1408AC810(tag, "MPAllTauntsLocked", -1);
    tag = RegisterMessage_1408AC810(tag, "PortalFX_Surface", -1);
    tag = RegisterMessage_1408AC810(tag, "ChangePaintColor", 5);
    tag = RegisterMessage_1408AC810(tag, "StartSurvey", 4);
    tag = RegisterMessage_1408AC810(tag, "ApplyHitBoxDamageEffect", 6);
    tag = RegisterMessage_1408AC810(tag, "SetMixLayerTriggerFactor", -1);
    tag = RegisterMessage_1408AC810(tag, "TransitionFade", 4);
    tag = RegisterMessage_1408AC810(tag, "HudElemSetVisibility", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemLabelSetText", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemImageSet", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemSetColor", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemSetColorBG", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteUntypedFunctionCall", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteFunctionCall", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteFunctionCallsChecksum", -1);
    tag = RegisterMessage_1408AC810(tag, "PlayerNotifyDidDamage", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteBulletFired", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteWeaponReload", -1);
    return tag;
}

