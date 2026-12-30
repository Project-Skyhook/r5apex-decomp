// @decomp-ltcg
#include "tier0/platform.h"

struct SendPropObjS {
    s32 m_Type, m_nBits;
    u8 pad08[8];
    float m_fLowValue, m_fHighValue;
    u8 pad18[0x10];
    s32 m_ElementStride, m_nElements;
    u8 pad30[0x10];
    const char* m_pVarName;
    s32 m_Offset; u8 pad4c[4];
    float m_fHighLowMul;
    u8 m_nPriority; u8 pad55[3];
    s32 m_Flags; u8 pad5c[4];
    void* m_ProxyFn;
    u8 pad68[0x10];
    s32 m_nParam; u8 pad7c[4];
    s32 m_nExtra;
};
extern "C" {
    void* Memset_14119FFD0(void* dst, s32 val, size_t n);
}

#include "sendprop_range.h"

#pragma float_control(precise, on)
extern "C" void DefaultProxy_14034F6A0();
static __forceinline void InitFloatCommon(SendPropObjS* p, float lo, float hi, s32 flags, s32 nBits)
{
    p->m_fLowValue = lo;
    p->m_fHighValue = hi;
    SendProxy_AdjustRange(&p->m_fLowValue, &p->m_fHighValue, flags, nBits);
    double range = (double)(p->m_fHighValue - p->m_fLowValue);
    u32 maxVal = (p->m_nBits == 32) ? 0xfffffffeu : ((1u << p->m_nBits) - 1u);
    float mul = (float)((double)maxVal / range);
    if (range < 0.001)
        mul = (float)maxVal;
    p->m_fHighLowMul = mul;
}

static __forceinline void SendProp_Construct(SendPropObjS* p, s32 type)
{
    Memset_14119FFD0(p, 0, 0x80);
    p->m_ElementStride = 1;
    p->m_nElements = -1;
    p->m_nPriority = 0x80;
    p->m_nExtra = -1;
    p->m_Type = type;
}

// @decomp va=0x14034fec0 symbol=SendProp_InitAngle status=cleaned name=sub_14034fec0 subsys=network
extern "C" DECOMP_NOINLINE SendPropObjS* SendProp_InitAngle(SendPropObjS* p, const char* name, s32 param, s32 offset, s32 nBits, s32 flags, void* proxyFn, u8 priority)
{
    SendProp_Construct(p, 2);
    if (nBits == 32)
        flags |= 4;
    flags |= 0x40008;
    p->m_Flags = flags;
    p->m_pVarName = name;
    p->m_nParam = param;
    p->m_Offset = offset;
    p->m_nBits = nBits;
    InitFloatCommon(p, 0.0f, 360.0f, flags, nBits);
    p->m_ProxyFn = proxyFn;
    p->m_nPriority = priority;
    return p;
}

// @decomp va=0x14034fa00 symbol=SendProp_InitFloat status=cleaned name=sub_14034fa00 subsys=network
extern "C" DECOMP_NOINLINE SendPropObjS* SendProp_InitFloat(SendPropObjS* p, const char* name, s32 param, s32 offset, s32 nBits, s32 flags, float lo, float hi, void* proxyFn, u8 priority)
{
    SendProp_Construct(p, 2);
    p->m_Flags = (nBits == 32) ? (flags | 4) : flags;
    p->m_pVarName = name;
    p->m_nParam = param;
    p->m_nBits = nBits;
    p->m_Offset = offset;
    InitFloatCommon(p, lo, hi, p->m_Flags, nBits);
    p->m_ProxyFn = proxyFn;
    p->m_nPriority = priority;
    if (!(p->m_Flags & 0x200) && (p->m_Flags & 0x1026))
        p->m_nBits = 0;
    return p;
}

// @decomp va=0x14034fb50 symbol=SendProp_InitLocalOrigin status=cleaned name=sub_14034fb50 subsys=network
extern "C" DECOMP_NOINLINE SendPropObjS* SendProp_InitLocalOrigin(SendPropObjS* p, void* unused, s32 param, s32 offset, s32 nBits, s32 flags, float lo, float hi, void* proxyFn, u8 priority)
{
    SendProp_Construct(p, 3);
    p->m_pVarName = "m_localOrigin";
    p->m_nParam = param;
    p->m_nBits = nBits;
    p->m_Offset = offset;
    p->m_Flags = flags;
    InitFloatCommon(p, lo, hi, p->m_Flags, nBits);
    p->m_ProxyFn = proxyFn;
    p->m_nPriority = priority;
    if (!(p->m_Flags & 0x200) && (p->m_Flags & 0x1026))
        p->m_nBits = 0;
    return p;
}

// @decomp va=0x14034fdb0 symbol=Net_InitAngleFieldDesc status=cleaned name=sub_14034fdb0 subsys=network
extern "C" DECOMP_NOINLINE SendPropObjS* Net_InitAngleFieldDesc(SendPropObjS* p, const char* name, s32 offset, s32 unusedArg4, s32 bits, s32 flags, s32 unusedArg7, u8 byte54)
{
    SendProp_Construct(p, 1);
    p->m_pVarName = name;
    p->m_nParam = offset;
    p->m_nBits = bits;
    p->m_Flags = flags | 8;
    p->m_Offset = 4;
    InitFloatCommon(p, 0.0f, 360.0f, p->m_Flags, bits);
    p->m_ProxyFn = reinterpret_cast<void*>(&DefaultProxy_14034F6A0);
    p->m_nPriority = byte54;
    return p;
}

// @decomp va=0x14034fc80 symbol=Net_InitFloatFieldDesc status=cleaned name=sub_14034fc80 subsys=network
extern "C" DECOMP_NOINLINE SendPropObjS* Net_InitFloatFieldDesc(SendPropObjS* p, const char* name, s32 offset, s32 field48, s32 unused5, s32 unused6, float minV, float maxV, s32 unused9, u8 byte54)
{
    SendProp_Construct(p, 6);
    p->m_pVarName = name;
    p->m_nParam = offset;
    p->m_nBits = 32;
    p->m_Offset = field48;
    p->m_Flags = 4;
    InitFloatCommon(p, minV, maxV, 4, 32);
    p->m_ProxyFn = nullptr;
    p->m_nPriority = byte54;
    if (p->m_Flags & 0x1026)
        p->m_nBits = 0;
    return p;
}

#pragma float_control(precise, off)
