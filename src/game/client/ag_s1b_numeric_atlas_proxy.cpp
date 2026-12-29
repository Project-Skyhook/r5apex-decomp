// CNumericCounterAtlasFrameProxy Init and OnBind routines.
#include "tier0/platform.h"

namespace NumericCounterAtlasFrameProxyImpl
{
struct KeyValues;

struct ProxyInput
{
    u8 m_pad00[0x18];
};

struct CNumericCounterAtlasFrameProxy
{
    void* vtbl;              // +0x00
    ProxyInput m_Value;      // +0x08
    ProxyInput m_DigitIndex; // +0x20
    ProxyInput m_ResultVar;  // +0x38
};

extern "C" bool ProxyInput_Init_1406E74C0(
    ProxyInput* input, void* mat, KeyValues* kv, const char* keyName, bool allowConst, float defVal);
extern "C" float ProxyInput_GetFloat_1406E76A0(ProxyInput* input);
extern "C" void ProxyInput_SetFloat_1406E7720(ProxyInput* input, float val);
} // namespace NumericCounterAtlasFrameProxyImpl

using namespace NumericCounterAtlasFrameProxyImpl;

// @decomp va=0x14073a680 symbol=NumericCounterAtlasFrameProxy_Init_14073A680 status=cleaned name=CNumericCounterAtlasFrameProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool NumericCounterAtlasFrameProxy_Init_14073A680(
    CNumericCounterAtlasFrameProxy* self, void* mat, KeyValues* kv)
{
    if (!ProxyInput_Init_1406E74C0(&self->m_Value, mat, kv, "value", true, 0.0f))
        return false;
    if (!ProxyInput_Init_1406E74C0(&self->m_DigitIndex, mat, kv, "digitIndex", true, 0.0f))
        return false;
    if (!ProxyInput_Init_1406E74C0(&self->m_ResultVar, mat, kv, "resultAtlasFrameIndexVar", false, 0.0f))
        return false;
    return true;
}

// @decomp va=0x14073a730 symbol=NumericCounterAtlasFrameProxy_OnBind_14073A730 status=cleaned name=CNumericCounterAtlasFrameProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void NumericCounterAtlasFrameProxy_OnBind_14073A730(CNumericCounterAtlasFrameProxy* self)
{
    s32 value = static_cast<s32>(ProxyInput_GetFloat_1406E76A0(&self->m_Value));
    s32 digitIndex = static_cast<s32>(ProxyInput_GetFloat_1406E76A0(&self->m_DigitIndex));

    s32 divisor = 1;
    for (s32 i = 0; i < digitIndex; ++i)
        divisor *= 10;

    s32 frame;
    if (value < divisor && digitIndex > 0)
        frame = 0;
    else
        frame = (value / divisor) % 10 + 1;

    ProxyInput_SetFloat_1406E7720(&self->m_ResultVar, static_cast<float>(frame));
}
