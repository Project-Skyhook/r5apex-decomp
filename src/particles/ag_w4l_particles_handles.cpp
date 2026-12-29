// @decomp-flags /fp:precise
// Source Engine particles: exact entity handle predicates and weapon slot accessors.
#include "tier0/platform.h"

namespace AgW4lParticlesExact
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8  pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct EntBcfVtbl
{
    u8 m_pad00[0x5D0];
    s32 (*GetMask)(void* self); // +0x5D0
};

struct EntBcf
{
    EntBcfVtbl* vtbl;
};

struct HandleList_b5
{
    u8 pad00[0x08];
    u32 m_hA[9]; // +0x08..+0x2b
    u32 m_hB[6]; // +0x2c..+0x43
};

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    extern u32 g_nOffset_142386148;
    void sub_140c422b0(void* self, void* a, void* b, s32 mask, void* self2, s32 flag, void* out);
}

struct CHandle_w4l
{
    u32 v;
    __forceinline u8* Get() const
    {
        if (v == 0xFFFFFFFFu)
            return nullptr;
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(v)];
        if (info->m_nSerial == static_cast<s32>(v >> 16))
            return info->m_pEntity;
        return nullptr;
    }
};

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4lParticlesExact

using namespace AgW4lParticlesExact;

// @decomp va=0x140bcfa40 symbol=EntBcf_Check_140BCFA40 status=cleaned name=sub_140bcfa40 subsys=particles
extern "C" DECOMP_NOINLINE bool EntBcf_Check_140BCFA40(EntBcf* self, u8* arg)
{
    if (arg[0x38])
        return false;
    u8 out[0x180];
    sub_140c422b0(self, arg + 0x10, arg + 0x10, self->vtbl->GetMask(self), self, 8, out);
    return out[0x39] == 0;
}

// @decomp va=0x140bf8ad0 symbol=GetSubEntIfActive_140BF8AD0 status=cleaned name=sub_140bf8ad0 subsys=particles
extern "C" DECOMP_NOINLINE u8* GetSubEntIfActive_140BF8AD0(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x679C);
    if (ResolveHandle(h) && self[0x67B8])
        return ResolveHandle(h);
    return nullptr;
}

// @decomp va=0x140b51f80 symbol=HandleList_Contains_140B51F80 status=cleaned name=sub_140b51f80 subsys=particles
extern "C" DECOMP_NOINLINE bool HandleList_Contains_140B51F80(HandleList_b5* self, u8* target)
{
    if (!target)
        return false;
    for (s32 i = 0; i < 9; ++i)
    {
        u8* ent = (static_cast<u32>(i) < 9) ? ResolveHandle(self->m_hA[i]) : nullptr;
        if (target == ent)
            return true;
    }
    for (s32 i = 0; i < 6; ++i)
    {
        u8* ent = (static_cast<u32>(i) < 6) ? ResolveHandle(self->m_hB[i]) : nullptr;
        if (target == ent)
            return true;
    }
    return false;
}

// @decomp va=0x140b53310 symbol=GetWeaponBySlot_140B53310 status=cleaned name=sub_140b53310 subsys=particles
extern "C" DECOMP_NOINLINE u8* GetWeaponBySlot_140B53310(u8* self, u32 slot)
{
    if (slot >= 2)
        return nullptr;
    u8 idx = self[static_cast<s64>(static_cast<s32>(slot)) + 0x16D8];
    if (idx == 0xFD || idx == 0xFF)
        return nullptr;
    using GetMgrFn = u8* (__fastcall*)(u8*);
    u8* mgr = reinterpret_cast<GetMgrFn>((*reinterpret_cast<void***>(self))[0xA60 / 8])(self);
    if (idx >= 9)
        return nullptr;
    return reinterpret_cast<CHandle_w4l*>(mgr + static_cast<s64>(static_cast<s8>(idx)) * 4 + 0x08)->Get();
}

// @decomp va=0x140b53440 symbol=GetOffhandBySlot_140B53440 status=cleaned name=sub_140b53440 subsys=particles
extern "C" DECOMP_NOINLINE u8* GetOffhandBySlot_140B53440(u8* self, s32 slot)
{
    u8 idx = self[static_cast<s64>(slot) + 0x16EE];
    if (idx == 0xFF)
        return nullptr;
    using GetMgrFn = u8* (__fastcall*)(u8*);
    u8* mgr = reinterpret_cast<GetMgrFn>((*reinterpret_cast<void***>(self))[0xA60 / 8])(self);
    if (idx >= 6)
        return nullptr;
    return reinterpret_cast<CHandle_w4l*>(mgr + static_cast<s64>(static_cast<s8>(idx)) * 4 + 0x2C)->Get();
}

// @decomp va=0x140bf3340 symbol=GetEntOrFallbackFloat_140BF3340 status=cleaned name=sub_140bf3340 subsys=particles
extern "C" DECOMP_NOINLINE f32 GetEntOrFallbackFloat_140BF3340(u8* self)
{
    if (self[0x6ECC])
    {
        u32 h = *reinterpret_cast<u32*>(self + 0x1714);
        if (ResolveHandle(h))
            return *reinterpret_cast<f32*>(ResolveHandle(h) + 0x1A10);
    }
    u8* sub = *reinterpret_cast<u8**>(self + 0x5F08);
    return *reinterpret_cast<f32*>(sub + g_nOffset_142386148);
}
