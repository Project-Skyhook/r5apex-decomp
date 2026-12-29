#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Squirrel native adapters for HUD element methods (remove slot 1 + dispatch)
// ---------------------------------------------------------------------------

namespace HudElemMethodAdapters
{

struct SQRefCounted
{
    virtual void _r0() = 0;
    virtual void Release() = 0; // +0x08
    u32          m_uiRef;       // +0x08 (including vtbl ptr)
};

struct SQObject
{
    u32 m_nType;     // +0x00
    u32 m_nPad;      // +0x04
    union
    {
        SQRefCounted* m_pRefCounted;
        u64           m_nRaw;
    };               // +0x08
};

struct SQSharedState
{
    u8    pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8    pad_4430[0x08];
    s32   m_nErrorFlag;    // +0x4438
};

struct SQVM
{
    u8             pad_00[0x54];
    s32            m_nStackBase;   // +0x54
    SQObject*      m_pStackBase;   // +0x58
    SQSharedState* m_pSharedState; // +0x60
    u8             pad_68[0x10];
    s32            m_nTop;         // +0x78
    u8             pad_7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

static FORCEINLINE void SQ_Release(SQRefCounted* p)
{
    if (--p->m_uiRef == 0)
        p->Release();
}

static FORCEINLINE void SQ_Assign(SQObject& dst, const SQObject& src)
{
    if (src.m_nType & 0x08000000u)
        ++src.m_pRefCounted->m_uiRef;
    u32 oldType = dst.m_nType;
    if (oldType & 0x08000000u)
    {
        SQRefCounted* oldObj = dst.m_pRefCounted;
        dst = src;
        SQ_Release(oldObj);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE void SQ_SetNull(SQObject& dst)
{
    if (dst.m_nType & 0x08000000u)
    {
        SQRefCounted* oldObj = dst.m_pRefCounted;
        dst.m_nType = 0x01000001u;
        dst.m_nPad = 0;
        dst.m_pRefCounted = nullptr;
        SQ_Release(oldObj);
    }
    else
    {
        dst.m_nType = 0x01000001u;
        dst.m_nPad = 0;
        dst.m_pRefCounted = nullptr;
    }
}

static FORCEINLINE void SQ_RemoveArg1(SQVM* vm)
{
    s32 idx = vm->m_nStackBase + 1;
    s32 top = vm->m_nTop;
    for (s32 i = idx; i < top; i = idx)
    {
        idx = i + 1;
        SQObject* stack = vm->m_pStack;
        SQ_Assign(stack[static_cast<u32>(i)], stack[static_cast<u32>(idx)]);
        top = vm->m_nTop;
    }
    SQ_SetNull(vm->m_pStack[static_cast<u32>(top)]);
    --vm->m_nTop;
}

} // namespace HudElemMethodAdapters

using namespace HudElemMethodAdapters;

extern "C"
{
    extern u8 g_HudElemTypeTag_hma[];
    void* SQ_GetInstanceUp_hma(SQVM* vm, SQObject* obj, void* typeTag);
    void  SQ_LogError_hma(const char* msg);
    void  SQ_OnError_hma(void* handler, SQVM* vm);

    s32 HudElemMethod_0(void* elem, SQVM* vm);
    s32 HudElemMethod_1(void* elem, SQVM* vm);
    s32 HudElemMethod_2(void* elem, SQVM* vm);
    s32 HudElemMethod_3(void* elem, SQVM* vm);
    s32 HudElemMethod_4(void* elem, SQVM* vm);
    s32 HudElemMethod_5(void* elem, SQVM* vm);
    s32 HudElemMethod_6(void* elem, SQVM* vm);
    s32 HudElemMethod_7(void* elem, SQVM* vm);
    s32 HudElemMethod_8(void* elem, SQVM* vm);
    s32 HudElemMethod_9(void* elem, SQVM* vm);
    s32 HudElemMethod_10(void* elem, SQVM* vm);
    s32 HudElemMethod_11(void* elem, SQVM* vm);
    s32 HudElemMethod_12(void* elem, SQVM* vm);
    s32 HudElemFlagMethod_0(void* elem, SQVM* vm, bool flag);
    s32 HudElemFlagMethod_1(void* elem, SQVM* vm, bool flag);
}

template <s32 (*Fn)(void*, SQVM*, bool), bool Flag>
static __forceinline s32 HudElemFlagAdapter(SQVM* vm)
{
    SQObject obj = vm->m_pStackBase[1];
    void* elem = SQ_GetInstanceUp_hma(vm, &obj, g_HudElemTypeTag_hma);
    s32 ret;
    if (!elem)
    {
        SQ_LogError_hma("HUD element adapter: invalid instance");
        ret = -1;
    }
    else
    {
        SQ_RemoveArg1(vm);
        ret = Fn(elem, vm, Flag);
    }
    SQSharedState* ss = vm->m_pSharedState;
    if (ss->m_nErrorFlag)
    {
        SQ_OnError_hma(ss->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

template <s32 (*Fn)(void*, SQVM*)>
static __forceinline s32 HudElemAdapter(SQVM* vm)
{
    SQObject obj = vm->m_pStackBase[1];
    void* elem = SQ_GetInstanceUp_hma(vm, &obj, g_HudElemTypeTag_hma);
    s32 ret;
    if (!elem)
    {
        SQ_LogError_hma("HUD element adapter: invalid instance");
        ret = -1;
    }
    else
    {
        SQ_RemoveArg1(vm);
        ret = Fn(elem, vm);
    }
    SQSharedState* ss = vm->m_pSharedState;
    if (ss->m_nErrorFlag)
    {
        SQ_OnError_hma(ss->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x1409b3240 symbol=SQ_HudElemMethodAdapter_0 status=cleaned name=SQ_HudElemMethodAdapter_0 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_0(SQVM* vm) { return HudElemAdapter<HudElemMethod_0>(vm); }
// @decomp va=0x1409b3380 symbol=SQ_HudElemMethodAdapter_1 status=cleaned name=SQ_HudElemMethodAdapter_1 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_1(SQVM* vm) { return HudElemAdapter<HudElemMethod_1>(vm); }
// @decomp va=0x1409b34c0 symbol=SQ_HudElemMethodAdapter_2 status=cleaned name=SQ_HudElemMethodAdapter_2 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_2(SQVM* vm) { return HudElemAdapter<HudElemMethod_2>(vm); }
// @decomp va=0x1409b3600 symbol=SQ_HudElemMethodAdapter_3 status=cleaned name=SQ_HudElemMethodAdapter_3 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_3(SQVM* vm) { return HudElemAdapter<HudElemMethod_3>(vm); }
// @decomp va=0x1409b3740 symbol=SQ_HudElemMethodAdapter_4 status=cleaned name=SQ_HudElemMethodAdapter_4 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_4(SQVM* vm) { return HudElemAdapter<HudElemMethod_4>(vm); }
// @decomp va=0x1409b3950 symbol=SQ_HudElemMethodAdapter_5 status=cleaned name=SQ_HudElemMethodAdapter_5 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_5(SQVM* vm) { return HudElemAdapter<HudElemMethod_5>(vm); }
// @decomp va=0x1409b3a90 symbol=SQ_HudElemMethodAdapter_6 status=cleaned name=SQ_HudElemMethodAdapter_6 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_6(SQVM* vm) { return HudElemAdapter<HudElemMethod_6>(vm); }
// @decomp va=0x1409b3bd0 symbol=SQ_HudElemMethodAdapter_7 status=cleaned name=SQ_HudElemMethodAdapter_7 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_7(SQVM* vm) { return HudElemAdapter<HudElemMethod_7>(vm); }
// @decomp va=0x1409b3d10 symbol=SQ_HudElemMethodAdapter_8 status=cleaned name=SQ_HudElemMethodAdapter_8 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_8(SQVM* vm) { return HudElemAdapter<HudElemMethod_8>(vm); }
// @decomp va=0x1409b3e50 symbol=SQ_HudElemMethodAdapter_9 status=cleaned name=SQ_HudElemMethodAdapter_9 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_9(SQVM* vm) { return HudElemAdapter<HudElemMethod_9>(vm); }
// @decomp va=0x1409b3f90 symbol=SQ_HudElemMethodAdapter_10 status=cleaned name=SQ_HudElemMethodAdapter_10 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_10(SQVM* vm) { return HudElemAdapter<HudElemMethod_10>(vm); }
// @decomp va=0x1409b40d0 symbol=SQ_HudElemMethodAdapter_11 status=cleaned name=SQ_HudElemMethodAdapter_11 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_11(SQVM* vm) { return HudElemAdapter<HudElemMethod_11>(vm); }
// @decomp va=0x1409b4210 symbol=SQ_HudElemMethodAdapter_12 status=cleaned name=SQ_HudElemMethodAdapter_12 subsys=hud_and_rui
extern "C" s32 SQ_HudElemMethodAdapter_12(SQVM* vm) { return HudElemAdapter<HudElemMethod_12>(vm); }
// @decomp va=0x1409b2d20 symbol=SQ_HudElemFlagAdapter_False status=cleaned name=SQ_HudElemFlagAdapter_False subsys=hud_and_rui
extern "C" s32 SQ_HudElemFlagAdapter_False(SQVM* vm) { return HudElemFlagAdapter<HudElemFlagMethod_0, false>(vm); }
// @decomp va=0x1409b2e60 symbol=SQ_HudElemFlagAdapter_True status=cleaned name=SQ_HudElemFlagAdapter_True subsys=hud_and_rui
extern "C" s32 SQ_HudElemFlagAdapter_True(SQVM* vm) { return HudElemFlagAdapter<HudElemFlagMethod_1, true>(vm); }
