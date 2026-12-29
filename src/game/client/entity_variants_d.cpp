#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client entity variants: player settings tests, notifications, and flag helpers.
// ---------------------------------------------------------------------------

extern "C" u32 g_settingsOffset_1423880E0;
extern "C" const byte* g_clientSettings_16570C5C0;
extern "C" void Client_Notify_1408A28E0(void* sink, byte* entity);
extern "C" void ClientEntity_Update_14061F810(void* entity);

static FORCEINLINE const byte* GetClientSettings(const byte* entity)
{
    s64 index = *reinterpret_cast<const int*>(entity + 0x1a34);
    return g_clientSettings_16570C5C0 + index * 0x1ac8;
}

// @decomp va=0x1408681f0 symbol=ClientPlayer_TestSettings_1408681F0 status=cleaned name=C_Player::vfunc_155 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientPlayer_TestSettings_1408681F0(const byte* self)
{
    const byte* data = *reinterpret_cast<const byte* const*>(self + 0x2240);
    u32 value = *reinterpret_cast<const u32*>(data + g_settingsOffset_1423880E0);
    return (value & 0xfffffff9u) == 0 && value != 6;
}

// @decomp va=0x1406809e0 symbol=ClientEntity_Notify_1406809E0 status=cleaned name=ClientEntity_Notify subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEntity_Notify_1406809E0(byte* self, void* sink)
{
    if (*reinterpret_cast<u32*>(self + 0x758) <= 0u && self[0x754])
        Client_Notify_1408A28E0(sink, self);
}

// @decomp va=0x1407bedc0 symbol=ClientSettings_Get1A0 status=cleaned name=ClientSettings_Get1A0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientSettings_Get1A0(const byte* self)
{
    return GetClientSettings(self)[0x1a0] != 0;
}

// @decomp va=0x14067b4d0 symbol=ClientEntity_SetFlag_14067B4D0 status=cleaned name=ClientEntity_SetFlag subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEntity_SetFlag_14067B4D0(byte* self, bool enabled)
{
    u32& flags = *reinterpret_cast<u32*>(self + 0x3ad8);
    if (enabled)
        flags |= 8;
    else
        flags &= ~8u;
}

// @decomp va=0x1407be8c0 symbol=ClientSettings_Get95E status=cleaned name=ClientSettings_Get95E subsys=client_entities
extern "C" DECOMP_NOINLINE u8 ClientSettings_Get95E(const byte* self)
{
    return GetClientSettings(self)[0x95e];
}

// @decomp va=0x1407beda0 symbol=ClientSettings_Get95D status=cleaned name=ClientSettings_Get95D subsys=client_entities
extern "C" DECOMP_NOINLINE u8 ClientSettings_Get95D(const byte* self)
{
    return GetClientSettings(self)[0x95d];
}

// @decomp va=0x1405dda50 symbol=ClientSettings_GetF8C status=cleaned name=ClientSettings_GetF8C subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientSettings_GetF8C(const byte* self)
{
    return *reinterpret_cast<const int*>(GetClientSettings(self) + 0xf8c);
}

// @decomp va=0x140617b00 symbol=ClientEntity_GetPhysicsList_140617B00 status=cleaned name=ClientEntity_GetPhysicsList subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientEntity_GetPhysicsList_140617B00(byte* self, void** out, int maxCount)
{
    void* obj = *reinterpret_cast<void**>(self + 0x778);
    if (obj && maxCount > 0)
    {
        *out = obj;
        return 1;
    }
    return 0;
}

// @decomp va=0x1407be950 symbol=ClientSettings_GetF94 status=cleaned name=ClientSettings_GetF94 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientSettings_GetF94(const byte* self)
{
    return *reinterpret_cast<const int*>(GetClientSettings(self) + 0xf94);
}

// @decomp va=0x14061a380 symbol=ClientEntity_GetUpdated14C status=cleaned name=ClientEntity_GetUpdated14C subsys=client_entities
extern "C" DECOMP_NOINLINE byte* ClientEntity_GetUpdated14C(byte* self)
{
    ClientEntity_Update_14061F810(self);
    return self + 0x14c;
}

// @decomp va=0x14061a3a0 symbol=ClientEntity_GetUpdated134 status=cleaned name=ClientEntity_GetUpdated134 subsys=client_entities
extern "C" DECOMP_NOINLINE byte* ClientEntity_GetUpdated134(byte* self)
{
    ClientEntity_Update_14061F810(self);
    return self + 0x134;
}

// @decomp va=0x1408688e0 symbol=ClientPlayer_SetVector_1408688E0 status=cleaned name=ClientPlayer_SetVector subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientPlayer_SetVector_1408688E0(byte* self, const Vector* value)
{
    Vector& dst = *reinterpret_cast<Vector*>(self + 0x3afc);
    dst.x = value->x;
    dst.y = value->y;
    dst.z = value->z;
}

// @decomp va=0x1407bed80 symbol=ClientSettings_GetEntry_1407BED80 status=cleaned name=ClientSettings_GetEntry subsys=client_entities
extern "C" DECOMP_NOINLINE const byte* ClientSettings_GetEntry_1407BED80(const byte* self)
{
    return GetClientSettings(self);
}

// @decomp va=0x1408693a0 symbol=ClientPlayer_PopCounter_1408693A0 status=cleaned name=ClientPlayer_PopCounter subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientPlayer_PopCounter_1408693A0(byte* self)
{
    int& count = *reinterpret_cast<int*>(self + 0x1be4);
    if (count > 0)
        --count;
}
