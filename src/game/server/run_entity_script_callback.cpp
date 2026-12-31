// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_cast.h"
#include "vscript/script_variant.h"

using namespace ScriptCallback;

extern "C" void* g_Callback_1417292E8;
extern "C" void* GetScriptInstance_140B5EB70(void*);

namespace
{
struct EdictState
{
    byte reserved[0x40];
    short flags[65536];
};

struct Globals
{
    byte reserved[0x10];
    float time;
    byte pad[0x64];
    EdictState* edicts;
};

struct ItemOwner
{
    byte reserved[0x58];
    short edict;
    byte pad[0x1218 - 0x5a];
    float updated;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" void* g_ItemUpdate_141726158;

struct Owner
{
    byte reserved[0x16cc];
    u32 handles[3];
    byte pad[0x171a - 0x16d8];
    bool pendingCallback;
};

extern "C" void* g_PendingCallback_1417292C8;
extern "C" void ClearLinkedOwner_14101F360(void*, Owner*);
}

// @decomp va=0x140cd7e20 size=78 symbol=RunEntityScriptCallback_140CD7E20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RunEntityScriptCallback_140CD7E20(void* entity)
{
    void* callback = g_Callback_1417292E8;
    if (callback)
    {
        void* instance = GetScriptInstance_140B5EB70(entity);
        Variant argument;
        argument.flags = 0;
        argument.kind = 35;
        argument.object = instance;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &argument, 1, nullptr, nullptr);
    }
}

// @decomp va=0x140cd5c70 size=211 symbol=ClearLinksAndRunCallback_140CD5C70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearLinksAndRunCallback_140CD5C70(Owner* self)
{
    for (u32& handle : self->handles)
    {
        if (void* target = ServerHandles::ResolveEntity<void>(handle))
            ClearLinkedOwner_14101F360(target, self);
    }
    if (self->pendingCallback && g_PendingCallback_1417292C8)
    {
        void* instance = GetScriptInstance_140B5EB70(self);
        Variant argument;
        argument.flags = 0;
        argument.kind = 35;
        argument.object = instance;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, g_PendingCallback_1417292C8, &argument, 1, nullptr, nullptr);
        self->pendingCallback = false;
    }
}

// @decomp va=0x140c44810 size=179 symbol=RunItemUpdateCallback_140C44810 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RunItemUpdateCallback_140C44810(ItemOwner* self)
{
    Globals* globals = g_Globals_14D4EC368;
    if (self->updated != globals->time)
    {
        if (self->edict != -1)
            _InterlockedOr16(&globals->edicts->flags[self->edict], 0x200);
        self->updated = globals->time;
    }

    auto* retained = PointerOps::ThroughCarry(self);
    void* callback = g_ItemUpdate_141726158;
    if (callback)
    {
        void* instance = retained ? GetScriptInstance_140B5EB70(retained) : nullptr;
        Variant argument;
        argument.flags = 0;
        argument.kind = 35;
        argument.object = instance;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &argument, 1, nullptr, nullptr);
    }
}
