#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Squirrel native adapters for HUD element methods (remove slot 1 + dispatch)
// ---------------------------------------------------------------------------

namespace W11HudAdapt
{

struct SQRefCounted
{
    virtual void _r0() = 0;
    virtual void Release() = 0; // +0x08
    u32          m_uiRef;       // +0x08 (offset 0x08 including vtbl ptr)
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

static FORCEINLINE void sq_release(SQRefCounted* p)
{
    if (--p->m_uiRef == 0)
        p->Release();
}

static FORCEINLINE void sq_assign(SQObject& dst, const SQObject& src)
{
    if (src.m_nType & 0x08000000u)
        ++src.m_pRefCounted->m_uiRef;
    u32 oldType = dst.m_nType;
    if (oldType & 0x08000000u)
    {
        SQRefCounted* oldObj = dst.m_pRefCounted;
        dst = src;
        sq_release(oldObj);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE void sq_null(SQObject& dst)
{
    if (dst.m_nType & 0x08000000u)
    {
        SQRefCounted* oldObj = dst.m_pRefCounted;
        dst.m_nType = 0x01000001u;
        dst.m_nPad = 0;
        dst.m_pRefCounted = nullptr;
        sq_release(oldObj);
    }
    else
    {
        dst.m_nType = 0x01000001u;
        dst.m_nPad = 0;
        dst.m_pRefCounted = nullptr;
    }
}

static FORCEINLINE void sq_remove_arg1(SQVM* vm)
{
    s32 idx = vm->m_nStackBase + 1;
    s32 top = vm->m_nTop;
    for (s32 i = idx; i < top; i = idx)
    {
        idx = i + 1;
        SQObject* stack = vm->m_pStack;
        sq_assign(stack[static_cast<u32>(i)], stack[static_cast<u32>(idx)]);
        top = vm->m_nTop;
    }
    sq_null(vm->m_pStack[static_cast<u32>(top)]);
    --vm->m_nTop;
}

} // namespace W11HudAdapt

using namespace W11HudAdapt;

extern "C"
{
    extern u8 g_w11ha_type_tag[];
    void* w11ha_get_instance_up(SQVM* vm, SQObject* obj, void* typeTag);
    void  w11ha_log_err(const char* msg);
    void  w11ha_on_error(void* handler, SQVM* vm);

    s32 w11ha_fn_140985250(void* elem, SQVM* vm);
    s32 w11ha_fn_1(void* elem, SQVM* vm);
    s32 w11ha_fn_2(void* elem, SQVM* vm);
    s32 w11ha_fn_3(void* elem, SQVM* vm);
    s32 w11ha_fn_4(void* elem, SQVM* vm);
    s32 w11ha_fn_5(void* elem, SQVM* vm);
    s32 w11ha_fn_6(void* elem, SQVM* vm);
    s32 w11ha_fn_7(void* elem, SQVM* vm);
    s32 w11ha_fn_8(void* elem, SQVM* vm);
    s32 w11ha_fn_9(void* elem, SQVM* vm);
    s32 w11ha_fn_10(void* elem, SQVM* vm);
    s32 w11ha_fn_11(void* elem, SQVM* vm);
    s32 w11ha_fn_12(void* elem, SQVM* vm);
    s32 w11ha_fn3_0(void* elem, SQVM* vm, bool flag);
    s32 w11ha_fn3_1(void* elem, SQVM* vm, bool flag);
}

template <s32 (*Fn)(void*, SQVM*, bool), bool Flag>
static __forceinline s32 w11ha_adapter3(SQVM* vm)
{
    SQObject obj = vm->m_pStackBase[1];
    void* elem = w11ha_get_instance_up(vm, &obj, g_w11ha_type_tag);
    s32 ret;
    if (!elem)
    {
        w11ha_log_err("HUD element adapter: invalid instance");
        ret = -1;
    }
    else
    {
        sq_remove_arg1(vm);
        ret = Fn(elem, vm, Flag);
    }
    SQSharedState* ss = vm->m_pSharedState;
    if (ss->m_nErrorFlag)
    {
        w11ha_on_error(ss->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

template <s32 (*Fn)(void*, SQVM*)>
static __forceinline s32 w11ha_adapter(SQVM* vm)
{
    SQObject obj = vm->m_pStackBase[1];
    void* elem = w11ha_get_instance_up(vm, &obj, g_w11ha_type_tag);
    s32 ret;
    if (!elem)
    {
        w11ha_log_err("HUD element adapter: invalid instance");
        ret = -1;
    }
    else
    {
        sq_remove_arg1(vm);
        ret = Fn(elem, vm);
    }
    SQSharedState* ss = vm->m_pSharedState;
    if (ss->m_nErrorFlag)
    {
        w11ha_on_error(ss->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x1409b3240 symbol=SQ_HudElemAdapter_1409b3240 status=matched name=SQ_HudElemAdapter_1409b3240 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3240(SQVM* vm) { return w11ha_adapter<w11ha_fn_140985250>(vm); }
// @decomp va=0x1409b3380 symbol=SQ_HudElemAdapter_1409b3380 status=matched name=SQ_HudElemAdapter_1409b3380 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3380(SQVM* vm) { return w11ha_adapter<w11ha_fn_1>(vm); }
// @decomp va=0x1409b34c0 symbol=SQ_HudElemAdapter_1409b34c0 status=matched name=SQ_HudElemAdapter_1409b34c0 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b34c0(SQVM* vm) { return w11ha_adapter<w11ha_fn_2>(vm); }
// @decomp va=0x1409b3600 symbol=SQ_HudElemAdapter_1409b3600 status=matched name=SQ_HudElemAdapter_1409b3600 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3600(SQVM* vm) { return w11ha_adapter<w11ha_fn_3>(vm); }
// @decomp va=0x1409b3740 symbol=SQ_HudElemAdapter_1409b3740 status=matched name=SQ_HudElemAdapter_1409b3740 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3740(SQVM* vm) { return w11ha_adapter<w11ha_fn_4>(vm); }
// @decomp va=0x1409b3950 symbol=SQ_HudElemAdapter_1409b3950 status=matched name=SQ_HudElemAdapter_1409b3950 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3950(SQVM* vm) { return w11ha_adapter<w11ha_fn_5>(vm); }
// @decomp va=0x1409b3a90 symbol=SQ_HudElemAdapter_1409b3a90 status=matched name=SQ_HudElemAdapter_1409b3a90 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3a90(SQVM* vm) { return w11ha_adapter<w11ha_fn_6>(vm); }
// @decomp va=0x1409b3bd0 symbol=SQ_HudElemAdapter_1409b3bd0 status=matched name=SQ_HudElemAdapter_1409b3bd0 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3bd0(SQVM* vm) { return w11ha_adapter<w11ha_fn_7>(vm); }
// @decomp va=0x1409b3d10 symbol=SQ_HudElemAdapter_1409b3d10 status=matched name=SQ_HudElemAdapter_1409b3d10 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3d10(SQVM* vm) { return w11ha_adapter<w11ha_fn_8>(vm); }
// @decomp va=0x1409b3e50 symbol=SQ_HudElemAdapter_1409b3e50 status=matched name=SQ_HudElemAdapter_1409b3e50 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3e50(SQVM* vm) { return w11ha_adapter<w11ha_fn_9>(vm); }
// @decomp va=0x1409b3f90 symbol=SQ_HudElemAdapter_1409b3f90 status=matched name=SQ_HudElemAdapter_1409b3f90 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b3f90(SQVM* vm) { return w11ha_adapter<w11ha_fn_10>(vm); }
// @decomp va=0x1409b40d0 symbol=SQ_HudElemAdapter_1409b40d0 status=matched name=SQ_HudElemAdapter_1409b40d0 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b40d0(SQVM* vm) { return w11ha_adapter<w11ha_fn_11>(vm); }
// @decomp va=0x1409b4210 symbol=SQ_HudElemAdapter_1409b4210 status=matched name=SQ_HudElemAdapter_1409b4210 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter_1409b4210(SQVM* vm) { return w11ha_adapter<w11ha_fn_12>(vm); }
// @decomp va=0x1409b2d20 symbol=SQ_HudElemAdapter3_1409b2d20 status=matched name=SQ_HudElemAdapter3_1409b2d20 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter3_1409b2d20(SQVM* vm) { return w11ha_adapter3<w11ha_fn3_0, false>(vm); }
// @decomp va=0x1409b2e60 symbol=SQ_HudElemAdapter3_1409b2e60 status=matched name=SQ_HudElemAdapter3_1409b2e60 subsys=hud_and_rui
extern "C" s32 SQ_HudElemAdapter3_1409b2e60(SQVM* vm) { return w11ha_adapter3<w11ha_fn3_1, true>(vm); }
