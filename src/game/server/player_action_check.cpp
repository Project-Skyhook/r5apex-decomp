#include <intrin.h>
// @decomp-flags /fp:precise
#include "vscript/script_variant.h"
#include "game/server/entity_handle_lookup.h"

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

extern "C" void* g_CheckPair_141725BD8;

struct Globals
{
    byte pad[0x10];
    float time;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" unsigned g_ModeOffset_1423880E0;
template<class T>
static FORCEINLINE T& Field(byte* data, size_t offset)
{
    return *reinterpret_cast<T*>(data + offset);
}
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(handle)];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
}

// @decomp va=0x140be70c0 symbol=CheckPlayerAction_140BE70C0 status=cleaned name=CheckPlayerAction subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* CheckPlayerAction_140BE70C0(byte* self)
{
    byte* state = Field<byte*>(self, 0x5f08);
    const unsigned mode = Field<unsigned>(state, g_ModeOffset_1423880E0);
    if (mode != 1 && mode != 3)
        return nullptr;
    if (self[0x499] || !self[0x5cc5])
        return nullptr;

    unsigned handle;
    _addcarry_u32(0, Field<unsigned>(self, 0x1770), 0, &handle);
    const auto* object = Resolve(handle);
    if (!object || object[0xb52] || Resolve(Field<unsigned>(self, 0x310)))
        return nullptr;

    void* callback = g_CheckPair_141725BD8;
    if (callback)
    {
        Variant result;
        result.flags = 0;
        result.kind = 35;
        result.object = nullptr;
        Variant args[2];
        void* second = ScriptInstance_140B5EB70(self);
        void* first = ScriptInstance_140B5EB70(self);
        args[0].flags = 0;
        args[0].kind = 35;
        args[0].object = first;
        args[1].flags = 0;
        args[1].kind = 35;
        args[1].object = second;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, args, 2, &result, nullptr);
        if (!AsBoolean(result))
            return nullptr;
    }
    return 0.2f > (g_Globals_14D4EC368->time - Field<float>(self, 0x6234)) ? nullptr : self;
}
