// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct SQRefCounted
{
    struct Methods
    {
        void* slot0;
        void (*Release)(SQRefCounted*);
    }* methods;
    u32 m_nRefCount;
};

struct SQObject
{
    u32 m_Type;
    u32 m_Pad04;
    SQRefCounted* m_pRef;
};

struct SQSharedState
{
    byte pad00[0x4048];
    void* m_pStringTable; // +0x4048
};

struct SQVM
{
    byte pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    byte pad68[0x10];
    u32 m_nTop;                    // +0x78
    byte pad7C[0x0c];
    SQObject* m_pStack;            // +0x88
};

struct SQString : SQRefCounted
{
    byte pad10[0x18];
    SQSharedState* m_pSharedState; // +0x28
};
static_assert(offsetof(SQString, m_pSharedState) == 0x28, "SQString::m_pSharedState");

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

extern "C" s32 g_HeartbeatInterval_16069BDE8;
extern "C" int g_HeartbeatActive_16069BDEC;
extern "C" u32 g_HeartbeatAccum_16069BDF0;
extern "C" u32 g_HeartbeatStart_16069BDF4;
extern "C" ScriptVM* g_Client_14D4151F0;
extern "C" ScriptVM* g_UI_14D4EA680;
extern "C" double g_LastTime_1666ED4A8;
extern "C" double g_TotalTime_1666ED4E8;
extern "C" char g_Context_14180A090[];

extern "C" u32 GetTickMs_140466C70();
extern "C" SQString* CreateString_140B34C60(void*, const char*, s32);
extern "C" void PushInt_141061C70(SQVM*, s32);
extern "C" void CallVM_141064250(SQVM*, s32);
extern "C" void HandleVMResult_141055F90(ScriptVM*, int, bool);
extern "C" void TickA_140274200(int);
extern "C" void TickB_1402B9420();
extern "C" double Plat_FloatTime_140466C00();
extern "C" void TickC_1402BDBA0();
extern "C" void TickD_1402D68C0(void*);
extern "C" void Finalize_140330290();

extern "C" volatile uintptr_t g_BeginEventSink;
extern "C" SQVM* g_BeginEventResult;
static DECOMP_NOINLINE SQVM* BeginEvent_140275750(const char*, void*, const char* name)
{
    g_BeginEventSink = reinterpret_cast<uintptr_t>(name);
    return g_BeginEventResult;
}

static FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->methods->Release(pOld);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

static FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = CreateString_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->methods->Release(obj.m_pRef);
}

static FORCEINLINE void Finish(SQVM* vm)
{
    if (vm == g_Client_14D4151F0->vm)
        HandleVMResult_141055F90(g_Client_14D4151F0, 3, false);
    else
        HandleVMResult_141055F90(g_UI_14D4EA680, 4, false);
}
}

extern "C" __declspec(dllexport) SQVM* Keep_BeginEvent_140275750(const char* a, void* b, const char* c)
{
    return BeginEvent_140275750(a, b, c);
}

// @decomp va=0x1402312a0 symbol=HostHeartbeat_1402312A0 status=cleaned subsys=engine_core
extern "C" __declspec(dllexport) DECOMP_NOINLINE void HostHeartbeat_1402312A0()
{
    if (static_cast<s32>(GetTickMs_140466C70() - g_HeartbeatInterval_16069BDE8) >= 0)
    {
        SQVM* vm = BeginEvent_140275750(nullptr, nullptr, "heartbeat");
        if (vm)
        {
            PushStringInline(vm, "sdur");
            u32 elapsed = g_HeartbeatAccum_16069BDF0;
            if (!g_HeartbeatActive_16069BDEC)
                elapsed += GetTickMs_140466C70() - g_HeartbeatStart_16069BDF4;
            PushInt_141061C70(vm, elapsed / 1000);
            CallVM_141064250(vm, -3);
            Finish(vm);
        }
        TickA_140274200(0);
    }

    TickB_1402B9420();
    g_LastTime_1666ED4A8 = Plat_FloatTime_140466C00();
    TickC_1402BDBA0();
    TickD_1402D68C0(g_Context_14180A090);
    g_TotalTime_1666ED4E8 += Plat_FloatTime_140466C00() - g_LastTime_1666ED4A8;
    Finalize_140330290();
}
