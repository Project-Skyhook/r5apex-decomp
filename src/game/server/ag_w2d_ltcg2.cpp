// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Wave 2D LTCG Batch 2: exact matches using dead-stack-arg callee wrappers.

#include "tier0/platform.h"

namespace AgW2DLtcg2
{

struct RateEntry
{
    u8 pad[0x30];
};

struct TriggerWindEnt
{
    u8 pad00[0xb11];
    u8 m_bUseNew;
    u8 m_filterFlag;
    u8 padB13[0x05];
    u8 m_filterSub[0x08];
    s32 m_nSpeed;
};

extern "C"
{
    extern u8 g_bRatingsStarted_14D4ECC63;
    extern u8* g_pOwnerCheck_14D4ECCC8;
    extern void* g_pLazyObj_14D4ECAF0;
    extern u8 g_LazyInitKey_141513790[];

    void Warning_1408DDB70(const char* fmt, ...);
    void RatePrepare_140E16EB0(u8* self);
    void CalcAbsOrigin_140D00790(u8* self);
    float __ext_RateSelect_140E185E0(RateEntry* entry, const void* pos, s32 a, s32 b, bool isOwner, float f);
    void __ext_AttachEntityData_140E389F0(u8* self, u8* data);
    void SqRaiseError_141055B50(u8* stack, u8* vm);
    void LazyInitObj_140464C60(void* key);
    void __ext_LazyObjCall_1401F9620(void* obj, s32 a, s32 b);
    s32 Atoi_1411ADD80(const char* s);
    bool BaseKeyValue_140B5B2E0(void* self, const char* key, const char* val);
    bool __ext_TriggerFilterKeyValue_140E240E0(void* sub, void* pFlag, const char* key, const char* val);
}

static DECOMP_NOINLINE s32 StrCmpI_Stub(const char* s1, const char* s2)
{
    while (true)
    {
        u32 c1 = static_cast<u8>(*s1);
        u32 c2 = static_cast<u8>(*s2);
        if (c1 != c2)
        {
            if (c2 == 0)
                return static_cast<s32>(c1 - c2);
            u32 l1 = (c1 - 0x41u <= 0x19u) ? (c1 + 0x20u) : c1;
            u32 l2 = (c2 - 0x41u <= 0x19u) ? (c2 + 0x20u) : c2;
            if (l1 != l2)
                return static_cast<s32>(l1 - l2);
        }
        else if (c1 == 0)
        {
            return 0;
        }
        ++s1;
        ++s2;
    }
}

static DECOMP_NOINLINE void LazyObjCall_1401F9620(void* obj, s32 a, s32 b, s32 unused4, s32 unused5)
{
    (void)unused4;
    (void)unused5;
    __ext_LazyObjCall_1401F9620(obj, a, b);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_LazyObjCall_1401F9620(void* o, s32 a, s32 b, s32 u4, s32 u5)
{
    LazyObjCall_1401F9620(o, a, b, u4, u5);
}

static DECOMP_NOINLINE bool TriggerFilterKeyValue_140E240E0(void* sub, void* pFlag, const char* key, const char* val, s32 unused5)
{
    (void)unused5;
    return __ext_TriggerFilterKeyValue_140E240E0(sub, pFlag, key, val);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE bool __keep_TriggerFilterKeyValue_140E240E0(void* s, void* f, const char* k, const char* v, s32 u5)
{
    return TriggerFilterKeyValue_140E240E0(s, f, k, v, u5);
}

static DECOMP_NOINLINE float RateSelect_140E185E0(RateEntry* entry, const void* pos, s32 a, s32 b, bool isOwner, float f, s32 unused7)
{
    (void)unused7;
    return __ext_RateSelect_140E185E0(entry, pos, a, b, isOwner, f);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE float __keep_RateSelect_140E185E0(RateEntry* e, const void* p, s32 a, s32 b, bool o, float f, s32 u7)
{
    return RateSelect_140E185E0(e, p, a, b, o, f, u7);
}

static DECOMP_NOINLINE void AttachEntityData_140E389F0(u8* self, u8* data, s32 unused3, s32 unused4, s32 unused5)
{
    (void)unused3;
    (void)unused4;
    (void)unused5;
    __ext_AttachEntityData_140E389F0(self, data);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_AttachEntityData_140E389F0(u8* s, u8* d, s32 u3, s32 u4, s32 u5)
{
    AttachEntityData_140E389F0(s, d, u3, u4, u5);
}

// @decomp va=0x140e187d0 size=176 status=cleaned symbol=RatePos_140E187D0
extern "C" DECOMP_NOINLINE void RatePos_140E187D0(u8* self, s32 a, s32 b, float f)
{
    if (!g_bRatingsStarted_14D4ECC63)
        Warning_1408DDB70("Must start ratings");
    RatePrepare_140E16EB0(self);
    RateEntry* entry = reinterpret_cast<RateEntry*>(self + 0xB50) + b;
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    bool isOwner = (g_pOwnerCheck_14D4ECCC8 == self);
    *reinterpret_cast<float*>(self + 0xB3C) = RateSelect_140E185E0(entry, self + 0x450, a, b, isOwner, f, 0);
}

// @decomp va=0x140c84ba0 size=73 status=cleaned symbol=SQ_AttachEntityData_140C84BA0
extern "C" DECOMP_NOINLINE s32 SQ_AttachEntityData_140C84BA0(u8* vm)
{
    u8* data = *reinterpret_cast<u8**>(*reinterpret_cast<u8**>(vm + 0x58) + 0x18) + 0x40;
    AttachEntityData_140E389F0(vm, data, 0, 0, 0);
    u8* owner = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(owner + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(owner + 0x4428), vm);
    return -1;
}

// @decomp va=0x140d5fd60 size=66 status=cleaned symbol=LazyCallObj_140D5FD60
extern "C" DECOMP_NOINLINE void LazyCallObj_140D5FD60(s32 a, s32 b)
{
    if (!g_pLazyObj_14D4ECAF0)
        LazyInitObj_140464C60(g_LazyInitKey_141513790);
    LazyObjCall_1401F9620(g_pLazyObj_14D4ECAF0, a, b, 0, 0);
}

// @decomp va=0x140e305f0 size=189 status=cleaned symbol=CTriggerWind_vfunc_27_140E305F0
extern "C" DECOMP_NOINLINE bool CTriggerWind_vfunc_27_140E305F0(TriggerWindEnt* self, const char* key, const char* val)
{
    if (StrCmpI_Stub(key, "Speed") == 0)
    {
        self->m_nSpeed = Atoi_1411ADD80(val);
    }
    else if (StrCmpI_Stub(key, "triggerFilterUseNew") == 0)
    {
        self->m_bUseNew = Atoi_1411ADD80(val) != 0;
    }
    else
    {
        if (TriggerFilterKeyValue_140E240E0(self->m_filterSub, &self->m_filterFlag, key, val, 0))
            return true;
        return BaseKeyValue_140B5B2E0(self, key, val);
    }
    return true;
}

} // namespace AgW2DLtcg2
