// @decomp-flags /favor:AMD64
#include "vscript/script_numeric.h"
#include "tier0/sized_delete.h"

using namespace ScriptNumeric;

namespace
{
struct Context { Value* key; Value* view; Value* move; void* reserved; };
struct Input
{
    struct Methods
    {
        void* pad[31];
        void (*Enable)(Input*, bool);
    }* methods;
};
struct Manager { void* reserved; VM* vm; };
extern "C" Input* g_Input_167F508D8;
struct ContextStack
{
    Context entries[8];
    size_t count;
};
static_assert(offsetof(ContextStack, count) == 0x100, "Context count layout");
extern "C" ContextStack g_ContextStack_1647B56A0;
extern "C" Manager* g_Manager_14D4D9700;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void Release_140B34440(void*, Value*);

static FORCEINLINE void Destroy(Value* value)
{
    if (value)
    {
        if (value->type & 0x8000000)
            Release_140B34440(reinterpret_cast<byte*>(g_Manager_14D4D9700->vm->shared) + 0x4050, value);
        operator_delete_sized(value, sizeof(Value));
    }
}
}

// @decomp va=0x140784de0 symbol=PopHudInputContext_140784DE0 status=cleaned name=PopHudInputContext subsys=client_entities
extern "C" DECOMP_NOINLINE void PopHudInputContext_140784DE0()
{
    if (!g_ContextStack_1647B56A0.count)
    {
        DevWarning_8ddb70("%s: The hud input callback stack is empty.", "Script_HudInput_PopContext");
        return;
    }
    g_Input_167F508D8->methods->Enable(g_Input_167F508D8, false);
    const size_t previous = g_ContextStack_1647B56A0.count;
    const auto* source = &g_ContextStack_1647B56A0.entries[previous - 1];
    const Context context = *source;
    --g_ContextStack_1647B56A0.count;
    Destroy(context.key);
    Destroy(context.view);
}
