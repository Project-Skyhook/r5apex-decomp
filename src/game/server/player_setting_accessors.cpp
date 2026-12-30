// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerSettings
{
struct Player
{
    byte base[0x5b8];
    float scale;
    byte state[0x1690 - 0x5bc];
    u32 handles[9];
    byte inventory[0x16ec - 0x16b4];
    s8 slots[9];
    byte loadout[0x5f08 - 0x16f5];
    const byte* settings;
    const void** schema;
    byte input[0x60dc - 0x5f18];
    u32 held, pressed, released;
};

struct Entry
{
    void* entity;
    u32 serial;
    byte reserved[0x30 - 12];
};

extern "C" Entry g_EntityList_14241F1A8[];
extern "C" u32 g_ScaleOffset_142385F98;
extern "C" bool GetSettingBool_1408EB610(const byte*, const void*, const char*);
extern "C" int GetSettingInt_1408EB6A0(const byte*, const void*, const char*);
extern "C" float GetSettingFloat_1408EB730(const byte*, const void*, const char*);

// @decomp va=0x140bf25c0 symbol=GetSlottedEntity_140BF25C0 status=cleaned name=GetSlottedEntity subsys=particles
extern "C" DECOMP_NOINLINE void* GetSlottedEntity_140BF25C0(const Player* self, int slot)
{
    const s8 index = self->slots[slot];
    if (index == -1 || static_cast<u8>(index) >= 9)
        return nullptr;
    const u32 handle = self->handles[index];
    if (handle == 0xffffffffu)
        return nullptr;
    const auto& entry = g_EntityList_14241F1A8[static_cast<u16>(handle)];
    const u32 serial = static_cast<u32>(handle) >> 16;
    if (entry.serial != serial)
        return nullptr;
    return entry.entity;
}

// @decomp va=0x140bf2610 symbol=Method_140BF2610 status=cleaned name=GetPlayerSettingBool subsys=particles
extern "C" DECOMP_NOINLINE bool Method_140BF2610(const Player* self, const char* name)
{
    return GetSettingBool_1408EB610(self->settings, *self->schema, name);
}

// @decomp va=0x140bf2630 symbol=Method_140BF2630 status=cleaned name=GetPlayerSettingInt subsys=particles
extern "C" DECOMP_NOINLINE int Method_140BF2630(const Player* self, const char* name)
{
    return GetSettingInt_1408EB6A0(self->settings, *self->schema, name);
}

// @decomp va=0x140bf2650 symbol=Method_140BF2650 status=cleaned name=GetPlayerSettingFloat subsys=particles
extern "C" DECOMP_NOINLINE float Method_140BF2650(const Player* self, const char* name)
{
    return GetSettingFloat_1408EB730(self->settings, *self->schema, name);
}

// @decomp va=0x140bfa200 symbol=GetScaledSetting_140BFA200 status=cleaned name=GetScaledSetting subsys=particles
extern "C" DECOMP_NOINLINE float GetScaledSetting_140BFA200(const Player* self)
{
    const Player* p = reinterpret_cast<const Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    const u32 offset = g_ScaleOffset_142385F98;
    float scale = self->scale;
    if (scale == 0.0f)
        scale = 1.0f;
    const byte* data = p->settings;
    return scale * *reinterpret_cast<const float*>(data + offset);
}

// @decomp va=0x140bfa240 symbol=Method_140BFA240 status=cleaned name=IsInputCommandHeld subsys=particles
extern "C" DECOMP_NOINLINE bool Method_140BFA240(const Player* self, u32 buttons)
{
    return (self->held & buttons) != 0;
}

// @decomp va=0x140bfa250 symbol=Method_140BFA250 status=cleaned name=IsInputCommandPressed subsys=particles
extern "C" DECOMP_NOINLINE bool Method_140BFA250(const Player* self, u32 buttons)
{
    return (self->pressed & buttons) != 0;
}

// @decomp va=0x140bfa260 symbol=Method_140BFA260 status=cleaned name=IsInputCommandReleased subsys=particles
extern "C" DECOMP_NOINLINE bool Method_140BFA260(const Player* self, u32 buttons)
{
    return (self->released & buttons) != 0;
}
} // namespace PlayerSettings
