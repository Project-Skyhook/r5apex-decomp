// Emits PIN telemetry boot_start and boot_end events with elapsed boot duration.
#include "tier0/platform.h"

namespace BootEvents
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void sq_pushinteger(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};
extern "C" ScriptVM* g_Client_14D4151F0;
extern "C" ScriptVM* g_UI_14D4EA680;
extern "C" SQVM* BeginEvent_140275750(const char*, void*, const char*);
extern "C" void DispatchEvent_141055F90(ScriptVM*, int, bool);
extern "C" int g_Paused_16069BDEC;
extern "C" u32 g_Elapsed_16069BDF0;
extern "C" u32 g_Start_16069BDF4;
extern "C" u32 Plat_MSTime();

static FORCEINLINE void Finish(SQVM* vm)
{
    if (vm == g_Client_14D4151F0->vm)
        DispatchEvent_141055F90(g_Client_14D4151F0, 3, false);
    else
        DispatchEvent_141055F90(g_UI_14D4EA680, 4, false);
}

// @decomp va=0x140276160 symbol=BootEnd_140276160 status=cleaned name=Telemetry_BootEnd subsys=engine_core
extern "C" void BootEnd_140276160(const char* reason, void* context)
{
    SQVM* vm = BeginEvent_140275750(reason, context, "boot_end");
    if (!vm)
        return;
    PushStringInline(vm, "end_reason");
    SQ_PushString(vm, reason, -1);
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "sdur");
    u32 elapsed = g_Elapsed_16069BDF0;
    if (!g_Paused_16069BDEC)
        elapsed += Plat_MSTime() - g_Start_16069BDF4;
    sq_pushinteger(vm, elapsed / 1000);
    SQ_NewSlot_141064250(vm, -3);
    Finish(vm);
}

// @decomp va=0x140275f30 symbol=BootStart_140275F30 status=cleaned name=Telemetry_BootStart subsys=engine_core
extern "C" void BootStart_140275F30(const char* source, void* context)
{
    SQVM* vm = BeginEvent_140275750(source, context, "boot_start");
    if (!vm)
        return;
    PushStringInline(vm, "source");
    SQ_PushString(vm, source, -1);
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "status");
    PushStringInline(vm, "success");
    SQ_NewSlot_141064250(vm, -3);
    Finish(vm);
}
}

