// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utl_tree_free_values.h"
#include <emmintrin.h>
#include "vscript/script_numeric.h"
#include <string.h>
#include "tier1/utl_buffer_purge.h"
#include "vscript/script_instance.h"

// --- Merged from zqce_linked.cpp ---
namespace src_m0 {
// Client entities: client and server implementations for update linked entities.

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}
struct Entity
{
    byte pad[0x870];
    Matrix transform;
};
template<int MatchOffset>
struct LinkedEntity : Entity
{
    byte reserved[MatchOffset - sizeof(Entity)];
    int group;
};
template<int MatchOffset>
struct EntityList
{
    LinkedEntity<MatchOffset>** entities;
    s64 allocation, grow;
    int count;
};
extern "C" EntityList<0xa14> g_Entities_16434DBD8;
extern "C" EntityList<0xaa8> g_Entities_16447CB48;
extern "C" void ComputeOrigin_14061F810(Entity*);
extern "C" void Invert_14042B470(const Matrix*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" void SetParent_14061AE90(Entity*, Entity*, int, int);
extern "C" void SetOrigin_14061E9A0(Entity*, const Vector*);
extern "C" void SetAngles_14061ECA0(Entity*, const Vector*);

template<int MatchOffset>
static FORCEINLINE void UpdateGroup(EntityList<MatchOffset>& list, int group, Entity* parent)
{
    s64 count = list.count;
    if (count <= 0) return;
    for (s64 index = 0; index < count; ++index)
    {
        auto* child = list.entities[index];
        if (child->group != group)
            continue;
        ComputeOrigin_14061F810(parent);
        ComputeOrigin_14061F810(child);
        Vector origin, angles;
        Matrix inverse;
        alignas(16) Matrix relative;
        Invert_14042B470(&parent->transform, &inverse);
        __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
        __m128 i = LoadRow(inverse.rows[0]);
        __m128 j = LoadRow(inverse.rows[1]);
        __m128 k = LoadRow(inverse.rows[2]);
        __m128 b = LoadRow(child->transform.rows[1]);
        __m128 a = LoadRow(child->transform.rows[0]);
        __m128 c = LoadRow(child->transform.rows[2]);
        __m128 row0 = MultiplyRow(i, a, b, c, mask);
        _mm_store_ps(relative.rows[0], row0);
        __m128 row1 = MultiplyRow(j, a, b, c, mask);
        _mm_store_ps(relative.rows[1], row1);
        __m128 row2 = MultiplyRow(k, a, b, c, mask);
        _mm_store_ps(relative.rows[2], row2);
        MatrixAngles_14042AAA0(&relative, &angles);
        
        origin.x = _mm_cvtss_f32(_mm_shuffle_ps(row0, row0, 255));
        origin.y = _mm_cvtss_f32(_mm_shuffle_ps(row1, row1, 255));
        origin.z = _mm_cvtss_f32(_mm_shuffle_ps(row2, row2, 255));
        const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(child));
        SetParent_14061AE90(reinterpret_cast<Entity*>(_mm_cvtsi128_si64(address)), nullptr, 0, 0);
        SetOrigin_14061E9A0(child, &origin);
        SetAngles_14061ECA0(child, &angles);
    }
}
}

// @decomp va=0x1405e2870 symbol=UpdateLinkedEntities_1405E2870 status=cleaned name=UpdateLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateLinkedEntities_1405E2870(int group, Entity* parent)
{
    UpdateGroup(g_Entities_16434DBD8, group, parent);
}

// @decomp va=0x1406ca360 symbol=UpdateLinkedEntities_1406CA360 status=cleaned name=UpdateLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateLinkedEntities_1406CA360(int group, Entity* parent)
{
    UpdateGroup(g_Entities_16447CB48, group, parent);
}
} // namespace src_m0

// --- Merged from zqce_list18.cpp ---
namespace src_m1 {
// Client entities: allocates and initializes a linked-list node, growing backing memory when needed.

namespace
{
using Index = int;
struct Node
{
    long long value;
    Index previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct List
{
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(List& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= (Index)-1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" int g_FailedGrowth_1696DDCC0;
extern "C" int g_InvalidNode_1696DDC38;

extern "C" List g_List_1422D7D10;

// @decomp va=0x14070e3e0 symbol=NewListNode_14070E3E0 status=cleaned name=NewListNode subsys=client_entities
extern "C" Index NewListNode_14070E3E0(void)
{
    List* list = &g_List_1422D7D10;
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696DDCC0 < 10)
                    ++g_FailedGrowth_1696DDCC0;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696DDC38 < 10)
                ++g_InvalidNode_1696DDC38;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    list->memory[index].next = index;
    list->memory[index].previous = index;
    return index;
}
} // namespace src_m1

// --- Merged from zqce_list32.cpp ---
namespace src_m2 {
// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct ClientList_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern ClientList_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" ClientList_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct ClientList_Iterator
{
    u16 index;

    ClientList_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct ClientLinkedList
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    volatile s64 m_nGrowSize; // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    ClientList_Iterator m_LastAlloc; // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const ClientList_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE ClientList_Iterator next(const ClientList_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? ClientList_Iterator(idx) : ClientList_Iterator(0xffff);
    }

    FORCEINLINE ClientList_Iterator first() const
    {
        return !valid(0) ? ClientList_Iterator(0xffff) : ClientList_Iterator(0);
    }
};

struct ClientList_Elem32
{
    u64 m_Data[3];      // +0x00
    u16 m_Previous;  // +0x18
    u16 m_Next;      // +0x1a
    u32 m_pad1c;     // +0x1c
}; // sizeof = 0x20
static_assert(sizeof(ClientList_Elem32) == 0x20, "ClientList_Elem32 must be 32 bytes");

template<typename Elem, s64 MinGrow>
static __forceinline void ClientList_Grow(ClientLinkedList<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 ClientList_AllocInternal(ClientLinkedList<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        ClientList_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            ClientList_Grow<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }

        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern ClientLinkedList<ClientList_Elem32> g_list_141F2F590;
extern int g_overflow_1696CE880;
extern int g_invalid_1696D32B8;

// @decomp va=0x1406b6a50 symbol=UtlLinkedList16_AllocGlobal_141F2F590 status=cleaned name=UtlLinkedList16_AllocGlobal subsys=client_entities
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_141F2F590()
{
    return ClientList_AllocInternal<ClientList_Elem32, 1>(&g_list_141F2F590, g_overflow_1696CE880, g_invalid_1696D32B8);
}
} // namespace src_m2

// --- Merged from zqce_list_settings.cpp ---
namespace src_m3 {
// Client UI: applies KeyValues settings to a PlayerListItem panel.

namespace ClientListSettings
{
struct Panel
{
    struct Table
    {
        void* (*GetVPanel)(Panel*);
        void* pad[23];
        const char* (*GetName)(Panel*);
    }* methods;
    byte pad08[0xe0 - 8];
    int color;
    byte padE4[0x474 - 0xe4];
    int font;
    byte pad478[0x6d4 - 0x478];
    int defaultFont;
    int defaultColor;
    Panel* controls[12];
};

struct PanelSystem
{
    struct Table
    {
        void* pad[33];
        int (*GetChildCount)(PanelSystem*, void*);
        void* (*GetChild)(PanelSystem*, void*, int);
        void* pad2[43];
        Panel* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};

extern "C" PanelSystem* g_PanelSystem_14D40B358;
extern "C" char g_ModuleName_167F4FAF0[];
extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_LabelType_142883478;
extern "C" byte g_ImageType_142886C50;
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void BaseApplySettings_140946BF0(Panel*, void*);

static FORCEINLINE Panel* FindChild(Panel* panel, const char* name)
{

    for (int index = 0; ; ++index)
    {
        PanelSystem* system = g_PanelSystem_14D40B358;
        int count = system ? system->methods->GetChildCount(system, panel->methods->GetVPanel(panel)) : 0;
        if (index >= count)
            break;
        system = g_PanelSystem_14D40B358;
        auto* methods = system->methods;
        auto child = methods->GetChild(system, panel->methods->GetVPanel(panel), index);
        Panel* item = methods->GetPanel(system, child, g_ModuleName_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->GetName(item), name))
        {
            return item;
        }
    }
    return nullptr;
}

static FORCEINLINE Panel* FindControl(Panel* panel, const char* name, const void* type)
{
    return DynamicCast_14119FA5C(FindChild(panel, name), 0, &g_PanelType_1428825B0, type, 0);
}

// @decomp va=0x140932140 symbol=PlayerListItem_ApplySettings status=cleaned name=PlayerListItem::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerListItem_ApplySettings(Panel* self, void* settings)
{
    BaseApplySettings_140946BF0(self, settings);
    self->defaultFont = self->font;
    self->defaultColor = self->color;
    self->controls[0] = FindControl(self, "LblLevel", &g_LabelType_142883478);
    self->controls[1] = FindControl(self, "ColumnLineMic", &g_LabelType_142883478);
    self->controls[2] = FindControl(self, "ColumnLineLevel", &g_LabelType_142883478);
    self->controls[3] = FindControl(self, "ImgBackground", &g_ImageType_142886C50);
    self->controls[4] = FindControl(self, "ImgBackgroundNeutral", &g_ImageType_142886C50);
    self->controls[6] = FindControl(self, "ImgGen", &g_ImageType_142886C50);
    self->controls[7] = FindControl(self, "ImgGenOverlay", &g_ImageType_142886C50);
    self->controls[8] = FindControl(self, "LblGen", &g_LabelType_142883478);
    self->controls[9] = FindControl(self, "ImgMic", &g_ImageType_142886C50);
    self->controls[10] = FindControl(self, "CoopIcon", &g_ImageType_142886C50);
    self->controls[11] = FindControl(self, "ImgPartyLeader", &g_ImageType_142886C50);
}
}
} // namespace src_m3

// --- Merged from zqce_lookup.cpp ---
namespace src_m4 {
// Client UI: refreshes registered GameUI panel instances.
namespace ClientPanelLookup
{
struct Panel { byte pad[0x428]; s64 child; };
struct Registry
{
    struct Table
    {
        void* reserved[19];
        void* (*Find)(Registry*, s64);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* reserved[78];
        Panel* (*GetPanel)(Surface*, void*, const char*);
    }* methods;
};
struct Scheme
{
    struct Table
    {
        void* reserved[2];
        void (*Reload)(Scheme*);
    }* methods;
};
struct GameUI
{
    byte pad[0x308];
    s64 handles[5];
};
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" Scheme* g_Scheme_14D40B3A8;
extern "C" char g_Module_167F4FAF0[];
extern "C" int GetMode_14092B210(void*);
extern "C" void Prepare_140939A50(void*);
extern "C" void Refresh_140927B60(Panel*);

static FORCEINLINE Panel* Lookup(s64 handle)
{
    if (handle != -1)
    {
        auto* gui = g_VGui_14D40B3C0;
        void* entry = gui->methods->Find(gui, handle);
        if (entry)
        {
            auto* surface = g_PanelSurface_14D40B358;
            return surface->methods->GetPanel(surface, entry, g_Module_167F4FAF0);
        }
    }
    return nullptr;
}

// @decomp va=0x140939b40 symbol=RefreshPanels_140939B40 status=cleaned name=RefreshPanels subsys=client_entities
extern "C" DECOMP_NOINLINE void RefreshPanels_140939B40(void* self)
{
    Prepare_140939A50(self);
    int index = GetMode_14092B210(g_pGameUI_14D4DCFE8);
    if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[index]))
        Refresh_140927B60(panel);
    if (g_pGameUI_14D4DCFE8)
        if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[4]))
            Refresh_140927B60(panel);
    g_Scheme_14D40B3A8->methods->Reload(g_Scheme_14D40B3A8);
}

}
} // namespace src_m4

// --- Merged from zqce_model_groups.cpp ---
namespace src_m5 {
// Client entities: clears ModelFX group entries and resets the group tree.

namespace
{
using TreeType = UtlTree::CUtlRBTree<int, 32>;
using Node = UtlTree::RBNode<int, 32>;
using GroupTree = ContainerPurge::Tree<int>;

struct Group
{
    void* name;
    GroupTree entries;
    void* owner;
};

extern "C" Node* TreeLinks_140711F50(TreeType*, int);
extern "C" void TreeClear_14070D7B0(TreeType*);
extern "C" void FreeEntries_14070F2C0(GroupTree*);
extern "C" void ClearEntries_14070F460(GroupTree*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

struct GroupPayload
{
    static FORCEINLINE void Reset(GroupTree& tree)
    {
        ClearEntries_14070F460(&tree);
        tree.freeHead = -1;
        BufferCleanup::Purge(tree.memory);
        tree.lastAllocated = -1;
    }

    static FORCEINLINE void Release(u8* fields)
    {
        auto* group = reinterpret_cast<Group**>(fields)[1];
        if (group)
        {
            FreeEntries_14070F2C0(&group->entries);
            Reset(group->entries);
            Reset(group->entries);
            BufferCleanup::Purge(group->entries.memory);
            SizedDelete_14117FCF0(group, sizeof(Group));
        }
    }
};
}

// @decomp va=0x14070a5b0 symbol=ClearGroups_14070A5B0 status=cleaned name=ModelFX_ClearGroups subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearGroups_14070A5B0(TreeType* tree)
{
    using namespace TreeValueCleanup;
    constexpr int invalid = int(-1);
    int i = tree->m_Root;
    while (TreeLinks_140711F50(tree, i)->m_Left != invalid)
        i = TreeLinks_140711F50(tree, i)->m_Left;

    // Free values in order, keeping the links intact until the final clear.
    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        s64 index = i;
        alloc->Free(*reinterpret_cast<void**>(tree->m_pElements[index].m_pad));
        GroupPayload::Release(tree->m_pElements[index].m_pad);
        int right = TreeLinks_140711F50(tree, index)->m_Right;
        Node* current = TreeLinks_140711F50(tree, i);
        if (right != invalid)
        {
            i = current->m_Right;
            while (TreeLinks_140711F50(tree, i)->m_Left != invalid)
                i = TreeLinks_140711F50(tree, i)->m_Left;
        }
        else
        {
            int parent = current->m_Parent;
            while (TreeLinks_140711F50(tree, TreeLinks_140711F50(tree, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140711F50(tree, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070D7B0(tree);
}
} // namespace src_m5

// --- Merged from zqce_model_sequence.cpp ---
namespace src_m6 {
// Client resolve sequence.

namespace ClientModelLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    void* gap[34];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, Context*);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D413E20;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            cache->methods->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" int FindSequence_14033DBC0(Context*, const char*);
extern "C" int FindActivity_1407BF4F0(Context*, const char*);
extern "C" int LookupSequence_14033DD20(Context*, const char*);
extern "C" int SelectSequence_140B405D0(int, int (*)(), Context*, int, bool, void*, int, int);
extern "C" int SequenceSeed_1405A9A30();
}
using namespace ClientModelLookup;

// @decomp va=0x1408e6210 symbol=ResolveSequence_1408E6210 status=cleaned name=ResolveSequence subsys=client_entities
extern "C" DECOMP_NOINLINE bool ResolveSequence_1408E6210(int index, const char* name, int* result)
{
    void* model = g_models_14D413E20->methods->Find(g_models_14D413E20, index);
    if (!model)
        return false;
    u16 handle = g_models_14D413E20->methods->GetHandle(g_models_14D413E20, model);
    Context ctx;
    ctx.header = nullptr;
    ctx.aux = nullptr;
    ctx.size = 0;
    ctx.block = nullptr;
    void* header = g_cache_14D40B328->methods->GetHeader(g_cache_14D40B328, handle, &ctx);
    Init_14033D8B0(&ctx, 0, header, g_cache_14D40B328);
    if (Valid_14033D9C0(&ctx))
    {
        int seq = FindSequence_14033DBC0(&ctx, name);
        if (seq < 0)
        {
            int activity = FindActivity_1407BF4F0(&ctx, name);
            if (activity != -1)
                seq = SelectSequence_140B405D0(0, SequenceSeed_1405A9A30, &ctx, activity, false, nullptr, 0, -1);
            else
            {
                seq = LookupSequence_14033DD20(&ctx, name);
                if (seq < 0)
                    return false;
            }
        }
        if (seq != -1)
        {
            *result = seq;
            return true;
        }
    }
    return false;
}
} // namespace src_m6

// --- Merged from zqce_motion.cpp ---
namespace src_m7 {
// Client UI: vector interpolation, easing curves, and opacity sampling helpers.
struct ClientVector { float x, y, z; };

// @decomp va=0x1406b4d20 symbol=ClientLinearVector status=cleaned subsys=client_entities
extern "C" ClientVector ClientLinearVector(const ClientVector& start, const ClientVector& delta, float time, float duration)
{
    float t = time / duration;
    return { t * delta.x + start.x, t * delta.y + start.y, t * delta.z + start.z };
}

// @decomp va=0x1406b5b00 symbol=ClientCubicEaseOut status=cleaned subsys=client_entities
extern "C" float ClientCubicEaseOut(float start, float delta, float time, float duration)
{
    float t = time / duration - 1.f;
    return (t*t*t + 1.f) * delta + start;
}

// @decomp va=0x1406b5b90 symbol=ClientEaseInBack status=cleaned subsys=client_entities
extern "C" float ClientEaseInBack(float start, float delta, float time, float duration)
{
    float t = time / duration;
    return t*t * (2.70158f*t - 1.70158f) * delta + start;
}


// @decomp va=0x140736ce0 symbol=ClientSampleOpacity status=cleaned subsys=client_entities
extern "C" float ClientSampleOpacity(void*, const unsigned char* state)
{
    float duration = *reinterpret_cast<const float*>(state + 0x38);
    float time = *reinterpret_cast<const float*>(state + 0x3c);
    float start = state[0x45], end = state[0x46];
    return start + (time / duration) * (end - start);
}
} // namespace src_m7

// --- Merged from zqce_newnode_90d610.cpp ---
namespace src_m8 {
// CUtlRBTree node allocation and pool growth helpers.

namespace ClientTreeStorage
{
struct Allocator
{
    virtual void Unknown0() = 0;
    virtual void* Alloc(u64) = 0;
    virtual void Unknown2() = 0;
    virtual void* Realloc(void*, u64) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
struct Node { u64 value; u16 parent, tag, left, right; };

struct Tree
{
    Node* nodes;
    s64 count, grow;
    u32 reserved;
    u16 freeHead, root, used, last;
    Node* base;
    struct Iterator
    {
        u16 value;
        FORCEINLINE Iterator(u16 i) : value(i) {}
        FORCEINLINE operator u16() const { return value; }
    };
    FORCEINLINE bool Valid(u16 i) const { return i < u16(count); }
    FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
    FORCEINLINE Iterator After(u16 i) const { return Valid(i + 1) ? Iterator(i + 1) : Iterator(-1); }
    FORCEINLINE Iterator Next() const
    {
        return Valid(last) ? After(last) : First();
    }
    FORCEINLINE void Grow()
    {
        if (grow < 0) return;
        s64 size = count, wanted = count + 1;
        if (grow)
            size = (1 + (wanted - 1) / grow) * grow;
        else
        {
            if (!size) size = 2;
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        count = size;
        if (nodes)
            nodes = static_cast<Node*>(MemAlloc()->Realloc(nodes, count * sizeof(Node)));
        else
        {
            auto bytes = count * sizeof(Node);
            nodes = static_cast<Node*>(MemAlloc()->Alloc(bytes));
        }
    }
};
}
using namespace ClientTreeStorage;

extern "C" int g_GrowFailures_1696E95B4;
extern "C" int g_IndexFailures_1696E96C0;

// @decomp va=0x14090D610 symbol=TreeNewNode_14090D610 status=cleaned name=sub_14090d610 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_14090D610(Tree* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696E95B4 < 10) ++g_GrowFailures_1696E95B4;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696E96C0 < 10) ++g_IndexFailures_1696E96C0;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}
} // namespace src_m8

// --- Merged from zqce_newtree_140711fe0.cpp ---
namespace src_m9 {
// Client entities: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[4];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" Tree g_Tree_1422C8CF0;

// @decomp va=0x140711fe0 symbol=NewTreeNode_140711FE0 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" Index NewTreeNode_140711FE0()
{
    Tree* tree = &g_Tree_1422C8CF0;
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m9

// --- Merged from zqce_newtree_140901170.cpp ---
namespace src_m10 {
// Client entities: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[4];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline bool Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return false;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return false;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
    return true;
}

extern "C" Tree g_Tree_142323380;

// @decomp va=0x140901170 symbol=NewTreeNode_140901170 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" Index NewTreeNode_140901170()
{
    Tree* tree = &g_Tree_142323380;
    Index index;
    if (tree->firstFree == -1)
    {
        Index last = tree->last.index;
        unsigned limit = (unsigned)tree->capacity;
        auto next = [](unsigned i, unsigned n) -> Iterator {
            if (i < n)
            {
                Iterator r(-1);
                if (++i < n) r.index = i;
                return r;
            }
            return n ? Iterator(0) : Iterator(-1);
        };
        Iterator it = next(last, limit);
        if ((unsigned)it.index >= limit)
        {
            if (Grow(*tree))
            {
                limit = (unsigned)tree->capacity;
                last = tree->last.index;
            }
            it = next(last, limit);
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m10

// --- Merged from zqce_npcarray.cpp ---
namespace src_m11 {
// Squirrel binding collecting client NPCs matching a class name and subclass array.

namespace
{
using namespace ScriptNumeric;
struct Npc
{
    byte fields[0x518];
    const char* name;
    byte pad[0x730 - 0x520];
    bool hidden;
    byte pad2[0x1a38 - 0x731];
    int subclass;
};
struct List
{
    Npc** entries;
    s64 capacity, grow;
    int count;
};
struct Variant
{
    union { s64 raw; int integer; };
    int reserved;
    int type;
};
extern "C" List g_Npcs_14231EB30;
extern "C" void* g_Script_14D4D9700;
extern "C" byte names_1647CCF48[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" int ArrayCount_1410573F0(void*, Value*);
extern "C" void ArrayElement_141056E90(void*, Value*, int, Variant*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(Npc*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


}

// @decomp va=0x1408cd2c0 symbol=GetNPCArrayByClassAndSubclass_1408CD2C0 status=cleaned name=GetNPCArrayByClassAndSubclass subsys=client_entities
extern "C" DECOMP_NOINLINE int GetNPCArrayByClassAndSubclass_1408CD2C0(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    Value subclasses = vm->args[2];
    if (subclasses.type != 0x08000040)
        Error_1408DDB70("Argument #3 of GetNPCArrayByClassAndSubclass must be an array\n");
    int count = ArrayCount_1410573F0(g_Script_14D4D9700, &subclasses);
    NewArray_141062040(vm, 0);
    int available = g_Npcs_14231EB30.count;
    auto** cursor = available > _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)) ? g_Npcs_14231EB30.entries : nullptr;
    auto key = Intern_14047BD30(names_1647CCF48, name);
    for (int i = 0; i < g_Npcs_14231EB30.count; ++i, ++cursor)
    {
        if ((*cursor)->hidden || key != (*cursor)->name)
            continue;
        for (int j = 0; j < count; ++j)
        {
            Variant item;
            item.type = 0;
            item.raw = 0;
            ArrayElement_141056E90(g_Script_14D4D9700, &subclasses, j, &item);
            auto* entity = *cursor;
            if (entity->subclass != item.integer)
                continue;
            if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(entity))))
                break;
            Value* instance = GetInstance_1407D9330(entity);
            if (!instance)
                break;
            auto* active = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(vm))));
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = active->top++;
            Value* slot = active->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
            break;
        }
    }
    return 1;
}
} // namespace src_m11

// --- Merged from zqce_npcs_ex.cpp ---
namespace src_m12 {
// Squirrel binding filtering client NPCs by class, team, filter, radius, and subclass array.

namespace
{
using namespace ScriptNumeric;
struct Npc
{
    void** methods;
    byte fields[0x518 - 8];
    const char* name;
    byte pad[0x730 - 0x520];
    bool hidden;
    byte pad2[0x1a38 - 0x731];
    int subclass;
};
struct List
{
    Npc** entries;
    s64 capacity, grow;
    int count;
};
struct Vector { float x, y, z; };
struct Variant
{
    union { s64 raw; int integer; };
    int reserved;
    short type;
    short flags;
};
extern "C" void* g_Script_14D4D9700;
extern "C" int ArrayCount_1410573F0(void*, Value*);
extern "C" void ArrayElement_141056E90(void*, Value*, int, Variant*);
extern "C" List g_Npcs_14231EB30;
extern "C" List g_Entities_14233FEF8;
extern "C" bool Matches_14082D8A0(int, int);
extern "C" byte names_1647CCF48[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(Npc*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


}

// @decomp va=0x1408cd840 symbol=GetNPCArrayWithSubclassEx_1408CD840 status=cleaned name=GetNPCArrayWithSubclassEx subsys=client_entities
extern "C" DECOMP_NOINLINE int GetNPCArrayWithSubclassEx_1408CD840(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    // The script bindings require numeric team, filter and radius arguments.
    int team, filter;
    if (vm->args[2].type & 0x4000000)
        team = vm->args[2].type == 0x5000004 ? int(vm->args[2].number) : vm->args[2].integer;
    if (vm->args[3].type & 0x4000000)
        filter = vm->args[3].type == 0x5000004 ? int(vm->args[3].number) : vm->args[3].integer;
    Vector* origin = vm->args[4].type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&vm->args[4]) + 4) : nullptr;
    float radius;
    if (vm->args[5].type & 0x4000000)
        radius = vm->args[5].type == 0x5000002 ? float(vm->args[5].integer) : vm->args[5].number;
    float distance = radius * radius;
    Value subclasses = vm->args[6];
    if (subclasses.type != 0x08000040)
        Error_1408DDB70("Argument #7 of GetNPCArrayWithSubclassEx must be an array\n");
    int count = ArrayCount_1410573F0(g_Script_14D4D9700, &subclasses);
    NewArray_141062040(vm, 0);
    auto** cursor = g_Npcs_14231EB30.count > 0 ? g_Npcs_14231EB30.entries : nullptr;
    int match = strcmp(name, "any");
    auto key = Intern_14047BD30(names_1647CCF48, name);
    for (int i = 0; i < g_Npcs_14231EB30.count; ++i, ++cursor)
    {
        Npc* entity = *cursor;
        if (entity->hidden)
            continue;
        int id = reinterpret_cast<int(*)(Npc*)>(entity->methods[88])(entity);
        if (team > -1 && team != id)
            continue;
        if (filter > -1 && !Matches_14082D8A0(filter, id))
            continue;
        bool found = false;
        for (int j = 0; j < count; ++j)
        {
            Variant item;
            item.type = 0;
            item.flags = 0;
            item.raw = 0;
            ArrayElement_141056E90(g_Script_14D4D9700, &subclasses, j, &item);
            if (entity->subclass == item.integer)
            {
                found = true;
                break;
            }
        }
        if (!found)
            continue;
        if (match && key != entity->name)
            continue;
        if (radius > 0.0f)
        {
            auto* location = reinterpret_cast<Vector*(*)(Npc*)>(entity->methods[8])(entity);
            float x = location->x - origin->x;
            float y = location->y - origin->y;
            float z = location->z - origin->z;
            if (x*x + y*y + z*z > distance)
                continue;
        }
        if (Value* instance = GetInstance_1407D9330(entity))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace src_m12

// --- Merged from zqce_optic.cpp ---
namespace src_m13 {
// Client entities: parses OpticAppearances KeyValues definitions.

namespace ClientOpticAppearances
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* GetName(int);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    byte reserved[0x24];
    byte type, flags;
    u16 nameHigh;
    Key* peer;
    Key* child;

    FORCEINLINE const char* Name()
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetName((nameHigh << 8) | nameLow);
    }
};

struct Appearance
{
    unsigned count;
    int uiCount;
    int indices[4];
    char name[128];
    char bodygroups[4][128];
    char uiData[4][128];
};
struct Weapon
{
    byte pad[6];
    char name[0x4588 - 6];
    unsigned count;
    Appearance appearances[32];
};
static_assert(sizeof(Appearance) == 0x498, "Optic appearance layout");

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" s64 GetInteger_140474960(Key*, const char*);
extern "C" char* Find_14119E548(char*, const char*);
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}
using namespace ClientOpticAppearances;

// @decomp va=0x1408e7300 symbol=ParseOpticAppearances_1408E7300 status=cleaned name=ParseOpticAppearances subsys=client_entities
extern "C" void ParseOpticAppearances_1408E7300(Weapon* weapon, Key* root)
{
    Key* section = FindKey_1404744E0(root, "OpticAppearances", false);
    if (!section)
        return;

    weapon->count = 0;
    for (Key* key = section->child; key; key = key->peer)
    {
        if (weapon->count >= 32)
        {
            Warning_1408DDB70("\nParsing weapon info for: %s;\n Too many optic appearances. Max is %d.", weapon->name, 32);
            break;
        }
        Appearance& optic = weapon->appearances[weapon->count++];
        strcpy(optic.name, key->Name());
        const char* ui = GetString_140474AE0(key, "uidatas", "");
        int n;
        if (ui && *ui)
        {
            char buffer[256];
            strcpy(buffer, ui);
            char* word = buffer;
            int parsed = 0;
            while (word && *word)
            {
                char* end = Find_14119E548(word, " ");
                if (end)
                    *end = 0;
                if (*word)
                    strcpy(optic.uiData[parsed++], word);
                if (!end)
                    break;
                while (end[1] == ' ')
                    ++end;
                *end = 0;
                word = end + 1;
            }
            n = parsed;
        }
        else
            n = 0;
        optic.uiCount = n;
        optic.count = 0;
        for (Key* group = key->child; group; group = group->peer)
        {
            if (Compare_1411C3A50(group->Name(), "bodygroups"))
                continue;
            for (Key* part = group->child; part; part = part->peer)
            {
                const char* name = part->Name();
                s64 index = 0;
                if (part->type == 2)
                    index = GetInteger_140474960(part, nullptr);
                else
                    Warning_1408DDB70("\nParsing weapon info for: %s;\n Value for bodygroup index should be an int. Using 0 as default.", weapon->name);
                optic.indices[optic.count] = int(index);
                strcpy(optic.bodygroups[optic.count++], name);
            }
        }
    }
}
} // namespace src_m13

// --- Merged from zqce_overlay.cpp ---
namespace src_m14 {
// Client entities: constructs and wires vtables for a client overlay object.

namespace
{
using Method = void (*)();

struct AnimationLayer
{
    Method* methods;
    void* owner;
    int sequence;
    unsigned int flags;

};

struct OverlayEntity
{
    Method* methods;
    byte reserved08[8];
    Method* interfaces[4];
    byte reserved30[0x1300 - 0x30];
    int activeLayers;
    AnimationLayer layers[9];
};

extern "C" void* ConstructClient_1405EB5A0(void*);
extern "C" void InitLayer_1407C0AF0(OverlayEntity*, int, OverlayEntity*);
extern "C" bool g_ConstructingOverlay_14D413925;
extern "C" Method g_OverlayVTable_1413DC9F8[];
extern "C" Method g_OverlayVTable_1413D77C0[];
extern "C" Method g_OverlayVTable_1413E38B8[];
extern "C" Method g_OverlayVTable_1413DEF20[];
extern "C" Method g_OverlayVTable_1413DED90[];
extern "C" Method g_LayerVTable_1413CFA38[];

FORCEINLINE void InitializeLayer(AnimationLayer& layer)
{
    layer.methods = g_LayerVTable_1413CFA38;
    layer.owner = nullptr;
    layer.sequence = -1;
    layer.flags = 0;
}
}

// @decomp va=0x1405fcd60 symbol=InitOverlay_1405FCD60 status=cleaned name=InitOverlay subsys=client_entities
extern "C" DECOMP_NOINLINE void* InitOverlay_1405FCD60(void* __restrict storage)
{
    auto* entity = static_cast<OverlayEntity*>(storage);
    ConstructClient_1405EB5A0(entity);
    const bool wasConstructing = g_ConstructingOverlay_14D413925;
    entity->methods = g_OverlayVTable_1413DC9F8;

    entity->interfaces[0] = g_OverlayVTable_1413D77C0;
    g_ConstructingOverlay_14D413925 = true;
    entity->interfaces[1] = g_OverlayVTable_1413E38B8;
    entity->interfaces[2] = g_OverlayVTable_1413DEF20;
    entity->interfaces[3] = g_OverlayVTable_1413DED90;

    InitializeLayer(entity->layers[0]);
    InitializeLayer(entity->layers[1]);
    InitializeLayer(entity->layers[2]);
    InitializeLayer(entity->layers[3]);
    InitializeLayer(entity->layers[4]);
    InitializeLayer(entity->layers[5]);
    InitializeLayer(entity->layers[6]);
    InitializeLayer(entity->layers[7]);
    InitializeLayer(entity->layers[8]);

    entity->activeLayers = 2;
    for (int index = 0; index < 9; ++index)
        InitLayer_1407C0AF0(entity, index, entity);
    g_ConstructingOverlay_14D413925 = wasConstructing;
    return entity;
}
} // namespace src_m14

// --- Merged from zqce_panel_mode.cpp ---
namespace src_m15 {
// Client UI: updates the active BaseModPanel mode by panel name.

namespace ClientPanelMode
{
struct Panel
{
    struct Table
    {
        void* (*GetVPanel)(Panel*);
        void* pad[23];
        const char* (*GetName)(Panel*);
        void* more[167];
        bool (*IsActive)(Panel*);
    }* methods;
    byte pad08[0x330 - 8];
    int modeBySlot[58];
    int mode, slot;
    bool enabled;
};

struct PanelSystem
{
    struct Table
    {
        void* pad[33];
        int (*GetChildCount)(PanelSystem*, void*);
        void* (*GetChild)(PanelSystem*, void*, int);
        void* pad2[43];
        Panel* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};

extern "C" PanelSystem* g_PanelSystem_14D40B358;
extern "C" char g_ModuleName_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);


static FORCEINLINE Panel* FindChild(Panel* panel, const char* name)
{

    for (int index = 0; ; ++index)
    {
        PanelSystem* system = g_PanelSystem_14D40B358;
        int count = system ? system->methods->GetChildCount(system, panel->methods->GetVPanel(panel)) : 0;
        if (index >= count)
            break;
        system = g_PanelSystem_14D40B358;
        auto* methods = system->methods;
        auto child = methods->GetChild(system, panel->methods->GetVPanel(panel), index);
        Panel* item = methods->GetPanel(system, child, g_ModuleName_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->GetName(item), name))
        {
            return item;
        }
    }
    return nullptr;
}


// @decomp va=0x14092c540 symbol=UpdatePanelMode_14092C540 status=cleaned name=BaseModUI::CBaseModPanel::vfunc_190 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePanelMode_14092C540(Panel* self, const char* name)
{
    Panel* child = FindChild(self, name);
    if (child->methods->IsActive(child) && child->enabled)
        self->modeBySlot[child->slot] = child->mode;
}
}
} // namespace src_m15

// --- Merged from zqce_player_queries.cpp ---
namespace src_m16 {
// Client entities: implements ScriptPlayers, ScriptPlayersFiltered.

namespace
{
struct Value
{
    int type;
    int flags;
    union { int integer; float number; void* object; };
};
struct Shared
{
    byte pad[0x4428];
    void* handler;
    byte pad2[8];
    int error;
};
struct VM
{
    byte pad[0x58];
    Value* args;
    Shared* shared;
};
struct Player
{
    byte pad[0x3f0];
    int team;
    byte pad2[0x730 - 0x3f4];
    bool excluded;
    byte pad3[0x2240 - 0x731];
    byte* data;
};
struct Entity
{
    struct Table { void* slots[170]; Player* (*GetPlayer)(Entity*); }* methods;
};
struct Handle
{
    struct Table { void* slots[6]; Entity* (*GetEntity)(Handle*); }* methods;
};
struct Slot
{
    Handle* handle;
    byte pad[24];
};
struct Globals
{
    byte pad[0x34];
    int maxPlayers;
};
extern "C" Slot g_Entities_141F33F58[];
extern "C" Globals* g_Globals_14171F448;
extern "C" u32 g_FieldOffset_1423880E0;
extern "C" void NewArray_141062040(VM*, int);
extern "C" bool MatchesTeam_14082D8A0(int, int);
extern "C" const Value* GetScriptObject_1407D9330(Player*);
extern "C" void PushValue_141065150(VM*, Value*);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void HandleError_141055B50(void*, VM*);

static FORCEINLINE Player* GetPlayer(s64 i, int n, Slot* forward, Slot* reverse, int limit)
{
    if (i < 1 || n > limit)
        return nullptr;
    Slot* slot;
    if (i <= -2)
        slot = reverse;
    else if (i < 0)
        return nullptr;
    else
        slot = forward;
    auto* handle = slot->handle;
    if (!handle)
        return nullptr;
    auto* entity = handle->methods->GetEntity(handle);
    return entity ? entity->methods->GetPlayer(entity) : nullptr;
}

template<bool filter>
static FORCEINLINE int Players(VM* vm)
{
    auto& arg = vm->args[1];
    // The script binding expects a numeric team argument.
    int team;
    if (arg.type & 0x4000000)
        team = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    NewArray_141062040(vm, 0);
    int i = 1;
    int limit = g_Globals_14171F448->maxPlayers;
    if (i <= limit)
    {
        Slot* forward = &g_Entities_141F33F58[1];
        Slot* reverse = &g_Entities_141F33F58[16381];
        s64 index = i;
        do
        {
            auto* player = GetPlayer(index, i, forward, reverse, limit);
            if (!player || !MatchesTeam_14082D8A0(team, player->team))
                continue;
            int state = *reinterpret_cast<int*>(player->data + g_FieldOffset_1423880E0);
            if ((state & ~6) || state == 6 || (filter && player->excluded))
                continue;
            if (const auto* obj = GetScriptObject_1407D9330(player))
            {
                alignas(16) Value value = *obj;
                PushValue_141065150(vm, &value);
                Append_1410621F0(vm, -2);
            }
        } while (++i, ++index, --reverse, ++forward, i <= (limit = g_Globals_14171F448->maxPlayers));
    }
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
}

// @decomp va=0x1408ef5e0 symbol=ScriptPlayers_1408EF5E0 status=cleaned name=ScriptPlayers subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptPlayers_1408EF5E0(VM* vm)
{
    return Players<false>(vm);
}

// @decomp va=0x1408ef930 symbol=ScriptPlayers_1408EF930 status=cleaned name=ScriptPlayersFiltered subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptPlayers_1408EF930(VM* vm)
{
    return Players<true>(vm);
}
} // namespace src_m16

// --- Merged from zqce_probes.cpp ---
namespace src_m17 {
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);

namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
    byte gap[0x38 - 0x2c];
    byte disabled;
    byte gap2[5];
    u16 handle;
};
struct ReleaseInterface
{
    struct Table { void* pad[2]; void (*Release)(ReleaseInterface*); }* vt;
};
struct Renderable { void* vt; };
struct Data { const char *text,*current,*next; };
struct ClientTarget
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(ClientTarget*,const char*,int);
    } *vt;
    void *handle;
    Renderable render;
    ReleaseInterface release;
    void *network, *think;
    byte pad[0x458 - 0x30];
    Collision collision;
    byte gap[0x518 - 0x498];
    const char* name;
    byte gap2[0xac0-0x520];
    int brush;
    void* parent;
};
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
            }
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        s64 delta = nAllocationRequested - m_nAllocCount;
        if (delta > 0 && m_nGrowSize >= 0)
            EnsureCapacity<growFirst>(m_nAllocCount + delta);
        m_nSize += num;
    }

};



extern "C" CUtlVector<ClientTarget*> g_Probes_16447CA40;
extern "C" ClientTarget::Table g_Table_1413EE5E0;
extern "C" void* g_Render_1413FEBD8;
extern "C" ReleaseInterface::Table g_Release_1413EE318;
extern "C" void* g_Net_1413FA160;
extern "C" void* g_Think_1413FA690;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Spawn_1406DA5F0(ClientTarget*, Data*);
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Tree g_StringPool_1647CCF48;
    extern const char g_ProbeName_1413AC5C8[];
    extern byte g_CollisionList_14C01BAA0[];
    void Construct_1406D9020(ClientTarget*);
    void Parse_1407D57A0(ClientTarget*,Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SolidChanged_1407F12F0(Collision*);
    void Disable_1407F15D0(Collision*, int);
    void Unlink_1402EE9D0(void*, u16);
    const char* Intern_14047BDA0(Tree*, const char*);
}
static FORCEINLINE void SetFlags(Collision& c, unsigned flags)
{
    if (flags != c.flags)
    {
        unsigned changed = c.flags ^ flags;
        c.flags = flags;
        if (changed & 0x80)
            SolidChanged_1407F12F0(&c);
    }
}

static FORCEINLINE const char* Lookup(Tree& pool, const char* name)
{
    u16 index = Find_140480FF0(&pool, name);
    if (index < u16(pool.capacity) && index <= pool.last && At_140481D30(&pool, index)->left != index)
    {
        return pool.nodes[index].item;
    }
    return nullptr;
}

static FORCEINLINE void ParseName(ClientTarget *self, const char *text)
{
    char token[2048], targetName[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,"parentBrushModel"))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(targetName,token,2048);
            targetName[2047] = 0;
            break;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
    Scan_1401DBD60(targetName, "*%d", &self->brush);
}

}

// @decomp va=0x1406da7b0 symbol=SpawnLightProbe_1406DA7B0 status=cleaned name=SpawnLightProbe subsys=client_entities
extern "C" DECOMP_NOINLINE const char* SpawnLightProbe_1406DA7B0(Data* data)
{
    ++g_Creating_14D4138EC;
    auto* self = static_cast<ClientTarget*>(GetMemAlloc()->Alloc(0xb00));
    memset(self,0,0xb00);
    if (self)
    {
        Construct_1406D9020(self);
        self->vt = &g_Table_1413EE5E0;
        self->render.vt = &g_Render_1413FEBD8;
        self->release.vt = &g_Release_1413EE318;
        self->network = &g_Net_1413FA160;
        self->think = &g_Think_1413FA690;
    }
    else
        self = nullptr;
    --g_Creating_14D4138EC;
    int index = g_Probes_16447CA40.m_nSize;
    g_Probes_16447CA40.GrowVector<false>();
    g_Probes_16447CA40.m_pMemory[index] = self;
    Parse_1407D57A0(self, data);
    Collision& c = self->collision;
    SetFlags(c, c.flags | 0x4000);
    if (!c.disabled++ && c.handle)
        Disable_1407F15D0(&c, 0);
    if (c.handle)
    {
        Unlink_1402EE9D0(g_CollisionList_14C01BAA0, c.handle);
        c.handle = 0;
    }
    self->brush = 0;
    ParseName(self, data->text);
    const char* name = g_ProbeName_1413AC5C8;
    const char* value = Lookup(g_StringPool_1647CCF48, name);
    if (value)
        self->name = value;
    else
        self->name = *name ? Intern_14047BDA0(&g_StringPool_1647CCF48, name) : nullptr;
    self->parent = nullptr;
    Spawn_1406DA5F0(self, data);
    return data->next;
}
} // namespace src_m17

// --- Merged from zqce_purgeentityvector_770bc0.cpp ---
namespace src_m18 {
namespace
{
struct EntityVector
{
    char prefix[0x10];
    BufferCleanup::Buffer memory;
    int count;
};
}

// @decomp va=0x140770bc0 symbol=PurgeEntityVector_140770BC0 status=cleaned name=sub_140770bc0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeEntityVector_140770BC0(EntityVector* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
} // namespace src_m18

// --- Merged from zqce_quaternion.cpp ---
namespace src_m19 {
// Client entities: formats a descriptive representation of a quaternion value.

namespace ClientQuaternion
{
struct Quaternion { float x, y, z, w; };
extern "C" void LogDiff_140907930(void*, void*, const void*, const char*, ...);
extern "C" void LogVal_140908670(void*, void*, const void*, int, const char*, ...);

// @decomp va=0x140908150 symbol=DescribeQuaternion status=cleaned name=DescribeQuaternion subsys=client_entities
extern "C" void DescribeQuaternion(void* copy, void* map, const void* field, int same,
                                   const Quaternion* predicted, const Quaternion* networked)
{
    if (!same)
    {
        // The diagnostic overwrites the first delta and leaves the other three unset.
        float delta[4];
        delta[0] = predicted->x - networked->x;
        delta[0] = predicted->y - networked->y;
        delta[0] = predicted->z - networked->z;
        delta[0] = predicted->w - networked->w;
        LogDiff_140907930(copy, map, field,
            "quaternion[] differs (1st diff) (net %f %f %f %f - pred %f %f %f %f) delta(%f %f %f %f)\n",
            networked->x, networked->y, networked->z, networked->w,
            predicted->x, predicted->y, predicted->z, predicted->w,
            delta[0], delta[1], delta[2], delta[3]);
    }
    LogVal_140908670(copy, map, field, same, "quaternion (%f %f %f %f)\n",
        predicted->x, predicted->y, predicted->z, predicted->w);
}
}
} // namespace src_m19

// --- Merged from zqce_queries.cpp ---
namespace src_m20 {
// Client entities: script offset type classification, child scalar, and readiness queries.

// @decomp va=0x1408717a0 symbol=ClientGetOffsetType status=cleaned subsys=client_entities
extern "C" const char* ClientGetOffsetType(const u8* self)
{
    if (self[0x3213])
        {
        if (self[0x3214]) return "scriptOffsetClientOnly";
        return "scriptOffset";
    }
    return "convar";
}

// @decomp va=0x14071bd30 symbol=ClientGetChildScalar status=cleaned subsys=client_entities
extern "C" float ClientGetChildScalar(void* self)
{
    using GetChild = float* (*)(void*);
    float* child = (*static_cast<GetChild**>(self))[0x548 / sizeof(GetChild)](self);
    return child ? child[0x1684 / sizeof(float)] : 0.0f;
}

// @decomp va=0x1406cc310 symbol=ClientIsReady_6CC310 status=cleaned subsys=client_entities
extern "C" bool ClientIsReady_6CC310(const u8* self, const int* other)
{
    if (*reinterpret_cast<const int*>(self + 0x24) > 0 || self[0x10]) return true;
    return !other[10];
}
} // namespace src_m20

// --- Merged from zqce_read_weapon_setting_8e44a0.cpp ---
namespace src_m21 {
// Client weapons: resolves and reads a named weapon setting field.

namespace WeaponSettings
{
struct Field
{
    const char* name;
    u8 pad[12];
    u16 offset;
};
struct KeyValues;
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Resolve_1408DFF40(const char*);
extern "C" int Resolve_1408DFE40(const char*);
extern "C" int Resolve_1408DFEC0(const char*);
extern "C" int Resolve_1408DFDB0(const char*);
extern "C" int Resolve_1408E1CE0(const char*);
extern "C" int ParseFlags_1408DFBF0(u16, const char*, const char*, const char*);
extern "C" int g_defaultFlags_14D4E6F60;
extern "C" void Warning_140464C60(const char*, ...);

template<int (*Resolve)(const char*)>
static FORCEINLINE void ReadEnum(KeyValues* data, Field* field, u8* dest)
{
    int& out = *reinterpret_cast<int*>(dest + field->offset);
    const char* value = GetString_140474AE0(data, field->name, "");
    out = Resolve(value);
    if (*value && out < 0)
        Warning_140464C60("Weapon has unknown \"%s\" setting \"%s\"\n", field->name, value);
}
}
using namespace WeaponSettings;

// @decomp va=0x1408e44a0 symbol=ReadWeaponSetting_1408E44A0 status=cleaned name=ReadWeaponSetting subsys=client_entities
extern "C" DECOMP_NOINLINE void ReadWeaponSetting_1408E44A0(
    u16 id, KeyValues* data, Field* field, u8* dest, const char* weapon)
{
    switch (id)
    {
    case 125:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        if (*value)
        {
            out = Resolve_1408E1CE0(value);
            if (out < 0)
                Warning_140464C60("Weapon has invalid \"%s\" setting \"%s\"\n", field->name, value);
        }
        else
            out = 0;
        break;
    }
    case 144:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_1408DFBF0(144, value, weapon, field->name);
        break;
    }
    case 145:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_1408DFBF0(144, value, weapon, field->name);
        if (!out)
            out = g_defaultFlags_14D4E6F60;
        break;
    }
    case 146:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_1408DFBF0(146, value, weapon, field->name);
        break;
    }
    case 207:
    case 391:
        ReadEnum<Resolve_1408DFF40>(data, field, dest);
        break;
    case 211:
        ReadEnum<Resolve_1408DFE40>(data, field, dest);
        break;
    case 407:
    case 408:
    case 412:
        ReadEnum<Resolve_1408DFDB0>(data, field, dest);
        break;
    case 418:
        ReadEnum<Resolve_1408DFEC0>(data, field, dest);
        break;
    }
}
} // namespace src_m21

// --- Merged from zqce_rope.cpp ---
namespace src_m22 {
// Client entities: creates and configures a C_RopeKeyframe entity from KeyValues.


namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}

struct Attachment
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual int Lookup(const char*);
};
struct Entity
{
    byte pad[16];
    Attachment attachment;
};
struct Rope
{
    byte pad[0xb50];
    int flags;
    byte pad2[0xe1c - 0xb54];
    int length;
    byte pad3[0xc];
    int slack;
    float textureScale;
};
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" float GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" Rope* CreateRope_1406C3470(Entity*, Entity*, int, int, float, const char*, int, int);
}

// @decomp va=0x1406c35b0 symbol=CreateRopeFromSettings_1406C35B0 status=cleaned name=C_RopeKeyframe::CreateFromKeyValues subsys=client_entities
extern "C" DECOMP_NOINLINE Rope* CreateRopeFromSettings_1406C35B0(Entity* owner, KeyValues* settings)
{
    KeyValues* value = FindKey_1404744E0(settings, "NumSegments", false);
    int segments = value ? ReadInt(value) : 0;
    Rope* rope = CreateRope_1406C3470(owner, owner,
        owner->attachment.Lookup(GetString_140474AE0(settings, "StartAttachment", "")),
        owner->attachment.Lookup(GetString_140474AE0(settings, "EndAttachment", "")),
        GetFloat_140474A20(settings, "Width", 0.5f),
        GetString_140474AE0(settings, "Material", ""), segments, 0);
    if (rope)
    {
        value = FindKey_1404744E0(settings, "Gravity", false);
        if (value && !ReadInt(value))
            rope->flags |= 0x100;
        value = FindKey_1404744E0(settings, "Length", false);
        rope->length = value ? ReadInt(value) : 0;
        rope->textureScale = GetFloat_140474A20(settings, "TextureScale", rope->textureScale);
        rope->flags |= 8;
        rope->slack = 0;
    }
    return rope;
}
} // namespace src_m22

// --- Merged from zqce_script_entity_actions.cpp ---
namespace src_m23 {
// Squirrel bindings applying parameterized actions to client entities.

namespace ScriptEntityActions
{
using namespace ScriptBinding;
extern "C" float QueryEntityValue_1408742F0(void*, float, float, float, float);
extern "C" float QueryEntityValue_1408743C0(void*, float, float, float, float);
extern "C" int StartStatusEffect_14089CD60(void*, int, float, float, float);
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void ApplyParameters_1408CE600(void*, int, int, int, int, float, float, int);

static FORCEINLINE float FloatArg(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

static FORCEINLINE int IntArg(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}

static FORCEINLINE const void* VectorArg(const Value& value)
{
    return reinterpret_cast<const u8*>(&value) + 4;
}
}
using namespace ScriptEntityActions;

// @decomp va=0x1408f7e20 symbol=SQ_ApplyParameters_1408F7E20 status=cleaned name=sub_1408f7e20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ApplyParameters_1408F7E20(VM* vm)
{
    Value* args = vm->args;
    int index8 = IntArg(args[8]);
    float value7 = FloatArg(args[7]);
    float value6 = FloatArg(args[6]);
    int index5 = IntArg(args[5]);
    int index4 = IntArg(args[4]);
    int index3 = IntArg(args[3]);
    int index2 = IntArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    ApplyParameters_1408CE600(entity1, index2, index3, index4, index5, value6, value7, index8);
    return Finish(vm, 0);
}

// @decomp va=0x1408fb620 symbol=SQ_StartStatusEffect_1408FB620 status=cleaned name=sub_1408fb620 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_StartStatusEffect_1408FB620(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    int index2 = IntArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000002;
    arg.integer = StartStatusEffect_14089CD60(entity1, index2, value3, value4, value5);
    return Push(vm, arg);
}

// @decomp va=0x1408fe340 symbol=SQ_QueryEntityValue_1408FE340 status=cleaned name=sub_1408fe340 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityValue_1408FE340(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    float value2 = FloatArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryEntityValue_1408743C0(entity1, value2, value3, value4, value5);
    return Push(vm, arg);
}

// @decomp va=0x1408fe460 symbol=SQ_QueryEntityValue_1408FE460 status=cleaned name=sub_1408fe460 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityValue_1408FE460(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    float value2 = FloatArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryEntityValue_1408742F0(entity1, value2, value3, value4, value5);
    return Push(vm, arg);
}
} // namespace src_m23
