// @decomp-ltcg
// @decomp-flags /fp:precise
// Server world and entity helpers (LTCG).
#include "tier0/platform.h"
#include <intrin.h>

namespace AgNm1ServerLtcg
{
struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime; // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;     // +0x78
};

struct MemAlloc
{
    void** vtbl;
};

struct PurgObj
{
    byte pad00[0x50];
    void* m_p50;      // +0x50
    byte pad58[0x40];
    void* m_p98;      // +0x98
    byte padA0[0x78];
    void* m_CritSec;  // +0x118
    byte pad120[0x28];
    void* m_pMemory;  // +0x148
    s64 m_nAllocSize; // +0x150
    s64 m_nGrowSize;  // +0x158
    s32 m_nSize;      // +0x160
};
} // namespace AgNm1ServerLtcg

extern "C" AgNm1ServerLtcg::CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" AgNm1ServerLtcg::MemAlloc* g_pMemAlloc_14D40B538;
extern "C" AgNm1ServerLtcg::MemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" void (*__imp_LeaveCriticalSection_1412969A0)(void*);
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" const char g_EmptyStr_141324120[];
extern "C" void SetNextThink_140B5CEC0(u8* self, float nextTime, const char* ctx);
extern "C" u8* g_pStringPool_141724338;
extern "C" u8* g_pWorldEnt_14D4ECEF8;
extern "C" void UnlinkFromOwner_141055B50(u8* list, u8* self);
extern "C" void ObjDestroyA_1401B4DE0(void* obj);
extern "C" void ObjDestroyB_1401B5060(void* obj);
extern "C" void MemFree_14117FCF0(void* ptr, size_t size);
extern "C" u8 g_StringPool_1657893A8[];
extern "C" u8 g_SquadMgr_165C4EEF0[];
extern "C" u8* g_pScriptCtx_14D4EA680;
extern "C" const char* LookupStringFast_14047BD30(u8* pool, const char* name);
extern "C" u8* CreateSquad_140CA35C0(u8* mgr, const char* sym);
extern "C" char* FormatErrorMsg_140222110(char* buf, const char* fmt, ...);
extern "C" void ScriptWarn_141057610(u8* ctx, const char* msg);

static volatile uintptr_t g_nm1_ipra_sink;

static FORCEINLINE void PurgeMemory(AgNm1ServerLtcg::PurgObj* self)
{
    if (self->m_nGrowSize >= 0)
    {
        if (self->m_pMemory)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            reinterpret_cast<void (*)(AgNm1ServerLtcg::MemAlloc*, void*)>(
                g_pMemAlloc_14D40B538->vtbl[0x28 / 8])(g_pMemAlloc_14D40B538, self->m_pMemory);
            self->m_pMemory = nullptr;
        }
        self->m_nAllocSize = 0;
    }
}

static FORCEINLINE void MarkEdictStateChanged(u8* self)
{
    s16 edict = *reinterpret_cast<s16*>(self + 0x58);
    if (edict != -1)
    {
        u8* edicts = gpGlobals_14D4EC368->m_pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(edicts + 0x40 + static_cast<s64>(edict) * 2), 0x200);
    }
}

// Dead first argument helper for 0x140ca3550 (callee only reads rdx).
static DECOMP_NOINLINE u8* FindSquad_140CA3550(u8* /*mgr*/, const char* sym)
{
    return reinterpret_cast<u8* (*)(const char*)>(g_nm1_ipra_sink)(sym);
}

// Dead third argument helper for 0x1401b4be0 (callee ignores r8).
static DECOMP_NOINLINE void AllocObjInit_1401B4BE0(u8* mem, s32 a, s32 /*unused*/, s32 b)
{
    reinterpret_cast<void (*)(u8*, s32, s32)>(g_nm1_ipra_sink)(mem, a, b);
}

static DECOMP_NOINLINE void AllocObjInit_KeepSig()
{
    AllocObjInit_1401B4BE0(nullptr, 2, 0, 1);
}

extern "C" __declspec(dllexport) void _nm1_server_keep_sig() { AllocObjInit_KeepSig(); }

// @decomp va=0x140ca3d10 symbol=ReleaseAndPurge_140CA3D10 status=cleaned name=sub_140ca3d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReleaseAndPurge_140CA3D10(AgNm1ServerLtcg::PurgObj* self)
{
    self->m_nSize = 0;
    PurgeMemory(self);
    PurgeMemory(self);
    __imp_LeaveCriticalSection_1412969A0(&self->m_CritSec);
    self->m_p98 = nullptr;
    self->m_p50 = nullptr;
}

// @decomp va=0x140c95070 symbol=LightStyle_StepThink_140C95070 status=cleaned name=sub_140c95070 subsys=server_and_world
extern "C" DECOMP_NOINLINE void LightStyle_StepThink_140C95070(u8* self)
{
    s8 cur = *reinterpret_cast<s8*>(self + 0xb20);
    s8 target = *reinterpret_cast<s8*>(self + 0xb21);
    if (cur < target)
    {
        ++cur;
        *reinterpret_cast<s8*>(self + 0xb20) = cur;
    }
    else if (cur > target)
    {
        --cur;
        *reinterpret_cast<s8*>(self + 0xb20) = cur;
    }
    s32 style = *reinterpret_cast<s32*>(self + 0xb10);
    if (cur == target)
    {
        u8* eng = g_pEngineServer_14D4EC388;
        const char* pat = *reinterpret_cast<const char**>(self + 0xb18);
        if (pat == nullptr)
            pat = g_EmptyStr_141324120;
        (*reinterpret_cast<void (**)(u8*, s32, const char*)>(*reinterpret_cast<u8**>(eng) + 0xd8))(eng, style, pat);
        SetNextThink_140B5CEC0(self, -1.0f, 0);
        return;
    }
    char buf[2];
    buf[0] = static_cast<char>(cur);
    u8* eng = g_pEngineServer_14D4EC388;
    buf[1] = '\0';
    (*reinterpret_cast<void (**)(u8*, s32, const char*)>(*reinterpret_cast<u8**>(eng) + 0xd8))(eng, style, buf);
    SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->m_flCurTime + 0.1f, 0);
}

// @decomp va=0x140e61a20 symbol=World_SetFlagAndUnlink_140E61A20 status=cleaned name=sub_140e61a20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 World_SetFlagAndUnlink_140E61A20(u8* self)
{
    u8* pool = g_pStringPool_141724338;
    u8* world = g_pWorldEnt_14D4ECEF8;
    *reinterpret_cast<u8*>(pool + 0x8022) = 1;
    if (*reinterpret_cast<u8*>(world + 0xb5c) != 1)
    {
        MarkEdictStateChanged(world);
        *reinterpret_cast<u8*>(world + 0xb5c) = *reinterpret_cast<u8*>(pool + 0x8022);
    }
    u8* owner = *reinterpret_cast<u8**>(self + 0x60);
    if (*reinterpret_cast<s32*>(owner + 0x4438) == 0)
        return 0;
    UnlinkFromOwner_141055B50(*reinterpret_cast<u8**>(owner + 0x4428), self);
    return -1;
}

// @decomp va=0x140c95f10 symbol=Container_FreePtr_140C95F10 status=cleaned name=sub_140c95f10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Container_FreePtr_140C95F10(u8** pBox)
{
    u8* obj = *pBox;
    if (!obj)
        return;
    ObjDestroyA_1401B4DE0(obj);
    ObjDestroyB_1401B5060(obj);
    ObjDestroyB_1401B5060(obj);
    if (*reinterpret_cast<s64*>(obj + 0x18) >= 0)
    {
        if (*reinterpret_cast<void**>(obj + 8))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            (*reinterpret_cast<void (**)(void*, void*)>(*reinterpret_cast<u8**>(g_pMemAlloc_14D40B538) + 0x28))(
                g_pMemAlloc_14D40B538, *reinterpret_cast<void**>(obj + 8));
            *reinterpret_cast<u8**>(obj + 8) = nullptr;
        }
        *reinterpret_cast<s64*>(obj + 0x10) = 0;
    }
    MemFree_14117FCF0(obj, 0x30);
}

// @decomp va=0x140cb4eb0 symbol=Squad_SetRadius_140CB4EB0 status=cleaned name=sub_140cb4eb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Squad_SetRadius_140CB4EB0(const char* name, float radius, float height)
{
    const char* sym = LookupStringFast_14047BD30(g_StringPool_1657893A8, name);
    if (!sym || !sym[0])
        sym = nullptr;
    u8* squad = FindSquad_140CA3550(g_SquadMgr_165C4EEF0, sym);
    if (!squad)
        squad = CreateSquad_140CA35C0(g_SquadMgr_165C4EEF0, sym);
    if (!squad)
    {
        char buf[0x120];
        char* p = FormatErrorMsg_140222110(buf, "Invalid squad '%s'\n", name);
        ScriptWarn_141057610(g_pScriptCtx_14D4EA680, p + 9);
        return;
    }
    *reinterpret_cast<float*>(squad + 0xb4) = height;
    *reinterpret_cast<float*>(squad + 0xb0) = radius * radius;
}

// @decomp va=0x140c95fa0 symbol=Alloc_Object30_140C95FA0 status=cleaned name=sub_140c95fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8** Alloc_Object30_140C95FA0(u8** out)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    u8* mem = (*reinterpret_cast<u8* (**)(void*, size_t)>(*reinterpret_cast<u8**>(g_pMemAlloc_14D40B538) + 8))(
        g_pMemAlloc_14D40B538, 0x30);
    if (mem)
    {
        AllocObjInit_1401B4BE0(mem, 1, 0, 0);
        *out = mem;
        return out;
    }
    *out = nullptr;
    return out;
}
