#include <intrin.h>
#include "tier0/platform.h"

namespace
{

struct EntitySlot
{
    void* entity;
    s32 serial;
    u8 pad_0C[0x14];
};

extern "C" {
    extern EntitySlot g_EntityList_141F33F58[];
}

static FORCEINLINE void* ResolveHandle(u32 h)
{
    u32 rawHandle;
    _addcarry_u32(0, h, 0, &rawHandle);
    h = rawHandle;
    if (h == 0xFFFFFFFFu)
        return nullptr;
    const u16 index = static_cast<u16>(h);
    EntitySlot* e = &g_EntityList_141F33F58[index];
    return (e->serial == static_cast<s32>(h >> 16)) ? e->entity : nullptr;
}

struct DependencyNode
{
    u32 id;
    float readyTime;
    u32 pad_08;
    s32 generation;
    u32 pad_10;
};
struct GlobalVars { u8 pad_00[0x10]; float time; };
struct DependencyManager
{
    u8 pad_00[0x08];
    u8* nodes;
    u8 pad_10[0x48];
    s32 generation;
};
struct ChildIterVtbl { u8 pad_00[0x18]; u16 (*Get)(void* self); };
struct ChildIter { ChildIterVtbl* vtbl; };
struct DependencyEntity { u8 pad_00[0x20]; ChildIter child; };
struct DependencyOwner { u8 pad_00[0x118]; u32 ownerHandle; };
struct HandleResVtbl { u8 pad_00[0x30]; DependencyOwner* (*Get)(void* self); };
struct HandleRes { HandleResVtbl* vtbl; };
struct DependencyRegistryMethods { u8 pad_00[0x18]; HandleRes* (*Find)(void* self, const u32* id); };
struct DependencyRegistry { DependencyRegistryMethods* vtbl; };
extern "C" DependencyRegistry g_DependencyRegistry_1421B3FA8;
extern "C" GlobalVars* g_Globals_14171F448;
}

// @decomp va=0x1406b4110 symbol=VisitDependentNode_1406B4110 status=cleaned name=VisitDependentNode subsys=client_entities
extern "C" DECOMP_NOINLINE void VisitDependentNode_1406B4110(DependencyManager* self, DependencyNode* node, s32* count, DependencyNode** out)
{
    if (node->generation == self->generation)
        return;
    u32 id = node->id;
    HandleRes* hr = g_DependencyRegistry_1421B3FA8.vtbl->Find(&g_DependencyRegistry_1421B3FA8, &id);
    if (hr)
    {
        DependencyOwner* obj = hr->vtbl->Get(hr);
        if (obj)
        {
            auto* ent = static_cast<DependencyEntity*>(ResolveHandle(obj->ownerHandle));
            if (ent)
            {
                u16 idx = ent->child.vtbl->Get(&ent->child);
                if (idx != 0xFFFFu)
                {
                    u16 idx2 = ent->child.vtbl->Get(&ent->child);
                    VisitDependentNode_1406B4110(self, reinterpret_cast<DependencyNode*>(self->nodes + idx2 * sizeof(DependencyNode)), count, out);
                }
            }
        }
    }
    if (node->readyTime <= g_Globals_14171F448->time)
    {
        s32 c = *count;
        node->generation = self->generation;
        out[c] = node;
        *count = c + 1;
    }
}
