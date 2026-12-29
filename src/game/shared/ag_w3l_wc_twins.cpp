// game/shared: weapon handle queries, net-handle setters, and SmartAmmo validation.
#include "tier0/platform.h"
#include <intrin.h>

namespace WcTwinsW3L {

struct SvEntInfo {
    u8* m_pEntity;      // 0x00
    u32 m_serialNumber; // 0x08
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(SvEntInfo) == 0x30, "SvEntInfo size");

struct ClEntInfo {
    u8* m_pEntity;      // 0x00
    u32 m_serialNumber; // 0x08
    u8 m_rest[0x14];
};
static_assert(sizeof(ClEntInfo) == 0x20, "ClEntInfo size");

extern "C" {
extern SvEntInfo g_svEntList_14241f1a8_w3l[];
extern ClEntInfo g_clEntList_141f33f58_w3l[];

bool __fastcall CheckPlayerStatus_140BF6880_w3l(u8* ent);
bool __fastcall ValidateAmmo_140A5A950_w3l(u8* weapon, s32 type, const char* fnName);
void __cdecl DevWarning_1408DDB70_w3l(const char* fmt, ...);
bool __fastcall SmartAmmoCanTarget_140FB7D80_w3l(u8* weapon, u8* target);
}

static FORCEINLINE u8* ResolveSvHandle(u32 handle) {
    if (handle == 0xFFFFFFFFu) {
        return nullptr;
    }
    SvEntInfo& e = g_svEntList_14241f1a8_w3l[static_cast<u16>(handle)];
    return (e.m_serialNumber == (handle >> 16)) ? e.m_pEntity : nullptr;
}

static FORCEINLINE u8* ResolveSvHandleCheck(u32 handle) {
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xFFFFFFFFu) {
        SvEntInfo& e = g_svEntList_14241f1a8_w3l[static_cast<u16>(handle)];
        if (e.m_serialNumber == (handle >> 16)) {
            return e.m_pEntity;
        }
    }
    return nullptr;
}

static FORCEINLINE u8* ResolveClHandle(u32 handle) {
    if (handle == 0xFFFFFFFFu) {
        return nullptr;
    }
    ClEntInfo& e = g_clEntList_141f33f58_w3l[static_cast<u16>(handle)];
    return (e.m_serialNumber == (handle >> 16)) ? e.m_pEntity : nullptr;
}

template<size_t Off>
struct CNetHandleField {
    u32 m_Index;

    FORCEINLINE u8* Get() const {
        return ResolveSvHandle(m_Index);
    }

    FORCEINLINE void Notify() {
        u8* outer = reinterpret_cast<u8*>(this) - Off;
        reinterpret_cast<void(__fastcall*)(void*, void*)>(
            (*reinterpret_cast<void***>(outer))[0])(outer, this);
    }

    FORCEINLINE void Set(u8* val) {
        if (Get() != val) {
            Notify();
            if (val) {
                m_Index = *reinterpret_cast<const u32*>(val + 8);
            } else {
                m_Index = 0xFFFFFFFFu;
            }
        }
    }
};

template<size_t Off>
struct NetHandleReset {
    u32 m_Index;

    FORCEINLINE void Clear() {
        if (m_Index != 0xFFFFFFFFu) {
            u8* outer = reinterpret_cast<u8*>(this) - Off;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[0])(outer, this);
            m_Index = 0xFFFFFFFFu;
        }
    }
};

struct ActiveEntObj {
    void** vtbl;
    u8 pad08[0xd48];
    u32 m_hD50;
    u8 padd54[0x8c];
    u32 m_hDE0;
};

} // namespace WcTwinsW3L

using namespace WcTwinsW3L;

// @decomp va=0x141020310 size=117 status=cleaned symbol=Weapon_SetNetHandle12D0_w3l
extern "C" DECOMP_NOINLINE void Weapon_SetNetHandle12D0_w3l(u8* self, u8* val) {
    reinterpret_cast<CNetHandleField<0x78>*>(self + 0x12d0)->Set(val);
}

// @decomp va=0x140ffafb0 size=94 status=cleaned symbol=Weapon_OwnerHasFlag6106_w3l
extern "C" DECOMP_NOINLINE bool Weapon_OwnerHasFlag6106_w3l(u8* weapon) {
    u8* owner = ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0));
    if (owner && reinterpret_cast<bool(__fastcall*)(u8*)>((*reinterpret_cast<void***>(owner))[0x2e8 / 8])(owner)) {
        return owner[0x6106] != 0;
    }
    return false;
}

// @decomp va=0x140a13ff0 size=114 status=cleaned symbol=Client_GetActiveHandleEnt_w3l
extern "C" DECOMP_NOINLINE u8* Client_GetActiveHandleEnt_w3l(ActiveEntObj* self) {
    u32 h;
    if (reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4e0 / 8])(self)) {
        h = self->m_hD50;
    } else if (reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4e8 / 8])(self)) {
        return nullptr;
    } else if (reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4f0 / 8])(self)) {
        h = self->m_hDE0;
    } else {
        return nullptr;
    }
    return ResolveClHandle(h);
}

// @decomp va=0x140fb5960 size=178 status=cleaned symbol=SmartAmmo_ValidateTarget_Sv_w3l
extern "C" DECOMP_NOINLINE bool SmartAmmo_ValidateTarget_Sv_w3l(u8* entity, u8* target) {
    if (!entity) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): No weapon entity given.\n");
        return false;
    }
    using QueryFn = u8*(__fastcall*)(u8*);
    u8* weapon = (*reinterpret_cast<QueryFn**>(entity))[0x250 / 8](entity);
    if (!weapon) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): Weapon entity given is not a WeaponX.\n");
        return false;
    }
    if (!ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0))) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): Weapon has no owner.\n");
        return false;
    }
    if (!target) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): No entity given.\n");
        return false;
    }
    return SmartAmmoCanTarget_140FB7D80_w3l(weapon, target);
}

// @decomp va=0x140a5aa90 size=139 status=cleaned symbol=Client_GetWeaponPrimaryAmmoCount_w3l
extern "C" DECOMP_NOINLINE s32 Client_GetWeaponPrimaryAmmoCount_w3l(u8* weapon, s32 type) {
    if (!ValidateAmmo_140A5A950_w3l(weapon, type, "GetWeaponPrimaryAmmoCount")) {
        return 0;
    }
    s32 result;
    if (!type) {
        result = *reinterpret_cast<s32*>(weapon + 0x1338);
    } else {
        u8* owner = ResolveClHandle(*reinterpret_cast<u32*>(weapon + 0x1300));
        u8* data = *reinterpret_cast<u8**>(weapon + 0x16b8);
        s32 idx = *reinterpret_cast<s32*>(data + 0x268);
        result = reinterpret_cast<s32*>(owner + 0x1ec8)[idx];
    }
    return result;
}

// @decomp va=0x14101ab30 size=97 status=cleaned symbol=Weapon_CheckOwnerStatus_w3l
extern "C" DECOMP_NOINLINE bool Weapon_CheckOwnerStatus_w3l(u8* weapon) {
    u8* owner = ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0));
    if (owner && reinterpret_cast<bool(__fastcall*)(u8*)>((*reinterpret_cast<void***>(owner))[0x2e8 / 8])(owner)) {
        return CheckPlayerStatus_140BF6880_w3l(owner) != false;
    }
    return false;
}

// @decomp va=0x14102f9f0 size=76 status=cleaned symbol=Player_GetState6AB4Ent_w3l
extern "C" DECOMP_NOINLINE u8* Player_GetState6AB4Ent_w3l(u8* self) {
    u32 state = *reinterpret_cast<u32*>(self + 0x6ab0);
    if (state == 1 || state == 2) {
        u32 h = *reinterpret_cast<u32*>(self + 0x6ab4);
        if (ResolveSvHandle(h)) {
            return ResolveSvHandle(h);
        }
    }
    return nullptr;
}

// @decomp va=0x141000b80 size=100 status=cleaned symbol=Weapon_ClearNetHandles12B0_w3l
extern "C" DECOMP_NOINLINE void Weapon_ClearNetHandles12B0_w3l(u8* self) {
    reinterpret_cast<NetHandleReset<0x58>*>(self + 0x12b0)->Clear();
    reinterpret_cast<NetHandleReset<0x5c>*>(self + 0x12b4)->Clear();
}
