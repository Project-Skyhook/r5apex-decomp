// @decomp-flags /fp:precise
// @decomp-ltcg
// Wave 7 server_and_world (< 400 B) LTCG exact matches: script bindings and input handlers.

#include "tier0/platform.h"

namespace AgS2GScriptAndOps
{
struct CBaseEntity
{
    void** vftable;
    u8 pad08[0x50];
    s16 m_edict;        // +0x58
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;      // +0x10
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
    void* m_pStack;     // +0x4428
    u8 pad4430[0x8];
    s32 m_nError;       // +0x4438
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
    extern CGlobalVars* gpGlobals_14D4EC368;

    void ThrowError_141055B50(void* stack, SQVM* v);
    void Warning_1408DDB70(const char* fmt, ...);
    void EntityFlagOp_140CB6F00(CBaseEntity* ent, s32 flags, bool clear, s32 a4);
    const char* GetVarStr_140C947A0(void* var);
    char* strncpy_1411BD6D0(char* dst, const char* src, size_t n);
    char* strtok_1411BC25C(char* s, const char* delim);
    double atof_1411B2F0C(const char* s);
    void FadeThink_140DE99D0();
    void SetNextThink_140B5CEC0(void* ent, float t, const char* ctx);
    extern float g_flOne_1415BB7F4;
}

static volatile u64 g_ipraSink;
static volatile u64 g_ipraClobber;
static volatile u64 g_ipraClobber2;

// Real callee clobbers r9, so callers keep argument values in r10 across the call.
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

// Keep wrapper prevents LTCG from constant-propagating the type tag into ScriptGetEntity_141056980.
extern "C" __declspec(dllexport) DECOMP_NOINLINE CBaseEntity* __keep_ScriptGetEntity_141056980(SQVM* v, SQObject* obj, void* tag)
{
    return ScriptGetEntity_141056980(v, obj, tag);
}

// @decomp va=0x140d24ed0 symbol=SQ_SetEntityFlag_140D24ED0 status=cleaned name=sub_140d24ed0 subsys=server_and_world
// Script native wrapper that toggles flag bit 0x100 on a validated entity argument.
extern "C" DECOMP_NOINLINE s32 SQ_SetEntityFlag_140D24ED0(SQVM* v)
{
    u8* args = v->m_pArgs;
    s32 val = *reinterpret_cast<s32*>(args + 0x28);
    SQObject obj = *reinterpret_cast<SQObject*>(args + 0x10);
    CBaseEntity* ent = ScriptGetEntity_141056980(v, &obj, &g_ScriptTypeTag_1423A29D0);
    if (!ent)
        Warning_1408DDB70("null entity");
    else
        EntityFlagOp_140CB6F00(ent, 0x100, val == 0, 0);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 0;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

// @decomp va=0x140de98f0 symbol=Entity_InputFade_140DE98F0 status=cleaned name=sub_140de98f0 subsys=server_and_world
// Parses target fade value and duration from an input string and starts the fade think callback.
extern "C" DECOMP_NOINLINE void Entity_InputFade_140DE98F0(u8* self, u8* input)
{
    char buf[0x100];
    const char* raw = GetVarStr_140C947A0(input + 0x10);
    strncpy_1411BD6D0(buf, raw, 0xff);
    buf[0xfe] = 0;
    const char* tok1 = strtok_1411BC25C(buf, " ");
    float target = tok1 ? static_cast<float>(atof_1411B2F0C(tok1)) : *reinterpret_cast<float*>(self + 0xb18);
    *reinterpret_cast<float*>(self + 0xb10) = target;
    const char* tok2 = strtok_1411BC25C(nullptr, " ");
    float dur = tok2 ? static_cast<float>(atof_1411B2F0C(tok2)) : g_flOne_1415BB7F4;
    float delta = *reinterpret_cast<float*>(self + 0xb10) - *reinterpret_cast<float*>(self + 0xb18);
    *reinterpret_cast<void (**)(void)>(self + 0x38) = FadeThink_140DE99D0;
    *reinterpret_cast<float*>(self + 0xb14) = delta / dur;
    SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime, nullptr);
}

} // namespace AgS2GScriptAndOps
