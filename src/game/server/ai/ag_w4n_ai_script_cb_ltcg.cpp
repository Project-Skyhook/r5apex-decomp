// @decomp-ltcg
// Server AI: script callback dispatch helper.
#include "tier0/platform.h"

namespace AgW4nAiScriptCbLtcg
{
struct SQObject
{
    void* ptr;
    u32 pad08;
    s16 flags;
    s16 kind;
};

static DECOMP_NOINLINE void PostNotify_140EF5CF0(void*, void* ent)
{
    volatile u8* p = static_cast<volatile u8*>(ent);
    if (p)
        *p = *p;
}

extern "C"
{
    extern void* g_Callback_1417292E8;
    extern void* g_VM_14D4EA680;
    void* GetScriptInstance_140B5EB70(void* ent);
    void CallScript_141055BF0(void* vm, void* fn, SQObject* argv, s32 argc, void* ctx, void* out);
}
} // namespace AgW4nAiScriptCbLtcg

using namespace AgW4nAiScriptCbLtcg;

// @decomp va=0x140e86b40 size=97 status=cleaned symbol=AI_RunScriptCallback_140E86B40 name=shared_vfunc_e86b40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_RunScriptCallback_140E86B40(void* self)
{
    void* cb = g_Callback_1417292E8;
    if (cb)
    {
        void* inst = GetScriptInstance_140B5EB70(self);
        SQObject arg;
        arg.flags = 0;
        arg.kind = 35;
        arg.ptr = inst;
        CallScript_141055BF0(g_VM_14D4EA680, cb, &arg, 1, nullptr, nullptr);
    }
    PostNotify_140EF5CF0(nullptr, self);
}
