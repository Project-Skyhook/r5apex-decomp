// ADSFOVTargetProxy::Init material proxy initialization.
#include "tier0/platform.h"

namespace ADSFOVTargetProxyImpl
{
struct KeyValues
{
    u8 m_pad00[0x08];
    const char* m_sValue; // +0x08
    void* m_wsValue;      // +0x10
    s32 m_iValue;         // +0x18
    u8 m_pad1C[0x0C];
    s8 m_iDataType;       // +0x28
};

struct CADSFOVTargetProxy
{
    u8 m_pad00[0x20];
    float m_flRange; // +0x20
    bool m_bInvert;  // +0x24
    u8 m_pad25[0x03];
    float m_flScale; // +0x28
};

extern "C" bool ProxyBase_Init_1406E7910(CADSFOVTargetProxy* self, void* mat, KeyValues* kv);
extern "C" float KV_GetFloat_140474A20(KeyValues* kv, const char* key, float defVal);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* key, bool create);
extern "C" s32 atoi_1411ADD80(const char* s);
extern "C" s32 wtoi_1411ADD54(const void* ws);

static DECOMP_FORCEINLINE s32 KV_GetInt(KeyValues* kv, const char* key, s32 defVal)
{
    KeyValues* dat = KV_FindKey_1404744E0(kv, key, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return atoi_1411ADD80(dat->m_sValue);
        case 3:
            return static_cast<s32>(*reinterpret_cast<float*>(&dat->m_iValue));
        case 5:
            return wtoi_1411ADD54(dat->m_wsValue);
        case 7:
            return defVal;
        default:
            return dat->m_iValue;
        }
    }
    return defVal;
}
} // namespace ADSFOVTargetProxyImpl

using namespace ADSFOVTargetProxyImpl;

// @decomp va=0x14073c680 symbol=ADSFOVTargetProxy_Init_14073C680 status=cleaned name=ADSFOVTargetProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool ADSFOVTargetProxy_Init_14073C680(CADSFOVTargetProxy* self, void* mat, KeyValues* kv)
{
    if (!ProxyBase_Init_1406E7910(self, mat, kv))
        return false;

    self->m_flRange = KV_GetFloat_140474A20(kv, "range", 5.0f);
    self->m_bInvert = KV_GetInt(kv, "invert", 0) != 0;
    self->m_flScale = KV_GetFloat_140474A20(kv, "scale", 1.0f);
    return true;
}
