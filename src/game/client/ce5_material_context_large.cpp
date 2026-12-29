#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SetContextEnabled.
// ---------------------------------------------------------------------------

namespace ClientMaterialContext
{
using namespace ScriptBinding;
struct Context;
struct MaterialSystem;
struct ContextMethods
{
    void* addRef;
    void (*release)(Context*);
    void* reserved[(0x508-16)/8];
    void (*setEnabled)(Context*, int, bool);
};
struct MaterialMethods
{
    void* reserved[0x3f0/8];
    Context* (*getContext)(MaterialSystem*);
};
struct MaterialSystem { MaterialMethods* methods; };
struct Context { ContextMethods* methods; };
struct AutoContext
{
    Context* context;
    ~AutoContext() { context->methods->release(context); }
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;

// @decomp va=0x1407b1590 symbol=SetContextEnabled_1407B1590 status=cleaned name=SetContextEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE int SetContextEnabled_1407B1590(VM* vm)
{
    int enabled = vm->args[2].integer;
    {
        AutoContext ctx = { g_MaterialSystem_14D40B378->methods->getContext(g_MaterialSystem_14D40B378) };
        ctx.context->methods->setEnabled(ctx.context, 0, enabled != 0);
    }
    return Finish(vm, 0);
}
}
