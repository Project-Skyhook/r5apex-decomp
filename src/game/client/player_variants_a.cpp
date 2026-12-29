// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client player helpers: AI setting lookup, class mod check, and wallrun predicate.
// ---------------------------------------------------------------------------

namespace ClientPlayerOps
{
struct AISetting
{
    u8 reserved[0x1ac0];
    void* pKeyValues;
};

extern AISetting* settings_16570C5C0;
extern int FindSetting_1409C6CE0(const char*);
extern void RaiseError_1408DDB70(const char*, ...);
extern void* FindKey_1404744E0(void*, const char*, bool);
extern void ParseValue_140C47290(void*, void*);
extern u8 LookupMod_140FB35F0(void*, const char*, u64*);
extern bool CheckA_140870860(u8*);
extern bool CheckB_140870920(u8*);
extern bool CheckC_1408709E0(u8*);
extern u8* GetWeapon_140A5E580(u8*);
}
using namespace ClientPlayerOps;

// @decomp va=0x1408b3990 symbol=Client_LookupAISetting status=cleaned name=Client_LookupAISetting subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Client_LookupAISetting(u8* outVal, const char* settingName, const char* keyName)
{
    *(u32*)(outVal + 0x0c) = 0;
    *(u64*)(outVal + 0x00) = 0;
    s32 idx = FindSetting_1409C6CE0(settingName);
    if (idx < 0)
    {
        RaiseError_1408DDB70("Invalid setting '%s'", settingName);
        return outVal;
    }
    void* kv = settings_16570C5C0[idx].pKeyValues;
    if (kv == NULL)
    {
        RaiseError_1408DDB70("AI setting not loaded for '%s'", settingName);
        return outVal;
    }
    void* sub = FindKey_1404744E0(kv, keyName, false);
    if (sub != NULL)
        ParseValue_140C47290(sub, outVal);
    return outVal;
}

// @decomp va=0x140859020 symbol=ClientPlayer_HasClassMod status=cleaned name=ClientPlayer_HasClassMod subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientPlayer_HasClassMod(u8* self, const char* modName) {
    if (!modName || *modName == 0) {
        RaiseError_1408DDB70("Null string for modName");
        return false;
    }
    u64 nBit;
    if (!LookupMod_140FB35F0(*(void**)(self + 0x2128), modName, &nBit)) {
        RaiseError_1408DDB70("Undefined mod '%s' requested for player class '%s'", modName, *(const char**)(*(u8**)(self + 0x2248) + 0x10));
        return false;
    }
    return ((*(u64*)(self + 0x2230) & (1ULL << nBit)) != 0);
}

// @decomp va=0x14086c6b0 symbol=ClientPlayer_CanStartWallrun status=cleaned name=ClientPlayer_CanStartWallrun subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientPlayer_CanStartWallrun(u8* pPlayer)
{
    if (pPlayer[0x452] == 0xc || pPlayer[0x2c7c] != 0 || pPlayer[0xa2e] != 0)
    {
        return false;
    }
    if (CheckA_140870860(pPlayer) || CheckB_140870920(pPlayer) || CheckC_1408709E0(pPlayer))
    {
        return false;
    }
    s32 nState = *(s32*)(pPlayer + 0x2a4c);
    if (nState != 0 && nState != 5)
    {
        return false;
    }
    u8* pWep = GetWeapon_140A5E580(pPlayer);
    if (!pWep)
    {
        return false;
    }
    return !(*(f32*)(pWep + 0x27c4) > *(f32*)(pPlayer + 0x1a64));
}
