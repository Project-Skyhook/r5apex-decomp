// @decomp-flags /fp:precise
// @decomp-ltcg
// Wave 8 server_and_world (< 400 B) LTCG exact match: Squirrel entity lookup wrapper.

#include "tier0/platform.h"

namespace AgS2HScriptLtcg
{
struct CBaseEntity
{
    void** vftable;
};

struct SQObject
{
    u32 _type;
    u32 pad;
    u32 v0;
    u32 v1;
};

struct SQVM_Shared
{
    u8 pad00[0x4428];
    void* m_pStack;         // +0x4428
    u8 pad4430[0x8];
    s32 m_nError;           // +0x4438
};

struct SQVM
{
    u8 pad00[0x58];
    u8* m_pArgs;            // +0x58
    SQVM_Shared* m_pShared; // +0x60
};

extern "C"
{
    extern u8 g_ScriptTypeTag_1423A29D0;

    void* FindHelper_140D37240(void* a1, CBaseEntity* ent, void* a3, s32 a4, void* a5, void* a6);
    void* PushHelper_140B38440(SQVM* v, void* val);
    void ThrowError_141055B50(void* stack, SQVM* v);
}

static volatile u64 g_ipraSink;
static volatile u64 g_ipraClobber;
static volatile u64 g_ipraClobber2;

// Real callee clobbers r9 so callers preserve argument values in r10.
static DECOMP_NOINLINE CBaseEntity* ScriptGetEntity_141056980(SQVM* v, SQObject* obj, void* typeTag)
{
    u64 a = reinterpret_cast<u64>(v);
    u64 b = reinterpret_cast<u64>(obj);
    u64 c = reinterpret_cast<u64>(typeTag);
    u64 d = g_ipraClobber;
    u64 e = g_ipraClobber2;
    g_ipraSink = (a ^ d) + (b ^ e) + c;
    return reinterpret_cast<CBaseEntity*>(g_ipraSink);
}

// External caller anchor to prevent LTCG constant propagation into ScriptGetEntity_141056980.
extern "C" __declspec(dllexport) DECOMP_NOINLINE CBaseEntity* __keep_ScriptGetEntity_141056980(SQVM* v, SQObject* obj, void* tag)
{
    return ScriptGetEntity_141056980(v, obj, tag);
}

// @decomp va=0x140e64b60 symbol=SQ_FindEntityHelper_140E64B60 status=cleaned name=sub_140e64b60 subsys=server_and_world
// Squirrel binding that resolves a target entity argument, queries FindHelper, and pushes the result.
extern "C" DECOMP_NOINLINE s32 SQ_FindEntityHelper_140E64B60(SQVM* v)
{
    u8* args = v->m_pArgs;
    void* arg3 = *reinterpret_cast<void**>(args + 0x28);
    SQObject obj[2];
    obj[1] = *reinterpret_cast<SQObject*>(args + 0x10);
    CBaseEntity* ent = ScriptGetEntity_141056980(v, &obj[1], &g_ScriptTypeTag_1423A29D0);
    void* res = FindHelper_140D37240(nullptr, ent, reinterpret_cast<u8*>(arg3) + 0x40, 0, nullptr, nullptr);
    PushHelper_140B38440(v, res);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 1;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

} // namespace AgS2HScriptLtcg
