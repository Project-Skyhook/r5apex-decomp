// Server and world exact VM-context, team entity array, and entity handle vector script helpers.
#include "tier0/platform.h"

namespace AgW2jSrvTwinsA
{

struct SqRefVtbl
{
    void* pad00;
    void (*Release)(void* self);
};

struct SqRefObj
{
    SqRefVtbl* vtbl;
    u32 m_nRefCount;
};

struct SqObj
{
    u32 type;
    u32 flags;
    union
    {
        s32 nVal;
        float fVal;
        void* pVal;
        SqRefObj* pRef;
    };
};
static_assert(sizeof(SqObj) == 0x10, "SqObj size");

struct SqSharedState
{
    u8 pad00[0x4428];
    void* m_pErrorCb;
    u8 pad4430[0x08];
    s32 m_nError;
};

struct SQVM
{
    u8 pad00[0x58];
    SqObj* m_pStackBase;      // +0x58
    SqSharedState* m_pShared; // +0x60
    u8 pad68[0x10];
    u32 m_nTop;               // +0x78
    u8 pad7C[0x0C];
    SqObj* m_pStack;          // +0x88
};

struct RootVM
{
    u8 pad00[0x38];
    s32 idx38;
};

struct ServerEntSQ
{
    u8 pad00[0x499];
    u8 m_b499;                // +0x499
    u8 pad49A[0xFA];
    s32 m_nTeam594;           // +0x594
    u8 pad598[0x6F0];
    u32* m_arrC88;            // +0xC88
    u8 padC90[0x10];
    s32 m_countCA0;           // +0xCA0
};

struct EntHandleEntry
{
    ServerEntSQ* pEnt;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

extern "C"
{
    extern RootVM* g_pServerVM_14d4ea680;
    extern RootVM* g_pClientVM_14d4d9700;
    extern u32 g_MainThreadId_1641e443c;
    extern s32 g_VMThreadSlot_14d4ee8b8[];
    extern u8 g_Flags_14d4ea6cc[];
    extern u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

    void PushBool_141061CD0(SQVM*, u32);
    void HandleErr_141055B50(void*, SQVM*);

    void SQ_NewArray_141062040(SQVM* vm, s32 initialSize);
    void SQ_ArrayAppend_1410621F0(SQVM* vm, s32 idx);
    bool ServerTeamMatch_140bb6920(s32 filterTeam, s32 entTeam);
    SqObj* GetEntScriptObj_140b5eb70(ServerEntSQ* ent);
    extern ServerEntSQ** g_ServerEnts_1657894a8;
    extern s32 g_ServerEntCount_1657894c0;
    extern EntHandleEntry g_EntList_14241f1a8[];
}

static FORCEINLINE RootVM* GetCurrentRoot()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        RootVM** base = reinterpret_cast<RootVM**>(g_VMThreadSlot_14d4ee8b8);
        RootVM* vm = base[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return vm;
    }
    RootVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return fallback;
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SqSharedState* ss = vm->m_pShared;
    if (!ss->m_nError)
        return ret;
    HandleErr_141055B50(ss->m_pErrorCb, vm);
    return -1;
}

static FORCEINLINE void PushObj(SQVM* vm, const SqObj& obj)
{
    u32 isRef = obj.type & 0x08000000u;
    SqRefObj* ref = static_cast<const volatile SqObj&>(obj).pRef;
    if (isRef)
        ++ref->m_nRefCount;
    u32 top = vm->m_nTop++;
    SqObj* dst = &vm->m_pStack[top];
    if (isRef)
        ++ref->m_nRefCount;
    if (dst->type & 0x08000000u)
    {
        SqRefObj* old = dst->pRef;
        *dst = obj;
        if (--old->m_nRefCount == 0)
            old->vtbl->Release(old);
    }
    else
    {
        *dst = obj;
    }
    if (isRef && --ref->m_nRefCount == 0)
        ref->vtbl->Release(ref);
}

static FORCEINLINE ServerEntSQ* LookupServerEnt(const u32& h)
{
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntList_14241f1a8[h & 0xFFFFu];
        if (e->serial == (h >> 16))
            return e->pEnt;
    }
    return nullptr;
}

} // namespace AgW2jSrvTwinsA

using namespace AgW2jSrvTwinsA;

// @decomp va=0x140c83fa0 size=155 status=cleaned symbol=SQ_GetVMFlag_140C83FA0
extern "C" DECOMP_NOINLINE s32 SQ_GetVMFlag_140C83FA0(SQVM* vm)
{
    PushBool_141061CD0(vm, g_Flags_14d4ea6cc[GetCurrentRoot()->idx38]);
    return Finish(vm, 1);
}

// @decomp va=0x140c5c720 size=339 status=cleaned symbol=SQ_PushEntitiesByTeam_140C5C720
extern "C" DECOMP_NOINLINE s32 SQ_PushEntitiesByTeam_140C5C720(SQVM* vm, s32 team, bool useFilter)
{
    SQ_NewArray_141062040(vm, 0);
    ServerEntSQ** arr = (g_ServerEntCount_1657894c0 > 0) ? g_ServerEnts_1657894a8 : nullptr;
    for (s32 i = 0; i < g_ServerEntCount_1657894c0; ++i)
    {
        ServerEntSQ* ent = arr[i];
        if (!ent->m_b499)
        {
            s32 t = ent->m_nTeam594;
            bool match;
            if (useFilter)
                match = ServerTeamMatch_140bb6920(team, t);
            else if (team == -1)
                match = true;
            else if (team == -2)
                match = (t != 1);
            else
                match = (team == t);
            if (match)
            {
                SqObj* p = GetEntScriptObj_140b5eb70(ent);
                if (p)
                {
                    SqObj obj = *p;
                    PushObj(vm, obj);
                    SQ_ArrayAppend_1410621F0(vm, -2);
                }
            }
        }
    }
    return 1;
}

// @decomp va=0x140e27de0 size=321 status=cleaned symbol=SQ_PushEntHandleVec_140E27DE0
extern "C" DECOMP_NOINLINE s32 SQ_PushEntHandleVec_140E27DE0(ServerEntSQ* self, SQVM* vm)
{
    SQ_NewArray_141062040(vm, 0);
    for (s32 i = 0; i < self->m_countCA0; ++i)
    {
        ServerEntSQ* ent = LookupServerEnt(self->m_arrC88[i]);
        if (ent)
        {
            SqObj* p = GetEntScriptObj_140b5eb70(ent);
            if (p)
            {
                SqObj obj = *p;
                PushObj(vm, obj);
                SQ_ArrayAppend_1410621F0(vm, -2);
            }
        }
    }
    return 1;
}
