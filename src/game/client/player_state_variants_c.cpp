// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client player state helpers: stats, flags, ammo pool count, and state queries.
// ---------------------------------------------------------------------------

struct ClientPlayerState
{
    u8 reserved[0x1a34];
    int settingsIndex;
    u8 gap1[0x10];
    int stat;
    u8 gap2[0x1ec8 - 0x1a4c];
    int ammoPool[8];
    u8 gap3[0x2240 - 0x1ee8];
    u8* data;
    void** table;
    u8 gap4[0x4110 - 0x2250];
    u64 flagMask;
};

struct ClientSettings
{
    u8 reserved[0xf8c];
    int stringIndexA;
    int stringIndexB;
    u8 tail[0x1ac8 - 0xf94];
};

static_assert(sizeof(ClientSettings) == 0x1ac8, "Client settings stride");

extern "C" ClientSettings* g_clientSettings_16570C5C0;
extern "C" const char* g_pszAINavStrings[];
extern "C" u32 g_nPlayerFlagOffEff4;
extern "C" u32 g_nPlayerValOffEff4;
extern "C" void ClientStateGet_1408EB7C0(void*, void*, void*, void*);
extern "C" void* ClientStateQuery_1408EB900(void*, void*);
extern "C" void* ClientStateQuery_1408EB870(void*, void*);
extern "C" u64 CPlayer_LookupFlagBit(const char*);
extern "C" void ScriptError(const char*, ...);

// @decomp va=0x140861820 symbol=ClientPlayer_CheckStatExceeded status=cleaned name=ClientPlayer_CheckStatExceeded subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientPlayer_CheckStatExceeded(const ClientPlayerState* self)
{
    u8* data = self->data;
    if (!data[g_nPlayerFlagOffEff4])
        return false;
    float value = *reinterpret_cast<float*>(data + g_nPlayerValOffEff4);
    if (value < 0.0f)
        return true;
    return value > static_cast<float>(self->stat);
}

// @decomp va=0x140867e60 symbol=ClientPlayer_GetStateValue status=cleaned name=ClientPlayer_GetStateValue subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientPlayer_GetStateValue(const ClientPlayerState* self, void* out, void* arg)
{
    ClientStateGet_1408EB7C0(out, self->data, *self->table, arg);
    return out;
}

// @decomp va=0x140871770 symbol=ClientPlayer_HasFlagByName status=cleaned name=ClientPlayer_HasFlagByName subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientPlayer_HasFlagByName(const ClientPlayerState* self, const char* name)
{
    u64 bit = CPlayer_LookupFlagBit(name);
    if (!bit)
        return false;
    return (self->flagMask & bit) != 0;
}

// @decomp va=0x14085f370 symbol=ClientPlayer_AmmoPoolGetCount status=cleaned name=ClientPlayer_AmmoPoolGetCount subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientPlayer_AmmoPoolGetCount(const ClientPlayerState* self, int type)
{
    if (u32(type) >= 8)
    {
        ScriptError("AmmoPool_GetCount: Invalid ammo pool type %d", type);
        return 0;
    }
    return self->ammoPool[type];
}

// @decomp va=0x140867eb0 symbol=ClientPlayer_QueryState_140867EB0 status=cleaned name=ClientPlayer_QueryState_140867EB0 subsys=client_entities
extern "C" DECOMP_NOINLINE void** ClientPlayer_QueryState_140867EB0(const ClientPlayerState* self, void** out)
{
    *out = ClientStateQuery_1408EB900(self->data, *self->table);
    return out;
}

// @decomp va=0x140867ee0 symbol=ClientPlayer_QueryState_140867EE0 status=cleaned name=ClientPlayer_QueryState_140867EE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void** ClientPlayer_QueryState_140867EE0(const ClientPlayerState* self, void** out)
{
    *out = ClientStateQuery_1408EB870(self->data, *self->table);
    return out;
}

// @decomp va=0x1405dda70 symbol=ClientPlayer_GetSettingsStringF8C status=cleaned name=ClientPlayer_GetSettingsStringF8C subsys=client_entities
extern "C" DECOMP_NOINLINE const char* ClientPlayer_GetSettingsStringF8C(const ClientPlayerState* self)
{
    return g_pszAINavStrings[g_clientSettings_16570C5C0[self->settingsIndex].stringIndexA];
}

// @decomp va=0x1405ddab0 symbol=ClientPlayer_GetSettingsStringF90 status=cleaned name=ClientPlayer_GetSettingsStringF90 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* ClientPlayer_GetSettingsStringF90(const ClientPlayerState* self)
{
    return g_pszAINavStrings[g_clientSettings_16570C5C0[self->settingsIndex].stringIndexB];
}
