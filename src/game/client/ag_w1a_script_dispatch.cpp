// Client entities: script event dispatchers and Squirrel push helpers.
#include "tier0/platform.h"

namespace AgW1aScriptDispatch
{

struct ScriptArg
{
    union
    {
        void* object;
        s32 value;
    };
    s32 length;
    union
    {
        s32 type;
        struct
        {
            s16 flags;
            s16 kind;
        };
    };
};

struct ScriptState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nErrorFlag;  // +0x4438
};

struct ScriptContext
{
    u8 m_pad00[0x60];
    ScriptState* m_pState; // +0x60
};

struct SysVtbl_1408F51D0
{
    u8 m_pad00[0x98];
    bool (*Check)(void* self); // +0x98
};

struct Sys_1408F51D0
{
    SysVtbl_1408F51D0* vtbl;
};

extern "C" void* g_pScriptVM_14D4151F0;
extern "C" void* g_pScriptVM_14D4D9700;
extern "C" void* g_pEvent_1417202C8;
extern "C" void* g_pEvent_141720368;
extern "C" void* g_pEvent_141721C28;
extern "C" const char* g_Strings_14131A2A0[];
extern "C" Sys_1408F51D0 g_Sys8F5_1422D0710;

extern "C" void Script_CallEvent_141055BF0(void* vm, void* cb, ScriptArg* args, s32 argc, void* ctx, void* out);
extern "C" void* C_BaseEntity__GetScriptInstance_1407D9330(void* ent);
extern "C" void V_snprintf_14047CBE0(char* dst, s32 maxLen, const char* fmt, ...);
extern "C" void sq_pushbool(ScriptContext* ctx, s32 val);
extern "C" void Script_SetError_141055B50(void* errCtx, ScriptContext* ctx);

} // namespace AgW1aScriptDispatch

using namespace AgW1aScriptDispatch;

// @decomp va=0x14069a7c0 symbol=Script_Dispatch1_14069A7C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch1_14069A7C0(void* vm, void* cb, s32, s32, void* ctx, void* arg0)
{
    ScriptArg args[1];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    Script_CallEvent_141055BF0(vm, cb, args, 1, ctx, nullptr);
}

// @decomp va=0x1407a6080 symbol=Script_Dispatch2a_1407A6080 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch2a_1407A6080(void* vm, void* cb, s32, s32, s32, void* arg0, void* arg1)
{
    ScriptArg args[2];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].flags = 0;
    args[1].kind = 34;
    args[1].object = arg1;
    Script_CallEvent_141055BF0(vm, cb, args, 2, nullptr, nullptr);
}

// @decomp va=0x1407a7f10 symbol=Script_Dispatch2b_1407A7F10 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch2b_1407A7F10(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1)
{
    ScriptArg args[2];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    Script_CallEvent_141055BF0(vm, cb, args, 2, ctx, nullptr);
}

// @decomp va=0x140841d30 symbol=Script_Dispatch3a_140841D30 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3a_140841D30(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1, void* arg2)
{
    ScriptArg args[3];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    args[2].object = arg2;
    args[2].flags = 0;
    args[2].kind = 34;
    Script_CallEvent_141055BF0(vm, cb, args, 3, ctx, nullptr);
}

// @decomp va=0x140841ef0 symbol=Script_Dispatch3b_140841EF0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3b_140841EF0(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1, s32 arg2)
{
    ScriptArg args[3];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    args[2].object = nullptr;
    args[2].flags = 0;
    args[2].kind = 5;
    args[2].value = arg2;
    Script_CallEvent_141055BF0(vm, cb, args, 3, ctx, nullptr);
}

// @decomp va=0x1407a67d0 symbol=Script_Dispatch3c_1407A67D0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3c_1407A67D0(void* vm, void* cb, s32, s32, s32, s32 arg0, s32 arg1, s32 arg2)
{
    ScriptArg args[3];
    args[0].object = nullptr;
    args[0].flags = 0;
    args[0].kind = 5;
    args[0].value = arg0;
    args[1].object = nullptr;
    args[1].flags = 0;
    args[1].kind = 5;
    args[1].value = arg1;
    args[2].object = nullptr;
    args[2].flags = 0;
    args[2].kind = 5;
    args[2].value = arg2;
    Script_CallEvent_141055BF0(vm, cb, args, 3, nullptr, nullptr);
}

// @decomp va=0x1407a6000 symbol=Script_Dispatch3d_1407A6000 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Dispatch3d_1407A6000(void* vm, void* cb, s32, s32, void* ctx, void* arg0, s32 arg1, s32 arg2)
{
    ScriptArg args[3];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = nullptr;
    args[1].flags = 0;
    args[1].kind = 5;
    args[1].value = arg1;
    args[2].object = nullptr;
    args[2].flags = 0;
    args[2].kind = 5;
    args[2].value = arg2;
    Script_CallEvent_141055BF0(vm, cb, args, 3, ctx, nullptr);
}

// @decomp va=0x1408f51d0 symbol=Script_PushSysCheck_1408F51D0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_PushSysCheck_1408F51D0(ScriptContext* ctx)
{
    bool val = g_Sys8F5_1422D0710.vtbl->Check(&g_Sys8F5_1422D0710);
    sq_pushbool(ctx, val);
    ScriptState* state = ctx->m_pState;
    if (!state->m_nErrorFlag)
        return 1;
    Script_SetError_141055B50(state->m_pErrorCtx, ctx);
    return -1;
}

// @decomp va=0x140617950 symbol=Script_DispatchEnt_140617950 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_DispatchEnt_140617950(u8* self)
{
    if (self[0x505])
    {
        void* ev = g_pEvent_141721C28;
        if (ev)
        {
            void* inst = C_BaseEntity__GetScriptInstance_1407D9330(self);
            ScriptArg args[1];
            args[0].flags = 0;
            args[0].kind = 35;
            args[0].object = inst;
            Script_CallEvent_141055BF0(g_pScriptVM_14D4D9700, ev, args, 1, nullptr, nullptr);
        }
    }
}

// @decomp va=0x1405c2a90 symbol=CHLClient_Vfunc132_1405C2A90 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Vfunc132_1405C2A90(void*, void* arg)
{
    if (arg && g_pEvent_141720368)
    {
        ScriptArg args[1];
        args[0].flags = 0;
        args[0].kind = 34;
        args[0].object = arg;
        Script_CallEvent_141055BF0(g_pScriptVM_14D4151F0, g_pEvent_141720368, args, 1, nullptr, nullptr);
    }
}

// @decomp va=0x1408a60c0 symbol=Script_DispatchPair_1408A60C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_DispatchPair_1408A60C0(u8* self, u8* other)
{
    if (*reinterpret_cast<s32*>(self + 0xAE8) != 0x1000001)
    {
        void* otherInst = C_BaseEntity__GetScriptInstance_1407D9330(other);
        void* selfInst = C_BaseEntity__GetScriptInstance_1407D9330(self);
        ScriptArg args[2];
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].flags = 0;
        args[1].kind = 35;
        args[0].object = selfInst;
        args[1].object = otherInst;
        Script_CallEvent_141055BF0(g_pScriptVM_14D4D9700, self + 0xAE8, args, 2, nullptr, nullptr);
    }
}

// @decomp va=0x14078e990 symbol=Script_DispatchU64_14078E990 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_DispatchU64_14078E990(u8 idx, u64 val)
{
    void* ev = g_pEvent_1417202C8;
    if (ev)
    {
        char buf[0x40];
        V_snprintf_14047CBE0(buf, 0x40, "%llu", val);
        const char* s = g_Strings_14131A2A0[idx];
        if (!s)
            s = "<unknown>";
        ScriptArg args[2];
        args[0].flags = 0;
        args[0].kind = 34;
        args[1].flags = 0;
        args[1].kind = 34;
        args[0].object = const_cast<char*>(s);
        args[1].object = buf;
        Script_CallEvent_141055BF0(g_pScriptVM_14D4151F0, ev, args, 2, nullptr, nullptr);
    }
}
