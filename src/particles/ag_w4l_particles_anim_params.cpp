// Source Engine particles: animation parameter lookup helpers.
#include "tier0/platform.h"

namespace AgW4lParticlesAnimParams
{
struct EntInfo_48
{
    void* m_pEntity;
    s32   m_nSerial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    s32 sub_140b62790(u8* self, const char* name);
    void sub_140c18ea0(void* ent, const char* name, s32 idx, u32* out);
    void sub_140c19110(const char* name, s32 idx, f32* out);
    void sub_140c18f50(void* ent, const char* name, s32 idx, f32* out);
}

static __forceinline void* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
static __forceinline void* ResolveHandleCheck(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4lParticlesAnimParams

using namespace AgW4lParticlesAnimParams;

// @decomp va=0x140b62a40 symbol=AnimParam_GetInt_140B62A40 status=cleaned name=sub_140b62a40 subsys=particles
extern "C" DECOMP_NOINLINE u32 AnimParam_GetInt_140B62A40(u8* self, const char* name)
{
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return 0;
    u32 val = 0;
    u32 h = *reinterpret_cast<u32*>(self + 0x49C);
    if (ResolveHandleCheck(h))
        sub_140c18ea0(ResolveHandleCheck(h), name, idx, &val);
    else
        sub_140c19110(name, idx, reinterpret_cast<f32*>(&val));
    return val;
}

// @decomp va=0x140b62af0 symbol=AnimParam_GetFloat_140B62AF0 status=cleaned name=sub_140b62af0 subsys=particles
extern "C" DECOMP_NOINLINE f32 AnimParam_GetFloat_140B62AF0(u8* self, const char* name)
{
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return 0.0f;
    f32 val = 0.0f;
    u32 h = *reinterpret_cast<u32*>(self + 0x49C);
    if (ResolveHandleCheck(h))
        sub_140c18f50(ResolveHandleCheck(h), name, idx, &val);
    else
        sub_140c19110(name, idx, &val);
    return val;
}
