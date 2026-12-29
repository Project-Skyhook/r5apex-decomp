// @decomp-flags /fp:precise
// Source Engine filesystem: VPK/controller slot initialization, KeyValues copy, material refcount, and QueryInterface helpers.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <stdarg.h>

#pragma function(memset)

// ============================================================================
// Filesystem, InputSystem, RPak, Voice & Material Ops (subsys=files_and_rpak)
// ============================================================================

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##a) VPAD4(n##b) VPAD4(n##c) VPAD4(n##d)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

// ============================================================================
// Verified Exact Matches (Preserved — 7 functions, 461B)
// ============================================================================

// 1. 0x1403a1fd0 CInputSystem_InitControllerSlot (140B)
struct InputControllerSlotVpk
{
    int32 m_nId00;
    uint8 m_bActive04;
    uint8 m_pad05[0x3B];
    uint8 m_bDirty40;
    uint8 m_pad41[0x14];
    uint8 m_bReady55;
    uint8 m_pad56[0x2A];
    uint8 m_Sub80[0x140];
};
struct InputSysCtrlVpk
{
    uint8 m_pad00[0xCEC];
    int32 m_nCountCEC;
    uint8 m_padCF0[0xBE8];
    uint8 m_bFlag18D8;
};
extern "C" bool Input_TryInitA(InputSysCtrlVpk* sys, InputControllerSlotVpk* slot, int32 zero);
extern "C" bool Input_TryInitB(void* sub80);

// @decomp va=0x1403a1fd0 symbol=CInputSystem_InitControllerSlot status=cleaned name=CInputSystem_InitControllerSlot subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_InitControllerSlot(
    InputSysCtrlVpk* self, InputControllerSlotVpk* slot, int32 id)
{
    memset(slot, 0, 0x1C0);
    slot->m_nId00 = -1;
    if (id != 0 || self->m_bFlag18D8 != 0)
        return;
    if (!Input_TryInitA(self, slot, 0))
    {
        if (self->m_bFlag18D8 != 0)
            return;
        if (!Input_TryInitB(slot->m_Sub80))
            return;
        slot->m_bReady55 = 1;
    }
    slot->m_nId00 = 0;
    slot->m_bActive04 = 1;
    slot->m_bDirty40 = 1;
    ++self->m_nCountCEC;
}

// 2. 0x1403b5b60 CMaterialSubRect::vfunc_13 (5B)
struct MatSubRectRefVpk
{
    uint8 pad00[0x32];
    int16 wRef32;
    int16 wRef34;
};
// @decomp va=0x1403b5b60 symbol=CMaterialSubRect_DecRefA status=cleaned name=CMaterialSubRect::DecRefA subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_DecRefA(MatSubRectRefVpk* self)
{
    --self->wRef32;
}

// 3. 0x1403b5b80 CMaterialSubRect::vfunc_15 (9B)
// @decomp va=0x1403b5b80 symbol=CMaterialSubRect_DecRefAB status=cleaned name=CMaterialSubRect::DecRefAB subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_DecRefAB(MatSubRectRefVpk* self)
{
    --self->wRef32;
    --self->wRef34;
}

// 4. 0x140398160 AsyncJob_IsComplete (17B)
struct AsyncCompleteVpk { uint8 pad00[0xC8]; volatile int32 nDoneC8; };
// @decomp va=0x140398160 symbol=AsyncJob_IsComplete status=cleaned name=AsyncJob_IsComplete subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool AsyncJob_IsComplete(AsyncCompleteVpk* self)
{
    __faststorefence();
    return self->nDoneC8 != 0;
}

// 5. 0x1403b6980 CMaterialSubRect::vfunc_113 (70B)
class IMatSubRectBaseVpk
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3) VPAD16(4) VPAD16(5)
    VPAD4(6a) VPAD4(6b)
    virtual void v104()=0; virtual void v105()=0; virtual void v106()=0;
    virtual void v107()=0; virtual void v108()=0; virtual void v109()=0;
    virtual void v110()=0; virtual void v111()=0; virtual void v112()=0;
    virtual void* GetPtr388(int16 idx) = 0; // +0x388
};
struct MatSubRectParamVpk { uint16 w00; uint16 wOff02; uint8 nType04; uint8 pad05; };
static_assert(sizeof(MatSubRectParamVpk) == 6, "MatSubRectParamVpk");
struct MatSubRectObjVpk
{
    void*               pVtbl00;
    IMatSubRectBaseVpk* pParent08;
    uint8               pad10[0x30];
    MatSubRectParamVpk* pParams40;
    uint8*              pData48;
};
extern "C" void* MatSubRect_Fallback3DD040(MatSubRectParamVpk* p, void* data);

// @decomp va=0x1403b6980 symbol=CMaterialSubRect_GetPtrParam status=cleaned name=CMaterialSubRect::GetPtrParam subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSubRect_GetPtrParam(MatSubRectObjVpk* self, int16 idx)
{
    if (idx < 1000)
        return self->pParent08->GetPtr388(idx);
    MatSubRectParamVpk* p = &self->pParams40[idx - 1000];
    void** ptr = (void**)(self->pData48 + p->wOff02);
    if (p->nType04 == 7)
        return *ptr;
    return MatSubRect_Fallback3DD040(p, ptr);
}

// 6. 0x140365f70 (161B)
class IKeyValuesSystem_Vpk
{
public:
    VPAD4(0)
    virtual const char* GetStringForSymbol20(int32 sym) = 0; // +0x20
};
struct KVNode_Vpk
{
    uint8       pad00[3];
    uint8       bSymLow03;
    uint8       pad04[0x26];
    uint16      wSymHigh2A;
    uint32      pad2C;
    KVNode_Vpk* pPeer30;
    KVNode_Vpk* pSub38;
};
extern "C" uint8 g_KVSystem_VpkRaw[16];
extern "C" const char* KV_GetString_Vpk(KVNode_Vpk* kv, const char* key, const char* defVal);
extern "C" KVNode_Vpk* KV_FindKey_Vpk(KVNode_Vpk* kv, const char* key, bool bCreate);
extern "C" void        KV_SetString_Vpk(KVNode_Vpk* kv, const char* val);

// @decomp va=0x140365f70 symbol=KV_CopySubkeyStrings status=cleaned name=KV_CopySubkeyStrings subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void KV_CopySubkeyStrings(KVNode_Vpk* src, KVNode_Vpk* dst)
{
    if (!src)
        return;
    for (KVNode_Vpk* sub = src->pSub38; sub != nullptr; sub = sub->pPeer30)
    {
        int32 sym = ((int32)sub->wSymHigh2A << 8) | sub->bSymLow03;
        const char* name = ((IKeyValuesSystem_Vpk*)g_KVSystem_VpkRaw)->GetStringForSymbol20(sym);
        const char* val = KV_GetString_Vpk(sub, nullptr, "");
        KVNode_Vpk* out = KV_FindKey_Vpk(dst, name, true);
        if (out)
            KV_SetString_Vpk(out, val);
    }
}

// 7. 0x14037ed20 CBaseFileSystem::vfunc_3 (59B)
// @decomp va=0x14037ed20 symbol=CBaseFileSystem_QueryInterface status=cleaned name=CBaseFileSystem::QueryInterface subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem_QueryInterface(uint8* self, const char* name)
{
    const char* target = "VBaseFileSystem012";
    int64 rem = 19;
    int64 diff = name - target;
    do
    {
        uint8 c = (uint8)target[diff];
        --rem;
        if (c != (uint8)*target)
            return nullptr;
        if (c == 0)
            break;
        ++target;
    } while (rem > 0);
    return self ? (self + 8) : nullptr;
}
