// Animation: builds Squirrel arrays of linked script entities.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;
struct Methods
{
    void* reserved[174];
    void* (*get)(Entity*);
};
struct Entity
{
    Methods* methods;
    u8 gap[0x9d8];
    u32 first, second;
    u8 reserved[0x1c];
    u32 next[256];
    u32 targets[256];
};
struct Entities
{
    u8 reserved[0xa94];
    u32 groups[64];
    u32 count;
};
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
extern "C" Entry Entries_141F33F58[];
extern "C" Entities* Entities_168160A78;

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        Entry& entry = Entries_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}


struct Variant
{
    void* object;
    unsigned data;
    unsigned short flags, type;
};
extern "C" bool g_LinksEnabled_14D41277E;
extern "C" void* g_ScriptVM_14D4D9700;
extern "C" void CreateArray_1410570A0(void*, Variant*, bool);
extern "C" void* GetScriptObject_1407D9330(Entity*);
extern "C" void Append_141056D80(void*, void*, const Variant*);

static FORCEINLINE void AddLinks(u32 link, Variant* out)
{
    while (link != 0x3fff)
    {
        u32 index = link >> 8;
        u32 slot;
        _addcarry_u32(0, u8(link), 0, &slot);
        if (index < Entities_168160A78->count)
        {
            Entity* group = Resolve(Entities_168160A78->groups[index]);
            if (group)
            {
                Entity* target = Resolve(group->targets[slot]);
                if (target)
                {
                    Variant value;
                    value.flags = 0;
                    value.type = 35;
                    value.object = GetScriptObject_1407D9330(target);
                    Append_141056D80(g_ScriptVM_14D4D9700, out->object, &value);
                }
            }
        }
        Entity* group = Resolve(Entities_168160A78->groups[size_t(link) >> 8]);
        if (!group)
            break;
        link = group->next[slot];
    }
    _ReadWriteBarrier();
}
}

// @decomp va=0x1407db6e0 symbol=GetLinks_1407DB6E0 status=cleaned name=GetLinks_7DB6E0 subsys=animation
extern "C" DECOMP_NOINLINE Variant* GetLinks_1407DB6E0(Entity* self, Variant* out)
{
    void* vm = g_ScriptVM_14D4D9700;
    out->type = 0;
    out->flags = 0;
    out->object = nullptr;
    CreateArray_1410570A0(vm, out, true);
    if (g_LinksEnabled_14D41277E)
        AddLinks(self->first, out);
    return out;
}

// @decomp va=0x1407db830 symbol=GetLinks_1407DB830 status=cleaned name=GetLinks_7DB830 subsys=animation
extern "C" DECOMP_NOINLINE Variant* GetLinks_1407DB830(Entity* self, Variant* out)
{
    void* vm = g_ScriptVM_14D4D9700;
    out->type = 0;
    out->flags = 0;
    out->object = nullptr;
    CreateArray_1410570A0(vm, out, true);
    if (g_LinksEnabled_14D41277E)
        AddLinks(self->second, out);
    return out;
}
