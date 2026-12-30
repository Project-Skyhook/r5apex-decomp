// @decomp-flags /fp:precise
#include "vscript/script_variant.h"

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
extern "C" void* ScriptInstance_140B5EB70(void*);

static FORCEINLINE bool AsBoolean(const Variant& result)
{
    bool ok;
    switch (result.kind)
    {
    case 0: ok = false; break;
    case 1: ok = result.number != 0.0f; break;
    case 5: ok = result.integer != 0; break;
    case 6: ok = result.value; break;
    default: ok = false; break;
    }
    return ok;
}

extern "C" void* g_Notify_141725BF8;
extern "C" void* g_CheckPair_141725BD8;
}

// @decomp va=0x140bf2090 symbol=CheckPlayerPair_140BF2090 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckPlayerPair_140BF2090(void* self, void* other)
{
    void* callback = g_CheckPair_141725BD8;
    if (callback)
    {
        Variant result;
        result.object = nullptr;
        result.flags = 0;
        result.kind = 35;
        Variant args[2];
        void* second = ScriptInstance_140B5EB70(other);
        void* first = ScriptInstance_140B5EB70(self);
        args[0].flags = 0;
        args[0].kind = 35;
        args[0].object = first;
        args[1].flags = 0;
        args[1].kind = 35;
        args[1].object = second;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, args, 2, &result, nullptr);
        if (!AsBoolean(result))
            return false;
    }
    return true;
}

// @decomp va=0x140b5f310 symbol=NotifyEntity_140B5F310 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyEntity_140B5F310(void* self, void* other, void* data, int, int flags)
{
    void* callback = g_Notify_141725BF8;
    if (callback)
    {
        Variant result;
        result.flags = 0;
        result.kind = 35;
        result.object = nullptr;
        Variant args[3];
        void* second = other ? ScriptInstance_140B5EB70(other) : nullptr;
        void* first = ScriptInstance_140B5EB70(self);
        args[0].flags = 0;
        args[1].flags = 0;
        args[2].flags = 0;
        args[0].kind = 35;
        args[1].kind = 35;
        args[2].kind = 5;
        args[0].object = second;
        args[1].object = first;
        args[2].object = nullptr;
        args[2].integer = flags;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, args, 3, &result, nullptr);
        if (!AsBoolean(result))
            return;
    }
    using Notify = void (*)(void*, void*, void*, int, int, float);
    auto methods = *reinterpret_cast<void***>(self);
    reinterpret_cast<Notify>(methods[128])(self, other, data, 3, flags, 0.0f);
}
