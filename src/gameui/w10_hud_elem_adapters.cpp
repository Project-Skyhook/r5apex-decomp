#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD element Squirrel native adapters (return array handle of ints/pairs)
// ---------------------------------------------------------------------------

namespace HudElemHandleAdapters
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

} // namespace HudElemHandleAdapters

using namespace HudElemHandleAdapters;

extern "C"
{
    void  SQ_OnError_hea(void* handler, SQVM* vm);
    bool  SQ_GetEntity_hea(SQVM* vm, void** outEnt);
    void  SQ_PushHandle_hea(SQVM* vm, SQTempHandle* h);
    void  SQ_ReleaseRef_hea(void* pool, void* obj);
    void  SQ_Free_hea(void* p, u64 size);

    SQTempHandle* HudElement_GetSize_hea(void* ent, SQTempHandle* out);
    SQTempHandle* HudElement_GetPos_hea(void* ent, SQTempHandle* out);
    SQTempHandle* HudElement_Query_140982910(void* ent, SQTempHandle* out);
}

static __forceinline void PushHandleAndRelease(SQVM* vm, SQTempHandle val)
{
    SQ_PushHandle_hea(vm, &val);
    if (val.m_nTag == 0x23)
    {
        u32* pRef = reinterpret_cast<u32*>(val.m_pData);
        if (pRef && (val.m_nFlags & 2))
        {
            if (*pRef & 0x08000000u)
                SQ_ReleaseRef_hea(vm->m_pSharedState->m_FreeList, pRef);
            if (val.m_nFlags & 1)
                SQ_Free_hea(pRef, 8);
        }
    }
}

template <SQTempHandle* (*Fn)(void*, SQTempHandle*)>
static __forceinline s32 HudElemHandleAdapter(SQVM* vm)
{
    void* ent;
    if (!SQ_GetEntity_hea(vm, &ent))
        return -1;
    SQTempHandle buf;
    PushHandleAndRelease(vm, *Fn(ent, &buf));
    SQSharedState* ss = vm->m_pSharedState;
    if (!ss->m_nErrorFlag)
        return 1;
    SQ_OnError_hea(ss->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409bf430 symbol=SQ_HudElement_GetSize status=cleaned name=SQ_HudElement_GetSize subsys=hud_and_rui
extern "C" s32 SQ_HudElement_GetSize(SQVM* vm) { return HudElemHandleAdapter<HudElement_GetSize_hea>(vm); }
// @decomp va=0x1409bf5f0 symbol=SQ_HudElement_GetPos status=cleaned name=SQ_HudElement_GetPos subsys=hud_and_rui
extern "C" s32 SQ_HudElement_GetPos(SQVM* vm) { return HudElemHandleAdapter<HudElement_GetPos_hea>(vm); }
// @decomp va=0x1409bf6c0 symbol=SQ_HudElement_Query_140982910 status=cleaned name=SQ_HudElement_Query_140982910 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_Query_140982910(SQVM* vm) { return HudElemHandleAdapter<HudElement_Query_140982910>(vm); }
