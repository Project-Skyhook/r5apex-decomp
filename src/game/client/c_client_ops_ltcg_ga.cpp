// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_free_values.h"
#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utl_tree_rotation32.h"

// --- Merged from c_client_ops_ltcg_ga.cpp ---
namespace ag_u0 {
// Client entities: CUtlRBTree value-cleanup and clear routines.

namespace
{
using namespace TreeValueCleanup;
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType g_Tree_1422D3B30;
extern "C" void TreeClear_14070F210();
static DECOMP_NOINLINE Node* TreeLinks_140711E40(TreeType*, s32 index);

template<bool LoadRootPair>
static FORCEINLINE void FreeTree_1422D3B30()
{
    constexpr s32 invalid = -1;
    s32 i = LoadRootPair
        ? static_cast<s32>(*reinterpret_cast<volatile u64*>(&g_Tree_1422D3B30.m_Root))
        : g_Tree_1422D3B30.m_Root;
    while (TreeLinks_140711E40(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140711E40(nullptr, i)->m_Left;

    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_1422D3B30.m_pElements[i].m_pad));
        if (TreeLinks_140711E40(nullptr, i)->m_Right != invalid)
        {
            i = TreeLinks_140711E40(nullptr, i)->m_Right;
            while (TreeLinks_140711E40(nullptr, i)->m_Left != invalid)
                i = TreeLinks_140711E40(nullptr, i)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_140711E40(nullptr, i)->m_Parent;
            while (TreeLinks_140711E40(nullptr, TreeLinks_140711E40(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140711E40(nullptr, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070F210();
}

static DECOMP_NOINLINE Node* TreeLinks_140711E40(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1422D3B30.m_pElements[index];
}
}

// @decomp va=0x14070d540 symbol=PurgeAndDeleteTree_14070D540 status=cleaned name=CUtlRBTree::PurgeAndDeleteElements_14070D540 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_14070D540()
{
    FreeTree_1422D3B30<false>();
}

namespace
{
struct KeyValuesPool
{
    struct Methods
    {
        void* reserved[2];
        void (*Free)(KeyValuesPool*, void*);
    }* methods;
};
extern "C" KeyValuesPool g_KeyValuesPool_141F105C0;
extern "C" void DestroyKeyValues_140473210(void*);
extern "C" void PurgeTree_14070D6C0();
}

// @decomp va=0x1406e15b0 symbol=ClearKeyValuesTree_1406E15B0 status=cleaned name=ClearKeyValuesTree subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearKeyValuesTree_1406E15B0()
{
    constexpr s32 invalid = -1;
    s32 i = g_Tree_1422D3B30.m_Root;
    while (TreeLinks_140711E40(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140711E40(nullptr, i)->m_Left;

    while (i != invalid)
    {
        void* settings = *reinterpret_cast<void**>(g_Tree_1422D3B30.m_pElements[i].m_pad + 8);
        if (settings)
        {
            DestroyKeyValues_140473210(settings);
            g_KeyValuesPool_141F105C0.methods->Free(&g_KeyValuesPool_141F105C0, settings);
        }
        if (TreeLinks_140711E40(nullptr, i)->m_Right != invalid)
        {
            i = TreeLinks_140711E40(nullptr, i)->m_Right;
            while (TreeLinks_140711E40(nullptr, i)->m_Left != invalid)
                i = TreeLinks_140711E40(nullptr, i)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_140711E40(nullptr, i)->m_Parent;
            while (TreeLinks_140711E40(nullptr, TreeLinks_140711E40(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140711E40(nullptr, i)->m_Parent;
            }
            i = parent;
        }
    }
    PurgeAndDeleteTree_14070D540();
    PurgeTree_14070D6C0();
}
} // namespace ag_u0

// --- Merged from c_client_ops_ltcg_ga_10.cpp ---
namespace ag_u1 {
// Source Engine client entities: LTCG entity factory Create() stubs and
// 16-bit CUtlRBTree rotations.

namespace AgW5bClientLtcg
{
struct IMemAlloc
{
    virtual void  Reserved() = 0;
    virtual void* Alloc(size_t size) = 0;
};

struct FactObjD80
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0xD80 - 0x30];
};

struct FactEnt5fa
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x742 - 0x30];
    u16    m_wId742;
    u8     m_pad744[0xA40 - 0x744];
};

struct FactEnt6d8
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x742 - 0x30];
    u16    m_wId742;
    u8     m_pad744[0xA80 - 0x744];
};

struct Node24
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x10];
}; // 0x18

struct Tree16
{
    u8      m_pad00[0x08];
    Node24* m_pElements; // +0x08
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20
};

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace AgW5bClientLtcg

using namespace AgW5bClientLtcg;

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14d40b538;
    extern void*      g_pEnt88a_16859e480;
    extern Tree16     g_Tree_142327de0;

    extern void* g_vtbl_88a0_1414554b8;
    extern void* g_vtbl_88a1_141452be8;
    extern void* g_vtbl_88a2_141455c48;
    extern void* g_vtbl_88a3_14144d278;
    extern void* g_vtbl_88a4_141453668;
    extern void* g_vtbl_88init_1414555b8;

    extern void* g_vtbl_5fa0_1413d7c30;
    extern void* g_vtbl_5fa1_1413cb290;
    extern void* g_vtbl_5fa2_1413d7060;
    extern void* g_vtbl_5fa3_1413dc750;
    extern void* g_vtbl_5fa4_1413e5238;

    extern void* g_vtbl_6d80_1413f3530;
    extern void* g_vtbl_6d81_1413f7058;
    extern void* g_vtbl_6d82_1413f1788;
    extern void* g_vtbl_6d83_1413faab0;
    extern void* g_vtbl_6d84_1413f2160;

    extern IMemAlloc* InitMemAlloc_140462930();
    extern void       MemSet_14119FFD0(void* dst, s32 val, size_t n);
    extern void       Ent88a_Ctor_140886A00(void* self);
    extern void       BaseEnt_Ctor_1406161B0(void* self);
    extern void       Ent6d8_Ctor_1405B8F00(void* self);

    extern void g_rhSink_140000001(u16 id);
    extern DECOMP_NOINLINE void ReleaseHandle_1405C8870(void* unused, u16 id)
    {
        (void)unused;
        g_rhSink_140000001(id);
    }
}

namespace AgW5bClientLtcg
{
static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    IMemAlloc* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = InitMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    return alloc;
}

static FORCEINLINE void* MemAllocZero(size_t size)
{
    void* mem = GetMemAlloc()->Alloc(size);
    MemSet_14119FFD0(mem, 0, size);
    return mem;
}

template <typename T>
static FORCEINLINE void* ReturnAdjusted(T* p, void* result)
{
    if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p))))
        return nullptr;
    return result;
}

static DECOMP_NOINLINE Node24* TreeLinks_1409015C0(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node24*>(&nil) : &g_Tree_142327de0.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree16(u16 elem)
{
    u16 right = TreeLinks_1409015C0(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_1409015C0(nullptr, right)->m_Left;
    g_Tree_142327de0.m_pElements[elem].m_Right = nr;
    if (TreeLinks_1409015C0(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_1409015C0(nullptr, right)->m_Left;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_1409015C0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(right * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142327de0.m_Root)
    {
        if (TreeLinks_1409015C0(nullptr, TreeLinks_1409015C0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_142327de0.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree16(u16 elem)
{
    u16 left = TreeLinks_1409015C0(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_1409015C0(nullptr, left)->m_Right;
    g_Tree_142327de0.m_pElements[elem].m_Left = nl;
    if (TreeLinks_1409015C0(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_1409015C0(nullptr, left)->m_Right;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_1409015C0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(left * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142327de0.m_Root)
    {
        if (TreeLinks_1409015C0(nullptr, TreeLinks_1409015C0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_142327de0.m_pElements[TreeLinks_1409015C0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_142327de0.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142327de0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW5bClientLtcg

// @decomp va=0x14088ad00 symbol=CreateEnt88a_14088AD00 status=cleaned name=sub_14088ad00 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateEnt88a_14088AD00(s32 entnum, s32 serialNum)
{
    FactObjD80* p = static_cast<FactObjD80*>(MemAllocZero(0xD80));
    if (p)
    {
        Ent88a_Ctor_140886A00(p);
        void* res = &p->vtbl18;
        p->vtbl00 = &g_vtbl_88a0_1414554b8;
        g_pEnt88a_16859e480 = p;
        p->vtbl10 = &g_vtbl_88a1_141452be8;
        *static_cast<void**>(res) = &g_vtbl_88a2_141455c48;
        p->vtbl20 = &g_vtbl_88a3_14144d278;
        p->vtbl28 = &g_vtbl_88a4_141453668;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(g_vtbl_88init_1414555b8)(p, entnum, serialNum, true);
        return ReturnAdjusted(p, res);
    }
    return nullptr;
}

// @decomp va=0x1405fada0 symbol=CreateEnt5fa_1405FADA0 status=cleaned name=sub_1405fada0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateEnt5fa_1405FADA0(s32 entnum, s32 serialNum)
{
    FactEnt5fa* p = static_cast<FactEnt5fa*>(MemAllocZero(0xA40));
    if (p)
    {
        BaseEnt_Ctor_1406161B0(p);
        u16 id = p->m_wId742;
        p->vtbl00 = &g_vtbl_5fa0_1413d7c30;
        p->vtbl10 = &g_vtbl_5fa1_1413cb290;
        p->vtbl18 = &g_vtbl_5fa2_1413d7060;
        p->vtbl20 = &g_vtbl_5fa3_1413dc750;
        p->vtbl28 = &g_vtbl_5fa4_1413e5238;
        if (id != 0xFFFFu && id != 0xFFFDu)
            ReleaseHandle_1405C8870(nullptr, id);
        p->m_wId742 = 0xFFFDu;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(p->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, &p->vtbl18);
    }
    return nullptr;
}

// @decomp va=0x1406d8df0 symbol=CreateEnt6d8_1406D8DF0 status=cleaned name=sub_1406d8df0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateEnt6d8_1406D8DF0(s32 entnum, s32 serialNum)
{
    FactEnt6d8* p = static_cast<FactEnt6d8*>(MemAllocZero(0xA80));
    if (p)
    {
        Ent6d8_Ctor_1405B8F00(p);
        u16 id = p->m_wId742;
        p->vtbl00 = &g_vtbl_6d80_1413f3530;
        p->vtbl10 = &g_vtbl_6d81_1413f7058;
        p->vtbl18 = &g_vtbl_6d82_1413f1788;
        p->vtbl20 = &g_vtbl_6d83_1413faab0;
        p->vtbl28 = &g_vtbl_6d84_1413f2160;
        if (id != 0xFFFFu && id != 0xFFFDu)
            ReleaseHandle_1405C8870(nullptr, id);
        p->m_wId742 = 0xFFFDu;
        reinterpret_cast<void (*)(void*, s32, s32, bool)>(p->vtbl00[0x100 / 8])(p, entnum, serialNum, true);
        return ReturnAdjusted(p, &p->vtbl18);
    }
    return nullptr;
}

// @decomp va=0x140903340 symbol=RbRotateLeft_140903340 status=cleaned name=sub_140903340 subsys=client_entities
extern "C" DECOMP_NOINLINE void RbRotateLeft_140903340(Tree16*, u16 elem)
{
    RotateLeft_Tree16(elem);
}

// @decomp va=0x140903490 symbol=RbRotateRight_140903490 status=cleaned name=sub_140903490 subsys=client_entities
extern "C" DECOMP_NOINLINE void RbRotateRight_140903490(Tree16*, u16 elem)
{
    RotateRight_Tree16(elem);
}
} // namespace ag_u1

// --- Merged from c_client_ops_ltcg_ga_11.cpp ---
namespace ag_u2 {
// CHLClient entity-list query helpers (LTCG).

namespace
{
struct GlobalVars_cl
{
    u8 pad00[0x34];
    s32 m_maxClients;
};

struct EntInfo_cl
{
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0C[0x14];
};

struct PlayerSub_cl
{
    u8 pad00[0x2220];
    void* m_pObj2220;
};

struct PlayerSubWithIdx_cl
{
    u8 pad00[0x38];
    s32 m_nIdx38;
    u8 pad3C[0x2220 - 0x3C];
    void* m_pObj2220;
};

struct PlayerVtbl_cl
{
    u8 pad00[0x550];
    PlayerSub_cl* (*GetSub)(void* self);
};
struct Player_cl { PlayerVtbl_cl* vtbl; };

struct EntVtbl_cl
{
    u8 pad00[0x30];
    Player_cl* (*GetPlayer)(void* self);
};
struct Ent_cl { EntVtbl_cl* vtbl; };

extern "C" {
    extern GlobalVars_cl* g_pGlobals_cl;
    extern EntInfo_cl g_ClientEntities_141F33F58[];
    extern void* g_pCacheMgr_cl;
    extern const char* g_strSink_cl(s32 idx);
    extern DECOMP_NOINLINE const char* GetCachedStr_14068db80(void* unused, s32 idx)
    {
        (void)unused;
        return g_strSink_cl(idx);
    }
}

static __forceinline Ent_cl* GetClientEntity_cl(s32 i)
{
    if (i >= 1 && i <= g_pGlobals_cl->m_maxClients)
    {
        s64 idx = static_cast<s64>(i);
        if (idx <= -2)
            return static_cast<Ent_cl*>(g_ClientEntities_141F33F58[0x3FFE - idx].m_pEntity);
        else if (idx >= 0)
            return static_cast<Ent_cl*>(g_ClientEntities_141F33F58[idx].m_pEntity);
    }
    return nullptr;
}
} // namespace

// @decomp va=0x1405c1fd0 size=217 status=cleaned symbol=CHLClient_GetAllSubObjects
extern "C" DECOMP_NOINLINE void CHLClient_GetAllSubObjects(void* /*self*/, s32* outCount, void** outList)
{
    *outCount = 0;
    for (s32 i = 1; i <= g_pGlobals_cl->m_maxClients; ++i)
    {
        Ent_cl* e = GetClientEntity_cl(i);
        if (e)
        {
            Player_cl* p = e->vtbl->GetPlayer(e);
            if (p)
            {
                PlayerSub_cl* s = p->vtbl->GetSub(p);
                if (s && s->m_pObj2220)
                {
                    outList[(*outCount)++] = s->m_pObj2220;
                }
            }
        }
    }
}

// @decomp va=0x1405c2180 size=225 status=cleaned symbol=CHLClient_FindSubObjectName
extern "C" DECOMP_NOINLINE const char* CHLClient_FindSubObjectName(void* /*self*/, void* target)
{
    for (s32 i = 1; i <= g_pGlobals_cl->m_maxClients; ++i)
    {
        Ent_cl* e = GetClientEntity_cl(i);
        if (e)
        {
            Player_cl* p = e->vtbl->GetPlayer(e);
            if (p)
            {
                PlayerSubWithIdx_cl* s = reinterpret_cast<PlayerSubWithIdx_cl*>(p->vtbl->GetSub(p));
                if (s && s->m_pObj2220 == target)
                {
                    if (g_pCacheMgr_cl)
                        return GetCachedStr_14068db80(g_pCacheMgr_cl, s->m_nIdx38);
                    return "";
                }
            }
        }
    }
    return nullptr;
}
} // namespace ag_u2

// --- Merged from c_client_ops_ltcg_ga_2.cpp ---
namespace ag_u3 {
// Client entities: CUtlRBTree value-cleanup and clear routine.

namespace
{
using namespace TreeValueCleanup;
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType g_Tree_1422C8CF0;
extern "C" void TreeClear_14070F8A0();
static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index);

static FORCEINLINE void FreeTree_1422C8CF0()
{
    constexpr s32 invalid = -1;
    s32 i = g_Tree_1422C8CF0.m_Root;
    while (TreeLinks_1407121A0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_1407121A0(nullptr, i)->m_Left;

    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_1422C8CF0.m_pElements[i].m_pad));
        if (TreeLinks_1407121A0(nullptr, i)->m_Right != invalid)
        {
            i = TreeLinks_1407121A0(nullptr, i)->m_Right;
            while (TreeLinks_1407121A0(nullptr, i)->m_Left != invalid)
                i = TreeLinks_1407121A0(nullptr, i)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_1407121A0(nullptr, i)->m_Parent;
            while (TreeLinks_1407121A0(nullptr, TreeLinks_1407121A0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_1407121A0(nullptr, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070F8A0();
}

static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1422C8CF0.m_pElements[index];
}
}

// @decomp va=0x14070f720 symbol=PurgeAndDeleteTree_14070F720 status=cleaned name=CUtlRBTree::PurgeAndDeleteElements_14070F720 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_14070F720()
{
    FreeTree_1422C8CF0();
}
} // namespace ag_u3

// --- Merged from c_client_ops_ltcg_ga_3.cpp ---
namespace ag_u4 {
// Client entities: CUtlRBTree value-cleanup and clear routine.

namespace
{
using namespace TreeValueCleanup;
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType g_Tree_142323380;
extern "C" void TreeClear_1408FE960();
static DECOMP_NOINLINE Node* TreeLinks_140901340(TreeType*, s32 index);

static FORCEINLINE void FreeTree_142323380()
{
    constexpr s32 invalid = -1;
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&g_Tree_142323380.m_Root);
    s32 i = static_cast<s32>(rootAndCount);
    while (TreeLinks_140901340(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140901340(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { s32 index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_142323380.m_pElements[i].m_pad));
        if (TreeLinks_140901340(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_140901340(nullptr, i)->m_Right;
            while (TreeLinks_140901340(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_140901340(nullptr, next.index)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_140901340(nullptr, i)->m_Parent;
            while (TreeLinks_140901340(nullptr, TreeLinks_140901340(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140901340(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    TreeClear_1408FE960();
}

static DECOMP_NOINLINE Node* TreeLinks_140901340(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_142323380.m_pElements[index];
}
}

// @decomp va=0x1408ecc00 symbol=PurgeAndDeleteTree_1408ECC00 status=cleaned name=CUtlRBTree::PurgeAndDeleteElements_1408ECC00 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_1408ECC00()
{
    FreeTree_142323380();
}
} // namespace ag_u4

// --- Merged from c_client_ops_ltcg_ga_4.cpp ---
namespace ag_u5 {
// Client entities: CUtlRBTree right-rotation routine.

namespace
{
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType g_Tree_1422D3B30;
static DECOMP_NOINLINE Node* TreeLinks_140711E40(TreeType*, s32 index);

static FORCEINLINE void RotateRight_Tree(s32 elem)
{
    s32 left = TreeLinks_140711E40(nullptr, elem)->m_Left;
    g_Tree_1422D3B30.m_pElements[elem].m_Left = TreeLinks_140711E40(nullptr, left)->m_Right;
    if (TreeLinks_140711E40(nullptr, left)->m_Right != -1)
    {
        s32 child = TreeLinks_140711E40(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_1422D3B30).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = TreeLinks_140711E40(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_1422D3B30).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_1422D3B30.m_Root)
    {
        if (TreeLinks_140711E40(nullptr, TreeLinks_140711E40(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_1422D3B30.m_pElements[TreeLinks_140711E40(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_1422D3B30.m_pElements[TreeLinks_140711E40(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_1422D3B30.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_1422D3B30).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_1422D3B30).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}

static DECOMP_NOINLINE Node* TreeLinks_140711E40(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1422D3B30.m_pElements[index];
}
}

// @decomp va=0x1407148a0 symbol=RotateRight_1407148A0 status=cleaned name=CUtlRBTree::RotateRight_1407148A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_1407148A0(TreeType*, s32 elem)
{
    RotateRight_Tree(elem);
}
} // namespace ag_u5

// --- Merged from c_client_ops_ltcg_ga_5.cpp ---
namespace ag_u6 {
// Client entities: CUtlRBTree right-rotation routine.

namespace
{
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType g_Tree_1422C8CF0;
static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index);

static FORCEINLINE void RotateRight_Tree(s32 elem)
{
    s32 left = TreeLinks_1407121A0(nullptr, elem)->m_Left;
    g_Tree_1422C8CF0.m_pElements[elem].m_Left = TreeLinks_1407121A0(nullptr, left)->m_Right;
    if (TreeLinks_1407121A0(nullptr, left)->m_Right != -1)
    {
        s32 child = TreeLinks_1407121A0(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = TreeLinks_1407121A0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_1422C8CF0.m_Root)
    {
        if (TreeLinks_1407121A0(nullptr, TreeLinks_1407121A0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_1422C8CF0.m_pElements[TreeLinks_1407121A0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_1422C8CF0.m_pElements[TreeLinks_1407121A0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_1422C8CF0.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}

static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1422C8CF0.m_pElements[index];
}
}

// @decomp va=0x140714f60 symbol=RotateRight_140714F60 status=cleaned name=CUtlRBTree::RotateRight_140714F60 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_140714F60(TreeType*, s32 elem)
{
    RotateRight_Tree(elem);
}
} // namespace ag_u6

// --- Merged from c_client_ops_ltcg_ga_6.cpp ---
namespace ag_u7 {
// Client entities: CUtlRBTree right-rotation routine.

namespace
{
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType g_Tree_142323380;
static DECOMP_NOINLINE Node* TreeLinks_140901340(TreeType*, s32 index);

static FORCEINLINE void RotateRight_Tree(s32 elem)
{
    s32 left = TreeLinks_140901340(nullptr, elem)->m_Left;
    g_Tree_142323380.m_pElements[elem].m_Left = TreeLinks_140901340(nullptr, left)->m_Right;
    if (TreeLinks_140901340(nullptr, left)->m_Right != -1)
    {
        s32 child = TreeLinks_140901340(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_142323380).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = TreeLinks_140901340(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_142323380).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_142323380.m_Root)
    {
        if (TreeLinks_140901340(nullptr, TreeLinks_140901340(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_142323380.m_pElements[TreeLinks_140901340(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_142323380.m_pElements[TreeLinks_140901340(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_142323380.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_142323380).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_142323380).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}

static DECOMP_NOINLINE Node* TreeLinks_140901340(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_142323380.m_pElements[index];
}
}

// @decomp va=0x140903220 symbol=RotateRight_140903220 status=cleaned name=CUtlRBTree::RotateRight_140903220 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_140903220(TreeType*, s32 elem)
{
    RotateRight_Tree(elem);
}
} // namespace ag_u7
