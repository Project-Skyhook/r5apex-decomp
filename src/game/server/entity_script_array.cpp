#include "tier0/index_bits.h"
#include "game/server/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Owner { u8 pad[0x6f70]; u32 handles[4]; };
struct ScriptArg
{
    void* object;
    u8 reserved[4];
    u16 flags;
    u16 kind;
};

using ScriptArray = ScriptArg;

extern "C" void* g_pScriptVM_14D4EA680;
extern "C" void Sq_CreateArray_1410570A0(void*, ScriptArray*, bool);
extern "C" void* CBaseEntity__GetScriptInstance_140B5EB70(void*);
extern "C" bool Sq_ArrayPush_141056D80(void*, void*, ScriptArg*);
}

// @decomp va=0x140bf6640 size=182 symbol=Ent_BuildScriptArray_140BF6640 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE ScriptArray* Ent_BuildScriptArray_140BF6640(Owner* self, ScriptArray* __restrict out)
{
    out->flags = 0;
    out->kind = 0;
    out->object = nullptr;
    Sq_CreateArray_1410570A0(g_pScriptVM_14D4EA680, out, true);
    auto* handles = self->handles;
    for (int i = 0; i < 4; ++i)
    {
        u32 handle = *PointerOps::ThroughSimd(handles + i);
        auto* entity = [handle]() -> u8*
        {
            if (handle == ~0u)
                return nullptr;
            const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(IndexOps::ThroughCarry(handle))];
            if (entry.serial == handle >> 16)
                return PointerOps::ThroughSimd(entry.entity);
            return nullptr;
        }();
        if (entity)
        {
            ScriptArg arg;
            arg.flags = 0;
            arg.kind = 35;
            arg.object = CBaseEntity__GetScriptInstance_140B5EB70(PointerOps::ThroughCarry(entity));
            Sq_ArrayPush_141056D80(g_pScriptVM_14D4EA680, out->object, &arg);
        }
    }
    return out;
}
