// @decomp-flags /fp:precise
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

#include "mathlib/vector.h"

namespace EntityOrigin
{
struct OriginEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x50];
    s16 m_iEdict;               // +0x58
    u8 pad5A[0x638 - 0x5a];
    u8 m_bUseAdvancedOrigin;    // +0x638
};

struct AnimEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x60];
    const char* m_pszClassName; // +0x68
    u8 pad70[0x2a0];
    u32 m_hParent;              // +0x310
    u8 pad314[0xaa8];
    u32 m_nAnimFlags;           // +0xdbc
    u8 m_bFlagDC0;              // +0xdc0
    u8 padDC1[0x03];
    u8 m_bBlockOrigin;          // +0xdc4
    u8 padDC5[0x21b];
    s32 m_nSequence;            // +0xfe0
};

struct EntInfo48
{
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0c[0x24];
};

extern "C"
{
    extern EntInfo48 g_EntList_14241F1A8[];

    bool IsValidOrigin_140D057E0(const Vector* pos);
    const char* GetModelName_140B61E30(AnimEnt* anim);
    void DevWarning_8ddb70(const char* fmt, ...);
    void SetAbsOriginSimple_140D01340(OriginEnt* self, const Vector* pos);
    void Entity_SetPosIfChanged_140D02110(OriginEnt* self, const Vector* pos);
}

static DECOMP_NOINLINE bool CheckAnimVisFlags_140B46CB0(AnimEnt* anim)
{
    if (!anim->m_bFlagDC0 || anim->m_bBlockOrigin)
        return false;
    u32 flags = anim->m_nAnimFlags;
    u32 mask = flags & 0x408u;
    if (mask == 0x408u)
        return true;
    if (!mask)
        return false;
    u32 h = anim->m_hParent;
    if (h != 0xffffffffu)
    {
        EntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16) && info->m_pEntity)
            return ((flags >> 10) & 1) != 0;
    }
    return ((flags >> 3) & 1) != 0;
}

typedef AnimEnt* (*FnGetAnim)(void*);
typedef void (*FnSetOrigin)(void*, const Vector*, void*, void*, u8, u8, u8, u8);

struct EngineServer { void** methods; };
extern "C" EngineServer* g_pEngineServer_14D4EC388;

// @decomp va=0x140d05980 size=249 symbol=SetOriginChecked_140D05980 status=cleaned name=sub_140d05980 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetOriginChecked_140D05980(OriginEnt* self, const Vector* pos)
{
    using IsPlayer = bool (*)(OriginEnt*);
    using IsClientBlocked = bool (*)(EngineServer*, int);
    if (self && reinterpret_cast<IsPlayer>(self->vftable[0x2e8 / 8])(self)
        && reinterpret_cast<IsClientBlocked>(g_pEngineServer_14D4EC388->methods[0x1f0 / 8])(
            g_pEngineServer_14D4EC388, self->m_iEdict - 1))
        return;
    if (!IsValidOrigin_140D057E0(pos))
        return;
    AnimEnt* anim = reinterpret_cast<FnGetAnim>(self->vftable[0x188 / 8])(self);
    if (anim && CheckAnimVisFlags_140B46CB0(anim) && anim->m_bBlockOrigin != 0)
    {
        u32 sequence;
        _addcarry_u32(0, static_cast<u32>(anim->m_nSequence), 0, &sequence);
        const char* cls = anim->m_pszClassName;
        DevWarning_8ddb70("SetOrigin(): Cannot be called while playing a scripted animation that updates position (entity %s has model %s and playing sequence %d)", GetModelName_140B61E30(anim), cls, static_cast<s32>(sequence));
        return;
    }
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, pos, nullptr, nullptr, 1, 0, 0, 1);
    else
        SetAbsOriginSimple_140D01340(self, pos);
}

// @decomp va=0x140d05a80 size=201 symbol=SetAbsOriginChecked_140D05A80 status=cleaned name=sub_140d05a80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAbsOriginChecked_140D05A80(OriginEnt* self, const Vector* pos)
{
    if (!IsValidOrigin_140D057E0(pos))
        return;
    AnimEnt* anim = reinterpret_cast<FnGetAnim>(self->vftable[0x188 / 8])(self);
    if (anim && CheckAnimVisFlags_140B46CB0(anim) && anim->m_bBlockOrigin != 0)
    {
        u32 sequence;
        _addcarry_u32(0, static_cast<u32>(anim->m_nSequence), 0, &sequence);
        const char* cls = anim->m_pszClassName;
        DevWarning_8ddb70("SetAbsOrigin(): Cannot be called while playing a scripted animation that updates position (entity %s has model %s and playing sequence %d)", GetModelName_140B61E30(anim), cls, static_cast<s32>(sequence));
        return;
    }
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, pos, nullptr, nullptr, 1, 0, 0, 1);
    else
        SetAbsOriginSimple_140D01340(self, pos);
}

// @decomp va=0x140d05b50 size=201 symbol=SetAbsOriginSmoothChecked_140D05B50 status=cleaned name=sub_140d05b50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAbsOriginSmoothChecked_140D05B50(OriginEnt* self, const Vector* pos)
{
    if (!IsValidOrigin_140D057E0(pos))
        return;
    AnimEnt* anim = reinterpret_cast<FnGetAnim>(self->vftable[0x188 / 8])(self);
    if (anim && CheckAnimVisFlags_140B46CB0(anim) && anim->m_bBlockOrigin != 0)
    {
        u32 sequence;
        _addcarry_u32(0, static_cast<u32>(anim->m_nSequence), 0, &sequence);
        const char* cls = anim->m_pszClassName;
        DevWarning_8ddb70("SetAbsOriginSmooth(): Cannot be called while playing a scripted animation that updates position (entity %s has model %s and playing sequence %d)", GetModelName_140B61E30(anim), cls, static_cast<s32>(sequence));
        return;
    }
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, pos, nullptr, nullptr, 1, 0, 1, 1);
    else
        SetAbsOriginSimple_140D01340(self, pos);
}

// @decomp va=0x140d05c20 size=201 symbol=SetLocalOriginChecked_140D05C20 status=cleaned name=sub_140d05c20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLocalOriginChecked_140D05C20(OriginEnt* self, const Vector* pos)
{
    if (!IsValidOrigin_140D057E0(pos))
        return;
    AnimEnt* anim = reinterpret_cast<FnGetAnim>(self->vftable[0x188 / 8])(self);
    if (anim && CheckAnimVisFlags_140B46CB0(anim) && anim->m_bBlockOrigin != 0)
    {
        u32 sequence;
        _addcarry_u32(0, static_cast<u32>(anim->m_nSequence), 0, &sequence);
        const char* cls = anim->m_pszClassName;
        DevWarning_8ddb70("SetLocalOrigin(): Cannot be called while playing a scripted animation that updates position (entity %s has model %s and playing sequence %d)", GetModelName_140B61E30(anim), cls, static_cast<s32>(sequence));
        return;
    }
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, pos, nullptr, nullptr, 1, 1, 0, 1);
    else
        Entity_SetPosIfChanged_140D02110(self, pos);
}
} // namespace EntityOrigin
