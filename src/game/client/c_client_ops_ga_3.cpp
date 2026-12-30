// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine client entities: Squirrel script bindings, entity item arrays,
// player viewmodel lookup, button state queries, and TLS message dispatch.
#include "tier0/platform.h"

namespace AgW5bClientEntities
{
struct EHandle
{
    u32 v;
};

struct EntInfo
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};

struct IVTableObj
{
    void** vtbl;
};

struct SqRefVtbl
{
    void* m_pad00;
    void  (*Release)(void* self);
};

struct SqRefObj
{
    SqRefVtbl* vtbl;
    u32        m_nRefCount;
};

struct SqObj
{
    u32 type;
    u32 flags;
    union
    {
        s32       nVal;
        void*     pVal;
        SqRefObj* pRef;
    };
};

struct SqUserData
{
    void* m_pad00;
    char* m_pBase; // +0x08
};

struct SqSharedState
{
    u8    m_pad00[0x4428];
    void* m_pErrorCb;
    u8    m_pad4430[0x08];
    s32   m_nError;
};

struct SQVM
{
    u8             m_pad00[0x60];
    SqSharedState* m_pShared; // +0x60
    u8             m_pad68[0x10];
    u32            m_nTop;    // +0x78
    u8             m_pad7C[0x0C];
    SqObj*         m_pStack;  // +0x88
};

struct EtaResult
{
    u8 data[0x60];
};

struct CItemOwnerEnt
{
    u8      m_pad00[0x130C];
    EHandle m_hItems[4];  // +0x130C
    u32     m_nItemCount; // +0x131C
};

struct CPlayerEnt
{
    void**  vtbl;
    u8      m_pad08[0x16B0 - 0x08];
    u8      m_viewModelMap[0x1868 - 0x16B0];
    u8      m_pad1868[0x2848 - 0x1868];
    EHandle m_hViewModels[3]; // +0x2848
};

struct InputModeObj
{
    u8  m_pad00[0x6C];
    s32 m_nMode;
};

struct ButtonTableEntry
{
    s32 m_nCode;
    u8  m_pad04[0x20];
};

struct DispatchEventObj
{
    u8    m_pad00[0x18];
    u8    m_pos18[0x38];
    s32   m_n50;
    u8    m_pad54[0x04];
    float m_fl58;
    u8    m_pad5C[0x10];
    u8    m_b6C;
};

struct DispatchMsg
{
    s32 kind;
    s32 pad04;
    union
    {
        struct { void* a; } c0;
        struct { void* a; void* b; void* c; void* d; } c1;
        struct { void* a; u8 b[12]; u8 c[12]; float f28; float f2C; s32 n30; s32 n34; } c2;
        struct { void* a; void* b; void* c; } c3;
    };
};

static FORCEINLINE void* ResolveHandle(EHandle h)
{
    extern EntInfo g_EntityList_141f33f58[];
    if (h.v == 0xFFFFFFFFu)
        return nullptr;
    EntInfo* info = &g_EntityList_141f33f58[h.v & 0xFFFFu];
    if (info->m_SerialNumber != static_cast<s32>(h.v >> 16))
        return nullptr;
    return info->m_pEntity;
}

static FORCEINLINE void SqPushObjRef(SQVM* vm, const SqObj& src)
{
    SqObj local = src;
    u32 isRef = local.type & 0x08000000u;
    SqRefObj* ref = local.pRef;
    if (isRef)
        ++ref->m_nRefCount;
    u32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    SqObj* dst = &vm->m_pStack[top];
    if (isRef)
        ++ref->m_nRefCount;
    if (dst->type & 0x08000000u)
    {
        SqRefObj* oldRef = dst->pRef;
        *dst = local;
        if (--oldRef->m_nRefCount == 0)
            oldRef->vtbl->Release(oldRef);
    }
    else
    {
        *dst = local;
    }
    if (isRef && --ref->m_nRefCount == 0)
        ref->vtbl->Release(ref);
}

static FORCEINLINE s32 CheckSqError(SQVM* vm, s32 ret)
{
    extern void SqCallError_141055B50(void* cb, SQVM* vm);
    SqSharedState* shared = vm->m_pShared;
    if (shared->m_nError != 0)
    {
        SqCallError_141055B50(shared->m_pErrorCb, vm);
        return -1;
    }
    return ret;
}
} // namespace AgW5bClientEntities

using namespace AgW5bClientEntities;

extern "C"
{
    extern EntInfo          g_EntityList_141f33f58[];
    extern s32              g_DatacenterEtaFlag_16069273c;
    extern s32              g_RankedDatacenter_160692740;
    extern IVTableObj*      g_pGameUI_14d415040;
    extern bool             g_BtnState_14d4752f0[];
    extern InputModeObj*    g_pBtnMode_1422c1858;
    extern ButtonTableEntry g_BtnTable_141720780[];
    extern IVTableObj*      g_pBtnCheck_167f508d8;
    extern IVTableObj*      g_pInputSys_14d40b380;
    extern __declspec(thread) s32 g_ThreadIndex_8;
    extern s32              g_nDispatchCount_14d4dcf74;
    extern IVTableObj       g_Obj6e7A_1421b3fa8;
    extern s32              g_n6e7Off_142388320;
    extern u8*              g_p6e7Table_16570c5c0;
    extern IVTableObj*      g_p6e7Mgr_14171f278;
    extern float            g_fl6e7Const_1415bc4b8;

    extern void        SqCallError_141055B50(void* cb, SQVM* vm);
    extern bool        SqGetObject_141061510(SQVM* vm, s32 idx, u32 mask, SqUserData** out);
    extern void        SqRaiseError_1408DDB70(const char* fmt, ...);
    extern EtaResult*  GetDatacenterEta_140247C40(EtaResult* out, const char* name, s32 flag);
    extern void        SqPushEta_140787660(SQVM* vm, EtaResult res);
    extern void        Sq_NewArray_141062040(SQVM* vm, s32 size);
    extern void        Sq_ArrayAppend_1410621F0(SQVM* vm, s32 idx);
    extern SqObj*      GetScriptInstance_1407D9330(void* ent);
    extern s32         GetObserverMode_14066D190(CPlayerEnt* ent);
    extern CPlayerEnt* GetObserverTarget_14066CF20(CPlayerEnt* ent);
    extern u32         LookupViewModelIdx_1407D06C0(void* map, const char* name);
    extern void        Dispatch_C0_1409176A0(s32 tid, void* a);
    extern void        Dispatch_C1_140919E80(s32 tid, void* a, void* b, void* c, void* d);
    extern void        Dispatch_C2_1409190F0(s32 tid, void* b, void* c, float f28, float f2C, s32 n30, void* a, bool n34);
    extern void        Dispatch_C3_140919A50(void* a, void* b, void* c);
    extern void        Obj6e7_Fire_1406E89E0(s32 a, void* b, void* c, void* d, s32 e, s32 f, float g, u8 h, u8 i);
}

// @decomp va=0x1407a6e40 symbol=UIScript_GetMatchmakingCurrentDatacenterETA_1407A6E40 status=cleaned name=sub_1407a6e40 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 UIScript_GetMatchmakingCurrentDatacenterETA_1407A6E40(SQVM* vm)
{
    SqUserData* obj = nullptr;
    const char* name = nullptr;
    if (SqGetObject_141061510(vm, 2, 0x8000010u, &obj))
        name = obj->m_pBase + 0x40;
    s32 ret;
    if (name[0] == '\0')
    {
        SqRaiseError_1408DDB70("%s playlist name is required.", "UIScript_GetMatchmakingCurrentDatacenterETA");
        ret = -1;
    }
    else
    {
        EtaResult tmp;
        SqPushEta_140787660(vm, *GetDatacenterEta_140247C40(&tmp, name, g_DatacenterEtaFlag_16069273c));
        ret = 1;
    }
    return CheckSqError(vm, ret);
}

// @decomp va=0x1407a6f30 symbol=UIScript_GetMatchmakingCurrentRankedDatacenterETA_1407A6F30 status=cleaned name=sub_1407a6f30 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 UIScript_GetMatchmakingCurrentRankedDatacenterETA_1407A6F30(SQVM* vm)
{
    SqUserData* obj = nullptr;
    const char* name = nullptr;
    if (SqGetObject_141061510(vm, 2, 0x8000010u, &obj))
        name = obj->m_pBase + 0x40;
    s32 ret;
    if (name[0] == '\0')
    {
        SqRaiseError_1408DDB70("%s playlist name is required.", "UIScript_GetMatchmakingCurrentRankedDatacenterETA");
        ret = -1;
    }
    else
    {
        EtaResult tmp;
        SqPushEta_140787660(vm, *GetDatacenterEta_140247C40(&tmp, name, g_RankedDatacenter_160692740));
        ret = 1;
    }
    return CheckSqError(vm, ret);
}

// @decomp va=0x1408b0b20 symbol=Ent_GetItemArray_1408B0B20 status=cleaned name=sub_1408b0b20 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Ent_GetItemArray_1408B0B20(CItemOwnerEnt* self, SQVM* vm)
{
    Sq_NewArray_141062040(vm, 0);
    for (u32 i = 0; i < self->m_nItemCount; ++i)
    {
        void* ent = ResolveHandle(self->m_hItems[i]);
        SqObj* obj = ent ? GetScriptInstance_1407D9330(ent) : nullptr;
        SqPushObjRef(vm, *obj);
        Sq_ArrayAppend_1410621F0(vm, -2);
    }
    return 1;
}

// @decomp va=0x140678300 symbol=CPlayer_GetViewModelByName_140678300 status=cleaned name=sub_140678300 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPlayer_GetViewModelByName_140678300(CPlayerEnt* self, const char* name)
{
    if (GetObserverMode_14066D190(self) == 5)
    {
        CPlayerEnt* target = GetObserverTarget_14066CF20(self);
        if (target)
        {
            CPlayerEnt* view = reinterpret_cast<CPlayerEnt* (*)(CPlayerEnt*)>(target->vtbl[0x550 / 8])(target);
            if (view && view != self && GetObserverMode_14066D190(view) == 0)
                self = view;
        }
    }
    u32 idx = LookupViewModelIdx_1407D06C0(self->m_viewModelMap, name);
    if (idx < 3u)
    {
        if (GetObserverMode_14066D190(self) == 5)
        {
            CPlayerEnt* target = GetObserverTarget_14066CF20(self);
            if (target)
                reinterpret_cast<CPlayerEnt* (*)(CPlayerEnt*)>(target->vtbl[0x550 / 8])(target);
        }
        EHandle h = self->m_hViewModels[idx];
        if (h.v != 0xFFFFFFFFu)
        {
            EntInfo* info = &g_EntityList_141f33f58[h.v & 0xFFFFu];
            if (info->m_SerialNumber == static_cast<s32>(h.v >> 16))
                return info->m_pEntity;
        }
    }
    return nullptr;
}

// @decomp va=0x1407832d0 symbol=IsButtonDown_1407832D0 status=cleaned name=sub_1407832d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsButtonDown_1407832D0(s32 btnId)
{
    if (btnId >= 0 && btnId <= 0x8A)
    {
        if (reinterpret_cast<bool (*)(IVTableObj*)>(g_pGameUI_14d415040->vtbl[0x798 / 8])(g_pGameUI_14d415040))
            return g_BtnState_14d4752f0[btnId];
        if (!reinterpret_cast<bool (*)(IVTableObj*)>(g_pGameUI_14d415040->vtbl[0x998 / 8])(g_pGameUI_14d415040) &&
            g_pBtnMode_1422c1858->m_nMode != 0)
            return false;
        ButtonTableEntry* entry = &g_BtnTable_141720780[btnId];
        if (g_pBtnCheck_167f508d8 &&
            !reinterpret_cast<bool (*)(IVTableObj*)>(g_pBtnCheck_167f508d8->vtbl[0x108 / 8])(g_pBtnCheck_167f508d8))
        {
            s32 code = entry->m_nCode;
            if (code >= 0x73 && code <= 0x134)
                return false;
        }
        return reinterpret_cast<bool (*)(IVTableObj*, s32)>(g_pInputSys_14d40b380->vtbl[0x68 / 8])(
            g_pInputSys_14d40b380, entry->m_nCode);
    }
    SqRaiseError_1408DDB70("Invalid button ID: %d", btnId);
    return false;
}

// @decomp va=0x14091a150 symbol=TlsSwitchDispatch_14091A150 status=cleaned name=sub_14091a150 subsys=client_entities
extern "C" DECOMP_NOINLINE void TlsSwitchDispatch_14091A150(void* unused, DispatchMsg* msg)
{
    s32 tid = g_ThreadIndex_8;
    switch (msg->kind)
    {
    case 0:
        Dispatch_C0_1409176A0(tid, msg->c0.a);
        break;
    case 1:
        Dispatch_C1_140919E80(tid, msg->c1.a, msg->c1.b, msg->c1.c, msg->c1.d);
        break;
    case 2:
        Dispatch_C2_1409190F0(tid, msg->c2.b, msg->c2.c, msg->c2.f28, msg->c2.f2C, msg->c2.n30, msg->c2.a, msg->c2.n34 != 0);
        break;
    default:
        Dispatch_C3_140919A50(msg->c3.a, msg->c3.b, msg->c3.c);
        break;
    }
    ++g_nDispatchCount_14d4dcf74;
}

// @decomp va=0x1406e7e60 symbol=Obj6e7_Dispatch_1406E7E60 status=cleaned name=sub_1406e7e60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Obj6e7_Dispatch_1406E7E60(DispatchEventObj* self)
{
    s32 key = self->m_n50;
    IVTableObj* entry = reinterpret_cast<IVTableObj* (*)(IVTableObj*, s32*)>(g_Obj6e7A_1421b3fa8.vtbl[0x18 / 8])(
        &g_Obj6e7A_1421b3fa8, &key);
    if (!entry)
        return;
    IVTableObj* target = reinterpret_cast<IVTableObj* (*)(IVTableObj*)>(entry->vtbl[0x30 / 8])(entry);
    if (!target)
        return;
    u8* view = reinterpret_cast<u8* (*)(IVTableObj*)>(target->vtbl[0x550 / 8])(target);
    s32 id;
    if (view)
    {
        u8* arr = *reinterpret_cast<u8**>(view + 0x2240);
        id = *reinterpret_cast<s32*>(arr + g_n6e7Off_142388320);
    }
    else
    {
        if (!reinterpret_cast<bool (*)(IVTableObj*)>(target->vtbl[0x598 / 8])(target))
            return;
        s32 idx = *reinterpret_cast<s32*>(reinterpret_cast<u8*>(target) + 0x1A34);
        id = *reinterpret_cast<s32*>(g_p6e7Table_16570c5c0 + static_cast<s64>(idx) * 0x1AC8 + 0xDA0);
    }
    if (id == -1)
        return;
    u8* sub = reinterpret_cast<u8* (*)(IVTableObj*, u32)>(g_p6e7Mgr_14171f278->vtbl[0x30 / 8])(
        g_p6e7Mgr_14171f278, self->m_b6C);
    s32 val = sub ? *reinterpret_cast<u16*>(sub + 0x58) : 0x43;
    float tmp[3] = { 0.0f, 0.0f, g_fl6e7Const_1415bc4b8 };
    Obj6e7_Fire_1406E89E0(0, tmp, self->m_pos18, self, val, id, self->m_fl58, 0, 0);
}
