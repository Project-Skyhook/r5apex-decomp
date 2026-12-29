// Client entities (< 200 B): zero-call entity, menu, and prediction helpers.
#include "tier0/platform.h"

extern "C" u8 __ImageBase;

namespace AgW1cLeaf
{

struct HashSlot867
{
    u64 key;
    u64 pad08;
    u8* val;
    u64 pad18;
};

struct HandleEntry
{
    void* ptr;
    u32 serial;
    u32 pad0C;
    u8 pad10[0x10];
};

union CBaseHandle
{
    u32 raw;
    struct
    {
        u16 index;
        u16 serial;
    };
};

struct ConVar
{
    u8 pad00[0x6c];
    s32 value;
};

struct Vec3
{
    float x, y, z;
};

struct PanelNode786
{
    u8 pad00[0x18];
    PanelNode786* parent;
};

struct PanelInner786
{
    u8 pad00[0xa8];
    PanelNode786* root;
};

struct PanelData786
{
    u8 pad00[0x28];
    void* result;
};

struct PanelHolder786
{
    u8 pad00[0x48];
    PanelInner786* inner;
    PanelData786* data;
};

struct PanelArg786
{
    u32 flags;
    u32 pad04;
    PanelHolder786* holder;
};

struct InitNode716
{
    u8 pad00[0x18];
    InitNode716* next;
    u8 pad20[0x40];
    u8 initialized;
    u8 pad61[0x07];
    void (*initFn)();
};

extern "C"
{
    extern HandleEntry g_HandleTable_141F33F58[];
    extern CBaseHandle g_hPredPlayer_141732B04;
    extern ConVar* g_pPredCvar_1422E4428;
    extern u8 g_Sentinel786_142337A70;
    extern u32 g_Off867_1423880E0;

    void* Check626_1405A7500(void* ent);
}

static DECOMP_FORCEINLINE u8* ResolveGlobalHandle(const CBaseHandle& h)
{
    if (h.raw == 0xffffffffu)
        return nullptr;
    HandleEntry* e = &g_HandleTable_141F33F58[h.index];
    if (e->serial != h.serial)
        return nullptr;
    return static_cast<u8*>(e->ptr);
}

} // namespace AgW1cLeaf

using namespace AgW1cLeaf;

// @decomp va=0x1407861b0 symbol=FindMenu_1407861B0 status=cleaned name=sub_1407861b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindMenu_1407861B0(PanelArg786* arg)
{
    if (!arg || !(arg->flags & 0x408000u))
        return nullptr;
    PanelHolder786* holder = arg->holder;
    PanelData786* data = holder->data;
    if (!data)
        return nullptr;
    PanelNode786* node = holder->inner->root;
    PanelNode786* sent = reinterpret_cast<PanelNode786*>(&g_Sentinel786_142337A70);
    if (node == sent)
        goto found;
    if ((reinterpret_cast<u64>(node) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (PanelNode786* p = node->parent; p; p = p->parent)
    {
        if (p == sent)
            goto found;
    }
    return nullptr;
found:
    return data->result;
}

// @decomp va=0x14071b9c0 symbol=CPrediction_SetLocalViewAngles_14071B9C0 status=cleaned name=CPrediction::SetLocalViewAngles subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_SetLocalViewAngles_14071B9C0(void* unused, const Vec3* angles)
{
    (void)unused;
    u8* player = ResolveGlobalHandle(g_hPredPlayer_141732B04);
    if (player && g_pPredCvar_1422E4428->value != 0)
    {
        *reinterpret_cast<float*>(player + 0x2188) = angles->x;
        *reinterpret_cast<float*>(player + 0x218c) = angles->y;
        *reinterpret_cast<float*>(player + 0x2190) = angles->z;
    }
}

static DECOMP_FORCEINLINE u8* ResolveHandleU32(u32 h)
{
    u32 i = static_cast<u16>(h);
    if (h != 0xffffffffu && g_HandleTable_141F33F58[i].serial == (h >> 16))
        return static_cast<u8*>(g_HandleTable_141F33F58[i].ptr);
    return nullptr;
}

// @decomp va=0x140854090 symbol=GetHandleFlag854_140854090 status=cleaned name=sub_140854090 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 GetHandleFlag854_140854090(const u8* self)
{
    if (ResolveHandleU32(*reinterpret_cast<const u32*>(self + 0x2860)))
        return self[0x286c];
    if (ResolveHandleU32(*reinterpret_cast<const u32*>(self + 0x2898)))
        return self[0x28a8];
    return 0;
}

static DECOMP_FORCEINLINE u8* ResolveHandleSimple(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    HandleEntry* e = &g_HandleTable_141F33F58[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return static_cast<u8*>(e->ptr);
}

// @decomp va=0x14063be20 symbol=SharedOwnerFlag750_14063BE20 status=cleaned name=shared_vfunc_63be20 subsys=client_entities
extern "C" DECOMP_NOINLINE bool SharedOwnerFlag750_14063BE20(const u8* self)
{
    u8* owner = ResolveHandleSimple(*reinterpret_cast<const u32*>(self + 0x118));
    if (owner && (owner[0x750] & 1u))
        return true;
    return (self[0x750] & 1u) != 0;
}

// @decomp va=0x140867d60 symbol=HashLookup867_140867D60 status=cleaned name=sub_140867d60 subsys=client_entities
extern "C" DECOMP_NOINLINE void** HashLookup867_140867D60(u8* self, void** out)
{
    u64 key = *reinterpret_cast<u64*>(self + 0x2130);
    u8* base = &__ImageBase;
    HashSlot867* table = reinterpret_cast<HashSlot867*>(base + 0x27240b30);
    u32 idx = static_cast<u32>(key) & 0x3ffffu;
    u8* val;
    while (true)
    {
        u64 k = table[idx].key;
        if (k == key)
        {
            val = table[idx].val;
            break;
        }
        if (k == 0)
        {
            val = nullptr;
            break;
        }
        idx = (idx + 1u) & 0x3ffffu;
    }
    s64 slotIdx = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(val + 8) + g_Off867_1423880E0);
    *out = reinterpret_cast<void**>(base + 0x2859d630)[slotIdx];
    return out;
}

// @decomp va=0x140716330 symbol=RunInitChain716_140716330 status=cleaned name=sub_140716330 subsys=client_entities
extern "C" DECOMP_NOINLINE void RunInitChain716_140716330(InitNode716* node)
{
    do
    {
        if (!node->initialized)
        {
            node->initFn();
            node->initialized = 1;
        }
        node = node->next;
    } while (node);
}

// @decomp va=0x140626ba0 symbol=GetCheckedEnt626_140626BA0 status=cleaned name=sub_140626ba0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetCheckedEnt626_140626BA0(const u8* self)
{
    if (!(self[0x3ec] & 1u))
        return nullptr;
    u32 h = *reinterpret_cast<const u32*>(self + 0x1300);
    u8* ent = nullptr;
    if (h != 0xffffffffu)
    {
        u32 idx = static_cast<u16>(h);
        if (g_HandleTable_141F33F58[idx].serial == (h >> 16))
            ent = static_cast<u8*>(g_HandleTable_141F33F58[idx].ptr);
    }
    if (!ent)
        return nullptr;
    if (!Check626_1405A7500(ent))
        return nullptr;
    return ent;
}
