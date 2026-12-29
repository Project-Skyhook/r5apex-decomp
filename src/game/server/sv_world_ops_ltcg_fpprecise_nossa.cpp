// @decomp-ltcg
// @decomp-flags /fp:precise /d2SSAOptimizer-
// Server entity network flag mutators, handle clearing, and client float updates.

#include "tier0/platform.h"
#include <intrin.h>

namespace AgW6BEdictNoSSA
{
struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity; // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;          // +0x78
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern CEntInfo48 g_EntList_14241F1A8[];

    void __ext_CallDE3350_140DE3350(CBaseEntity* self);
    void __ext_CallDE34A0_140DE34A0(CBaseEntity* self);
    void EntSetNextThink_140B5CEC0(CBaseEntity* self, float time, const char* ctx);
    void Think_140C21110(CBaseEntity* self);
}

static DECOMP_NOINLINE void CallDE3350_140DE3350(void*, CBaseEntity* self)
{
    __ext_CallDE3350_140DE3350(self);
}

static DECOMP_NOINLINE void CallDE34A0_140DE34A0(void*, CBaseEntity* self)
{
    __ext_CallDE34A0_140DE34A0(self);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_CallDE3350_140DE3350(void* u, CBaseEntity* s)
{
    CallDE3350_140DE3350(u, s);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_CallDE34A0_140DE34A0(void* u, CBaseEntity* s)
{
    CallDE34A0_140DE34A0(u, s);
}

static __forceinline void MarkEdictChanged(CBaseEntity* ent)
{
    s16 idx = ent->m_edict;
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}

static __forceinline void SetNetU32(CBaseEntity* ent, u32* p, u32 val)
{
    if (*p != val)
    {
        MarkEdictChanged(ent);
        *p = val;
    }
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140ccb680 symbol=Entity_SetFlagDBCBit7_140CCB680 status=cleaned name=sub_140ccb680 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetFlagDBCBit7_140CCB680(CBaseEntity* self, bool on)
{
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xdbc);
    if (on)
        SetNetU32(self, p, *p | (1u << 7));
    else
        SetNetU32(self, p, *p & ~(1u << 7));
}

// @decomp va=0x140ce8560 symbol=Entity_ClearFlagD8Bit10_140CE8560 status=cleaned name=sub_140ce8560 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ClearFlagD8Bit10_140CE8560(CBaseEntity* self, bool clear)
{
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xd8);
    if (clear)
        SetNetU32(self, p, *p & ~(1u << 10));
    else
        SetNetU32(self, p, *p | (1u << 10));
}

// @decomp va=0x140cfc750 symbol=Entity_SetFlagD8Bit8_140CFC750 status=cleaned name=sub_140cfc750 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetFlagD8Bit8_140CFC750(CBaseEntity* self, bool on)
{
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xd8);
    if (on)
        SetNetU32(self, p, *p | (1u << 8));
    else
        SetNetU32(self, p, *p & ~(1u << 8));
}

// @decomp va=0x140d08800 symbol=Entity_SetFlagD8Bit22_140D08800 status=cleaned name=sub_140d08800 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetFlagD8Bit22_140D08800(CBaseEntity* self, bool on)
{
    reinterpret_cast<u8*>(self)[0x5dc] = on;
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xd8);
    if (on)
    {
        SetNetU32(self, p, *p | (1u << 22));
        CallDE3350_140DE3350(nullptr, self);
    }
    else
    {
        SetNetU32(self, p, *p & ~(1u << 22));
        CallDE34A0_140DE34A0(nullptr, self);
    }
}

// @decomp va=0x140c214d0 symbol=Entity_DisableFlagD8Bit22_140C214D0 status=cleaned name=sub_140c214d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_DisableFlagD8Bit22_140C214D0(CBaseEntity* self)
{
    reinterpret_cast<u8*>(self)[0x5dc] = 0;
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xd8);
    SetNetU32(self, p, *p & ~(1u << 22));
    CallDE34A0_140DE34A0(nullptr, self);
    *reinterpret_cast<void (**)(CBaseEntity*)>(reinterpret_cast<u8*>(self) + 0x38) = Think_140C21110;
    EntSetNextThink_140B5CEC0(self, -1.0f, nullptr);
}

// @decomp va=0x140e5b930 symbol=HandleSlot_Clear_140E5B930 status=cleaned name=sub_140e5b930 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 HandleSlot_Clear_140E5B930(u32* pHandle)
{
    if (ResolveHandle(*pHandle))
    {
        CBaseEntity* owner = reinterpret_cast<CBaseEntity*>(reinterpret_cast<u8*>(pHandle) - 0x5db8);
        MarkEdictChanged(owner);
        *pHandle = 0xffffffffu;
    }
    return 0;
}

// @decomp va=0x140d57000 symbol=CServerGameDLL_SetClientFloat6360_140D57000 status=cleaned name=CServerGameDLL::vfunc_38 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_SetClientFloat6360_140D57000(void*, s16 edict, float val)
{
    if (edict == -1)
        return;
    CBaseEntity* ent = *reinterpret_cast<CBaseEntity**>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 8 + 0x3c040);
    if (!ent)
        return;
    if (!reinterpret_cast<bool (*)(CBaseEntity*)>(ent->vftable[0x2e8 / 8])(ent))
        return;
    float* p = reinterpret_cast<float*>(reinterpret_cast<u8*>(ent) + 0x6360);
    if (*p != val)
    {
        MarkEdictChanged(ent);
        *p = val;
    }
}

} // namespace AgW6BEdictNoSSA
