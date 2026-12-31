// Origin SDK public C API entry points (squirrel_vm subsystem range)

#include "tier0/platform.h"
#include "common/origin_errors.h"

// ---------------------------------------------------------------------------
// External runtime / Origin SDK symbols
// ---------------------------------------------------------------------------

struct OriginSDKInstance;
using OriginSDK = OriginSDKInstance;

extern "C" {
    void Origin_Log(u32 level, const char* msg);
    bool OriginSDK_IsInitialized();
    OriginSDK* OriginSDK_Instance();

    s32 OriginSDK_AcceptInviteSync(OriginSDK* sdk, u64 user, const char* other, u32 timeout);
    s32 OriginSDK_AddRecentPlayersSync(OriginSDK* sdk, u64 user, const void* list, u64 count, u32 timeout);
    s32 OriginSDK_CheckOnline(OriginSDK* sdk, u64 user);
    s32 OriginSDK_DestroyHandle(OriginSDK* sdk, void* handle);
    s32 OriginSDK_GetAllGameInfoSync(OriginSDK* sdk, void* info, u64 size);
    s32 OriginSDK_GetGameInfo(OriginSDK* sdk, u32 infoId, char* buf, size_t* bufSize);
    s32 OriginSDK_GetProfile(OriginSDK* sdk, u32 userIndex, u32 timeout, void* callback, void* pContext);
    s32 OriginSDK_GetSetting(OriginSDK* sdk, u32 settingId, char* buf, size_t* bufSize);
    s32 OriginSDK_GetSettingSync(OriginSDK* sdk, u32 settingId, char* buf, size_t* bufSize);
    s32 OriginSDK_GetVoipStatus(OriginSDK* sdk, u64 user, void* status, u32 timeout);
    s32 OriginSDK_GrantAchievement(OriginSDK* sdk, u64 user, const char* setId, u32 achId, u32 progress, u64 extra, u32 timeout, void* callback, void* pContext);
    s32 OriginSDK_IsProgressiveInstallationAvailableSync(OriginSDK* sdk, const char* itemId, bool* avail, u32 timeout);
    s32 OriginSDK_QueryBlockedUsers(OriginSDK* sdk, u64 user, void* callback, void* pContext, u32 timeout, void* handle);
    s32 OriginSDK_QueryChunkStatusSync(OriginSDK* sdk, const char* itemId, void* status, u32 timeout, void* extra);
    s32 OriginSDK_QueryEntitlements(OriginSDK* sdk, u64 user, const void* offers, u64 offerCount, const void* items, u64 itemCount, const void* groups, u64 groupCount, void* callback, void* pContext, u64 extra, u32 timeout, void* handle);
    s32 OriginSDK_QueryFriends(OriginSDK* sdk, u64 user, void* callback, void* pContext, u32 timeout, void* handle);
    s32 OriginSDK_QueryOffers(OriginSDK* sdk, u64 user, const void* categories, u64 catCount, u64 zero1, u64 zero2, const void* offers, u64 offerCount, void* callback, void* pContext, u32 timeout, void* handle);
    s32 OriginSDK_QueryPresence(OriginSDK* sdk, u64 user, const u64* others, u64 count, void* callback, void* pContext, u32 timeout, void* handle);
    s32 OriginSDK_ReadEnumeration(OriginSDK* sdk, void* handle, void* buf, u64 bufSize, u64 index, u64 count, void* callback);
    s32 OriginSDK_ReadEnumerationSync(OriginSDK* sdk, void* handle, void* buf, u64 bufSize, u64 index, u64 count, void* pCount);
    s32 OriginSDK_RegisterEventCallback(OriginSDK* sdk, u32 eventId, void* callback, void* pContext);
    s32 OriginSDK_RequestAuthCode(OriginSDK* sdk, u64 user, const char* clientId, void* pContext, void* buf, void* bufSize, u32 timeout);
    s32 OriginSDK_RequestFriend(OriginSDK* sdk, u64 user, u64 other, u32 timeout, void* callback, void* pContext);
    s32 OriginSDK_SendInviteSync(OriginSDK* sdk, u64 user, const u64* others, u64 count, const char* msg, u32 timeout);
    s32 OriginSDK_SetDownloadUtilizationSync(OriginSDK* sdk, f32 util, u32 timeout);
    s32 OriginSDK_SetPresence(OriginSDK* sdk, u64 user, u32 presence, const char* richPresence, const char* gamePresence, const char* session);
    s32 OriginSDK_SetPresenceVisibility(OriginSDK* sdk, u64 user, bool visible);
    s32 OriginSDK_ShowBrowserUI(OriginSDK* sdk, u32 windowId, u32 flags, const char* url, void* callback, void* pContext);
    s32 OriginSDK_ShowCheckoutUI(OriginSDK* sdk, u64 user, const void* offers, u64 offerCount, void* callback, void* pContext);
    s32 OriginSDK_ShowFriendsProfileUISync(OriginSDK* sdk, u32 windowId, u64 user, u64 target);
    s32 OriginSDK_ShowInviteUISync(OriginSDK* sdk, u32 windowId, u64 user, const u64* others, u64 count, const char* msg);
    s32 OriginSDK_Release(OriginSDK* sdk);
    s32 OriginSDK_SubscribePresence(OriginSDK* sdk, u64 user, const u64* others, u64 count);
    s32 OriginSDK_Update(OriginSDK* sdk);

    s32 g_OriginLine_AcceptInviteSync;
    s32 g_OriginLine_AddRecentPlayersSync;
    s32 g_OriginLine_CheckOnline;
    s32 g_OriginLine_DestroyHandle;
    s32 g_OriginLine_GetAllGameInfoSync;
    s32 g_OriginLine_GetGameInfo;
    s32 g_OriginLine_GetProfile;
    s32 g_OriginLine_GetSetting;
    s32 g_OriginLine_GetSettingSync;
    s32 g_OriginLine_GetVoipStatus;
    s32 g_OriginLine_GrantAchievement;
    s32 g_OriginLine_IsProgressiveInstallationAvailableSync;
    s32 g_OriginLine_QueryBlockedUsers;
    s32 g_OriginLine_QueryChunkStatusSync;
    s32 g_OriginLine_QueryEntitlements;
    s32 g_OriginLine_QueryFriends;
    s32 g_OriginLine_QueryOffers;
    s32 g_OriginLine_QueryPresence;
    s32 g_OriginLine_ReadEnumeration;
    s32 g_OriginLine_ReadEnumerationSync;
    s32 g_OriginLine_RegisterEventCallback;
    s32 g_OriginLine_RequestAuthCode;
    s32 g_OriginLine_RequestFriend;
    s32 g_OriginLine_SendInviteSync;
    s32 g_OriginLine_SetDownloadUtilizationSync;
    s32 g_OriginLine_SetPresence;
    s32 g_OriginLine_SetPresenceVisibility;
    s32 g_OriginLine_ShowBrowserUI;
    s32 g_OriginLine_ShowCheckoutUI;
    s32 g_OriginLine_ShowFriendsProfileUISync;
    s32 g_OriginLine_ShowInviteUISync;
    s32 g_OriginLine_Shutdown;
    s32 g_OriginLine_SubscribePresence;
    s32 g_OriginLine_Update;
}

static const char kOriginStubFile[] = "c:\\depot\\r5dev\\thirdparty\\origin-10.6.2.7\\src\\impl\\originsdkstub.cpp";

// @decomp va=0x1410a2a20 symbol=OriginAcceptInviteSync status=cleaned name=OriginAcceptInviteSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginAcceptInviteSync(u64 user, const char* other, u32 timeout)
{
    Origin_Log(0x03000000u, "OriginAcceptInviteSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_AcceptInviteSync(OriginSDK_Instance(), user, other, timeout);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_AcceptInviteSync + 7, "OriginAcceptInviteSync");
}

// @decomp va=0x1410a2ac0 symbol=OriginAddRecentPlayersSync status=cleaned name=OriginAddRecentPlayersSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginAddRecentPlayersSync(u64 user, const void* list, u64 count, u32 timeout)
{
    Origin_Log(0x03000000u, "OriginAddRecentPlayers entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_AddRecentPlayersSync(OriginSDK_Instance(), user, list, count, timeout);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_AddRecentPlayersSync + 7, "OriginAddRecentPlayersSync");
}

// @decomp va=0x1410a2b60 symbol=OriginCheckOnline status=cleaned name=OriginCheckOnline subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginCheckOnline(u64 user)
{
    Origin_Log(0x03000000u, "OriginCheckOnline entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_CheckOnline(OriginSDK_Instance(), user);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_CheckOnline + 7, "OriginCheckOnline");
}

// @decomp va=0x1410a2be0 symbol=OriginDestroyHandle status=cleaned name=OriginDestroyHandle subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginDestroyHandle(void* handle)
{
    Origin_Log(0x03000000u, "OriginDestroyHandle entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_DestroyHandle(OriginSDK_Instance(), handle);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_DestroyHandle + 7, "OriginDestroyHandle");
}

// @decomp va=0x1410a2c60 symbol=OriginGetAllGameInfoSync status=cleaned name=OriginGetAllGameInfoSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginGetAllGameInfoSync(void* info, u64 size)
{
    Origin_Log(0x03000000u, "OriginGetAllGameInfoSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_GetAllGameInfoSync(OriginSDK_Instance(), info, size);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_GetAllGameInfoSync + 7, "OriginGetAllGameInfoSync");
}

// @decomp va=0x1410a2da0 symbol=OriginGetGameInfo status=cleaned name=OriginGetGameInfo subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginGetGameInfo(u32 infoId, char* buf, size_t* bufSize)
{
    Origin_Log(0x03000000u, "OriginGetGameInfo entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_GetGameInfo(OriginSDK_Instance(), infoId, buf, bufSize);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_GetGameInfo + 7, "OriginGetGameInfo");
}

// @decomp va=0x1410a2e40 symbol=OriginGetProfile status=cleaned name=OriginGetProfile subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginGetProfile(u32 userIndex, u32 timeout, void* callback, void* pContext)
{
    Origin_Log(0x03000000u, "OriginGetProfile entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_GetProfile(OriginSDK_Instance(), userIndex, timeout, callback, pContext);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_GetProfile + 7, "OriginGetProfile");
}

// @decomp va=0x1410a2ee0 symbol=OriginGetSetting status=cleaned name=OriginGetSetting subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginGetSetting(u32 settingId, char* buf, size_t* bufSize)
{
    Origin_Log(0x03000000u, "OriginGetSetting entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_GetSetting(OriginSDK_Instance(), settingId, buf, bufSize);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_GetSetting + 7, "OriginGetSetting");
}

// @decomp va=0x1410a2f80 symbol=OriginGetSettingSync status=cleaned name=OriginGetSettingSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginGetSettingSync(u32 settingId, char* buf, size_t* bufSize)
{
    Origin_Log(0x03000000u, "OriginGetSettingSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_GetSettingSync(OriginSDK_Instance(), settingId, buf, bufSize);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_GetSettingSync + 7, "OriginGetSettingSync");
}

// @decomp va=0x1410a3020 symbol=OriginGetVoipStatus status=cleaned name=OriginGetVoipStatus subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginGetVoipStatus(u64 user, void* status, u32 timeout)
{
    Origin_Log(0x03000000u, "OriginGetVoipStatus entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_GetVoipStatus(OriginSDK_Instance(), user, status, timeout);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_GetVoipStatus + 7, "OriginGetVoipStatus");
}

// @decomp va=0x1410a30c0 symbol=OriginGrantAchievement status=cleaned name=OriginGrantAchievement subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginGrantAchievement(u64 user, const char* setId, u32 achId, u32 progress, u64 extra, u32 timeout, void* callback, void* pContext)
{
    Origin_Log(0x03000000u, "OriginGrantAchievement entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_GrantAchievement(OriginSDK_Instance(), user, setId, achId, progress, extra, timeout, callback, pContext);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_GrantAchievement + 7, "OriginGrantAchievement");
}

// @decomp va=0x1410a31a0 symbol=OriginIsProgressiveInstallationAvailableSync status=cleaned name=OriginIsProgressiveInstallationAvailableSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginIsProgressiveInstallationAvailableSync(const char* itemId, bool* avail, u32 timeout)
{
    Origin_Log(0x03000000u, "OriginIsProgressiveInstallationAvailableSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_IsProgressiveInstallationAvailableSync(OriginSDK_Instance(), itemId, avail, timeout);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_IsProgressiveInstallationAvailableSync + 7, "OriginIsProgressiveInstallationAvailableSync");
}

// @decomp va=0x1410a3240 symbol=OriginQueryBlockedUsers status=cleaned name=OriginQueryBlockedUsers subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginQueryBlockedUsers(u64 user, void* callback, void* pContext, u32 timeout, void* handle)
{
    Origin_Log(0x03000000u, "OriginQueryBlockedUsers entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_QueryBlockedUsers(OriginSDK_Instance(), user, callback, pContext, timeout, handle);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_QueryBlockedUsers + 7, "OriginQueryBlockedUsers");
}

// @decomp va=0x1410a32f0 symbol=OriginQueryChunkStatusSync status=cleaned name=OriginQueryChunkStatusSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginQueryChunkStatusSync(const char* itemId, void* status, u32 timeout, void* extra)
{
    Origin_Log(0x03000000u, "OriginGetChunkStatusSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_QueryChunkStatusSync(OriginSDK_Instance(), itemId, status, timeout, extra);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_QueryChunkStatusSync + 7, "OriginQueryChunkStatusSync");
}

// @decomp va=0x1410a3390 symbol=OriginQueryEntitlements status=cleaned name=OriginQueryEntitlements subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginQueryEntitlements(u64 user, const void* offers, u64 offerCount, const void* items, u64 itemCount, const void* groups, u64 groupCount, void* callback, void* pContext, u64 extra, u32 timeout, void* handle)
{
    Origin_Log(0x03000000u, "OriginQueryEntitlements entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_QueryEntitlements(OriginSDK_Instance(), user, offers, offerCount, items, itemCount, groups, groupCount, callback, pContext, extra, timeout, handle);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_QueryEntitlements + 7, "OriginQueryEntitlements");
}

// @decomp va=0x1410a34a0 symbol=OriginQueryFriends status=cleaned name=OriginQueryFriends subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginQueryFriends(u64 user, void* callback, void* pContext, u32 timeout, void* handle)
{
    Origin_Log(0x03000000u, "OriginQueryFriends entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_QueryFriends(OriginSDK_Instance(), user, callback, pContext, timeout, handle);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_QueryFriends + 7, "OriginQueryFriends");
}

// @decomp va=0x1410a3550 symbol=OriginQueryOffers status=cleaned name=OriginQueryOffers subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginQueryOffers(u64 user, const void* categories, u64 catCount, const void* offers, u64 offerCount, void* callback, void* pContext, u32 timeout, void* handle)
{
    Origin_Log(0x03000000u, "OriginQueryOffers entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_QueryOffers(OriginSDK_Instance(), user, categories, catCount, 0, 0, offers, offerCount, callback, pContext, timeout, handle);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_QueryOffers + 7, "OriginQueryOffers");
}

// @decomp va=0x1410a3640 symbol=OriginQueryPresence status=cleaned name=OriginQueryPresence subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginQueryPresence(u64 user, const u64* others, u64 count, void* callback, void* pContext, u32 timeout, void* handle)
{
    Origin_Log(0x03000000u, "OriginQueryPresence entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_QueryPresence(OriginSDK_Instance(), user, others, count, callback, pContext, timeout, handle);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_QueryPresence + 7, "OriginQueryPresence");
}

// @decomp va=0x1410a3700 symbol=OriginReadEnumeration status=cleaned name=OriginReadEnumeration subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginReadEnumeration(void* handle, void* buf, u64 bufSize, u64 index, u64 count, void* callback)
{
    Origin_Log(0x03000000u, "OriginReadEnumeration entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_ReadEnumeration(OriginSDK_Instance(), handle, buf, bufSize, index, count, callback);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_ReadEnumeration + 7, "OriginReadEnumeration");
}

// @decomp va=0x1410a37c0 symbol=OriginReadEnumerationSync status=cleaned name=OriginReadEnumerationSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginReadEnumerationSync(void* handle, void* buf, u64 bufSize, u64 index, u64 count, void* pCount)
{
    Origin_Log(0x03000000u, "OriginReadEnumerationSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_ReadEnumerationSync(OriginSDK_Instance(), handle, buf, bufSize, index, count, pCount);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_ReadEnumerationSync + 7, "OriginReadEnumerationSync");
}

// @decomp va=0x1410a3880 symbol=OriginRegisterEventCallback status=cleaned name=OriginRegisterEventCallback subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginRegisterEventCallback(u32 eventId, void* callback, void* pContext)
{
    Origin_Log(0x03000000u, "OriginRegisterEventCallback entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_RegisterEventCallback(OriginSDK_Instance(), eventId, callback, pContext);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_RegisterEventCallback + 7, "OriginRegisterEventCallback");
}

// @decomp va=0x1410a3920 symbol=OriginRequestAuthCode status=cleaned name=OriginRequestAuthCode subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginRequestAuthCode(u64 user, const char* clientId, void* buf, void* bufSize, u32 timeout, void* pContext)
{
    Origin_Log(0x03000000u, "OriginRequestAuthCode entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_RequestAuthCode(OriginSDK_Instance(), user, clientId, pContext, buf, bufSize, timeout);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_RequestAuthCode + 7, "OriginRequestAuthCode");
}

// @decomp va=0x1410a39d0 symbol=OriginRequestFriend status=cleaned name=OriginRequestFriend subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginRequestFriend(u64 user, u64 other, u32 timeout, void* callback, void* pContext)
{
    Origin_Log(0x03000000u, "OriginRequestFriend entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_RequestFriend(OriginSDK_Instance(), user, other, timeout, callback, pContext);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_RequestFriend + 7, "OriginRequestFriend");
}

// @decomp va=0x1410a3a80 symbol=OriginSendInviteSync status=cleaned name=OriginSendInviteSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSendInviteSync(u64 user, const u64* others, u64 count, const char* msg, u32 timeout)
{
    Origin_Log(0x03000000u, "OriginSendInviteSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_SendInviteSync(OriginSDK_Instance(), user, others, count, msg, timeout);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_SendInviteSync + 7, "OriginSendInviteSync");
}

// @decomp va=0x1410a3b30 symbol=OriginSetDownloadUtilizationSync status=cleaned name=OriginSetDownloadUtilizationSync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSetDownloadUtilizationSync(f32 util, u32 timeout)
{
    Origin_Log(0x03000000u, "OriginSetDownloadUtilizationSync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_SetDownloadUtilizationSync(OriginSDK_Instance(), util, timeout);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_SetDownloadUtilizationSync + 7, "OriginSetDownloadUtilizationSync");
}

// @decomp va=0x1410a3bc0 symbol=OriginSetPresence status=cleaned name=OriginSetPresence subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSetPresence(u64 user, u32 presence, const char* richPresence, const char* gamePresence, const char* session)
{
    Origin_Log(0x03000000u, "OriginSetPresence entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_SetPresence(OriginSDK_Instance(), user, presence, richPresence, gamePresence, session);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_SetPresence + 7, "OriginSetPresence");
}

// @decomp va=0x1410a3c70 symbol=OriginSetPresenceVisibility status=cleaned name=OriginSetPresenceVisibility subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSetPresenceVisibility(u64 user, bool visible)
{
    Origin_Log(0x03000000u, "OriginSetPresenceVisibility entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_SetPresenceVisibility(OriginSDK_Instance(), user, visible);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_SetPresenceVisibility + 7, "OriginSetPresenceVisibility");
}

// @decomp va=0x1410a3d00 symbol=OriginShowBrowserUI status=cleaned name=OriginShowBrowserUI subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginShowBrowserUI(u32 flags, const char* url, void* callback, void* pContext)
{
    Origin_Log(0x03000000u, "OriginShowBrowserUI entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_ShowBrowserUI(OriginSDK_Instance(), 15, flags, url, callback, pContext);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_ShowBrowserUI + 7, "OriginShowBrowserUI");
}

// @decomp va=0x1410a3db0 symbol=OriginShowCheckoutUI status=cleaned name=OriginShowCheckoutUI subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginShowCheckoutUI(u64 user, const void* offers, u64 offerCount, void* callback, void* pContext)
{
    Origin_Log(0x03000000u, "OriginShowCheckoutUI entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_ShowCheckoutUI(OriginSDK_Instance(), user, offers, offerCount, callback, pContext);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_ShowCheckoutUI + 7, "OriginShowCheckoutUI");
}

// @decomp va=0x1410a3e60 symbol=OriginShowFriendsProfileUISync status=cleaned name=OriginShowFriendsProfileUISync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginShowFriendsProfileUISync(u64 user, u64 target)
{
    Origin_Log(0x03000000u, "OriginShowFriendsProfileUISync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_ShowFriendsProfileUISync(OriginSDK_Instance(), 2, user, target);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_ShowFriendsProfileUISync + 7, "OriginShowFriendsProfileUISync");
}

// @decomp va=0x1410a3ef0 symbol=OriginShowInviteUISync status=cleaned name=OriginShowInviteUISync subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginShowInviteUISync(u64 user, const u64* others, u64 count, const char* msg)
{
    Origin_Log(0x03000000u, "OriginShowInviteUISync entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_ShowInviteUISync(OriginSDK_Instance(), 9, user, others, count, msg);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_ShowInviteUISync + 7, "OriginShowInviteUISync");
}

// @decomp va=0x1410a3fa0 symbol=OriginShutdown status=cleaned name=OriginShutdown subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginShutdown()
{
    Origin_Log(0x03000000u, "OriginShutdown entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_Release(OriginSDK_Instance());
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_Shutdown + 7, "OriginShutdown");
}

// @decomp va=0x1410a4220 symbol=OriginSubscribePresence status=cleaned name=OriginSubscribePresence subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSubscribePresence(u64 user, const u64* others, u64 count)
{
    Origin_Log(0x03000000u, "OriginSubscribePresence entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_SubscribePresence(OriginSDK_Instance(), user, others, count);
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_SubscribePresence + 7, "OriginSubscribePresence");
}

// @decomp va=0x1410a42c0 symbol=OriginUpdate status=cleaned name=OriginUpdate subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginUpdate()
{
    Origin_Log(0x04000000u, "OriginUpdate entered");
    if (OriginSDK_IsInitialized())
    {
        return OriginSDK_Update(OriginSDK_Instance());
    }
    return OriginReport_1410E8560(0xA0010000u, Origin_GetErrorString(0xA0010000u),
        kOriginStubFile, g_OriginLine_Update + 7, "OriginUpdate");
}

// ---------------------------------------------------------------------------
// Origin SDK request builder, data conversion, and XML dispatch helpers
// ---------------------------------------------------------------------------

struct OriginStdStringApi
{
    union
    {
        char buf[16];
        char* ptr;
    };
    u64 size;
    u64 capacity;

    FORCEINLINE const char* c_str() const
    {
        return (capacity < 16) ? buf : ptr;
    }
};

extern "C" {
    s32 g_OriginLine_GetGameInfoBuildRequest;
    s32 g_OriginLine_GetGameInfoConvertData;
    s32 g_OriginLine_GetSettingBuildRequest;
    s32 g_OriginLine_GetSettingConvertData;
    s32 g_OriginLine_RequestAuthCodeConvertData;
    s32 g_OriginLine_SendXml;

    void OriginSDK_SendXmlRaw(void* sdk, const char* xml);
}

static const char kOriginSdkImplFile[] = "c:\\depot\\r5dev\\thirdparty\\origin-10.6.2.7\\src\\impl\\originsdkimpl.cpp";

// @decomp va=0x1410ac480 symbol=OriginSDK_GetGameInfoBuildRequest status=cleaned name=Origin::OriginSDK::GetGameInfoBuildRequest subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSDK_GetGameInfoBuildRequest(void* self, u32* pOutId, u32 infoId)
{
    (void)self;
    if (infoId >= 13)
    {
        return static_cast<s32>(0xA2000004u);
    }
    *pOutId = infoId;
    return OriginReport_1410E8560(0, Origin_GetErrorString(0),
        kOriginSdkImplFile, g_OriginLine_GetGameInfoBuildRequest + 6, "Origin::OriginSDK::GetGameInfoBuildRequest");
}

// @decomp va=0x1410ac4e0 symbol=OriginSDK_GetGameInfoConvertData status=cleaned name=Origin::OriginSDK::GetGameInfoConvertData subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSDK_GetGameInfoConvertData(
    void* self, void* req, const char** pOutStr, u64* pOutSize, const OriginStdStringApi* pSrc)
{
    (void)self;
    (void)req;
    *pOutStr = pSrc->c_str();
    *pOutSize = pSrc->size;
    return OriginReport_1410E8560(0, Origin_GetErrorString(0),
        kOriginSdkImplFile, g_OriginLine_GetGameInfoConvertData + 4, "Origin::OriginSDK::GetGameInfoConvertData");
}

// @decomp va=0x1410acae0 symbol=OriginSDK_GetSettingBuildRequest status=cleaned name=Origin::OriginSDK::GetSettingBuildRequest subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSDK_GetSettingBuildRequest(void* self, u32* pOutId, u32 settingId)
{
    (void)self;
    if (settingId >= 6)
    {
        return static_cast<s32>(0xA2000004u);
    }
    *pOutId = settingId;
    return OriginReport_1410E8560(0, Origin_GetErrorString(0),
        kOriginSdkImplFile, g_OriginLine_GetSettingBuildRequest + 6, "Origin::OriginSDK::GetSettingBuildRequest");
}

// @decomp va=0x1410acb40 symbol=OriginSDK_GetSettingConvertData status=cleaned name=Origin::OriginSDK::GetSettingConvertData subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSDK_GetSettingConvertData(
    void* self, void* req, const char** pOutStr, u64* pOutSize, const OriginStdStringApi* pSrc)
{
    (void)self;
    (void)req;
    *pOutStr = pSrc->c_str();
    *pOutSize = pSrc->size;
    return OriginReport_1410E8560(0, Origin_GetErrorString(0),
        kOriginSdkImplFile, g_OriginLine_GetSettingConvertData + 4, "Origin::OriginSDK::GetSettingConvertData");
}

// @decomp va=0x1410af9a0 symbol=OriginSDK_RequestAuthCodeConvertData status=cleaned name=Origin::OriginSDK::RequestAuthCodeConvertData subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSDK_RequestAuthCodeConvertData(
    void* self, void* req, const char** pOutStr, u64* pOutSize, const OriginStdStringApi* pSrc)
{
    (void)self;
    (void)req;
    *pOutStr = pSrc->c_str();
    *pOutSize = pSrc->size;
    return OriginReport_1410E8560(0, Origin_GetErrorString(0),
        kOriginSdkImplFile, g_OriginLine_RequestAuthCodeConvertData + 4, "Origin::OriginSDK::RequestAuthCodeConvertData");
}

// @decomp va=0x1410aff50 symbol=OriginSDK_SendXml status=cleaned name=Origin::OriginSDK::SendXml subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 OriginSDK_SendXml(void* self, const OriginStdStringApi* pXml)
{
    OriginSDK_SendXmlRaw(self, pXml->c_str());
    return OriginReport_1410E8560(0, Origin_GetErrorString(0),
        kOriginSdkImplFile, g_OriginLine_SendXml + 2, "Origin::OriginSDK::SendXml");
}
