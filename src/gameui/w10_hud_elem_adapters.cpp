#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Entity handle Squirrel native adapter trampolines
// ---------------------------------------------------------------------------

namespace W10HudAdapt
{

struct SQSharedState
{
    u8    pad_00[0x4050];
    u8    m_FreeList[0x3d8];
    void* m_pErrorHandler; // +0x4428
    u8    pad_4430[0x08];
    s32   m_nErrorFlag;    // +0x4438
};

struct SQVM
{
    u8             pad_00[0x60];
    SQSharedState* m_pSharedState;   // +0x60
};

struct SQTempHandle
{
    u64 m_pData;   // +0x00
    u32 m_nPad;    // +0x08
    u16 m_nFlags;  // +0x0c
    u16 m_nTag;    // +0x0e
};

} // namespace W10HudAdapt

using namespace W10HudAdapt;

extern "C"
{
    void  w10ha_on_error(void* handler, SQVM* vm);
    bool  w10ha_getentity(SQVM* vm, void** outEnt);
    void  w10ha_push_handle(SQVM* vm, SQTempHandle* h);
    void  w10ha_release_ref(void* pool, void* obj);
    void  w10ha_free(void* p, u64 size);

    SQTempHandle* w10ha_ent_14097f120(void* ent, SQTempHandle* out);
    SQTempHandle* w10ha_ent_14097f380(void* ent, SQTempHandle* out);
    SQTempHandle* w10ha_ent_140982910(void* ent, SQTempHandle* out);
}

static __forceinline void w10ha_push_ret(SQVM* vm, SQTempHandle val)
{
    w10ha_push_handle(vm, &val);
    if (val.m_nTag == 0x23)
    {
        u32* pRef = reinterpret_cast<u32*>(val.m_pData);
        if (pRef && (val.m_nFlags & 2))
        {
            if (*pRef & 0x08000000u)
                w10ha_release_ref(vm->m_pSharedState->m_FreeList, pRef);
            if (val.m_nFlags & 1)
                w10ha_free(pRef, 8);
        }
    }
}

template <SQTempHandle* (*Fn)(void*, SQTempHandle*)>
static __forceinline s32 w10ha_ent_handle_adapter(SQVM* vm)
{
    void* ent;
    if (!w10ha_getentity(vm, &ent))
        return -1;
    SQTempHandle buf;
    w10ha_push_ret(vm, *Fn(ent, &buf));
    SQSharedState* ss = vm->m_pSharedState;
    if (!ss->m_nErrorFlag)
        return 1;
    w10ha_on_error(ss->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409bf430 symbol=SQ_EntHandleAdapter_1409bf430 status=matched name=SQ_EntHandleAdapter_1409bf430 subsys=hud_and_rui
extern "C" s32 SQ_EntHandleAdapter_1409bf430(SQVM* vm) { return w10ha_ent_handle_adapter<w10ha_ent_14097f120>(vm); }
// @decomp va=0x1409bf5f0 symbol=SQ_EntHandleAdapter_1409bf5f0 status=matched name=SQ_EntHandleAdapter_1409bf5f0 subsys=hud_and_rui
extern "C" s32 SQ_EntHandleAdapter_1409bf5f0(SQVM* vm) { return w10ha_ent_handle_adapter<w10ha_ent_14097f380>(vm); }
// @decomp va=0x1409bf6c0 symbol=SQ_EntHandleAdapter_1409bf6c0 status=matched name=SQ_EntHandleAdapter_1409bf6c0 subsys=hud_and_rui
extern "C" s32 SQ_EntHandleAdapter_1409bf6c0(SQVM* vm) { return w10ha_ent_handle_adapter<w10ha_ent_140982910>(vm); }
