#include "game/client/entity_root_parent.h"
#include "tier0/pointer_bits.h"

namespace
{
union EntityHandle
{
    u32 raw;
    struct { u16 index, serial; };
};

struct ScriptArg
{
    void* object;
    u32 reserved;
    u16 flags;
    u16 kind;
};

struct ScriptArray
{
    void* object;
    u32 reserved;
    u32 count;
};

extern "C" void* g_pScriptVM_14D4D9700;
extern "C" void Sq_CreateArray_1410570A0(void*, ScriptArray*, bool);
extern "C" void* C_BaseEntity__GetScriptInstance_1407D9330(void*);
extern "C" void Sq_ArrayPush_141056D80(void*, void*, ScriptArg*);
}

// @decomp va=0x14086aec0 size=179 symbol=Ent_BuildScriptArray_14086AEC0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE ScriptArray* Ent_BuildScriptArray_14086AEC0(u8* self, ScriptArray* __restrict out)
{
    out->count = 0;
    out->object = nullptr;
    Sq_CreateArray_1410570A0(g_pScriptVM_14D4D9700, out, true);
    auto* handles = reinterpret_cast<EntityHandle*>(self + 0x3b38);
    for (int i = 0; i < 4; ++i)
    {
        EntityHandle handle = *PointerOps::ThroughSimd(handles + i);
        if (handle.raw != 0xffffffffu)
        {
            auto* entry = &g_entList_141f33f58[handle.raw & 0xffff];
            if (entry->serial == handle.raw >> 16 && entry->ent)
            {
                ScriptArg arg;
                arg.flags = 0;
                arg.kind = 35;
                arg.object = C_BaseEntity__GetScriptInstance_1407D9330(entry->ent);
                Sq_ArrayPush_141056D80(g_pScriptVM_14D4D9700, out->object, &arg);
            }
        }
    }
    return out;
}
