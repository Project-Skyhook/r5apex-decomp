// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// --- Merged from zq2c_heap.cpp ---
namespace src_m0 {
namespace ClientHeapRecords
{

struct Record
{
    u32 a[4];
    float m10[4];
    u32 b[30];

    FORCEINLINE Record& operator=(const Record& o)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = o.a[i];
        _mm_storeu_ps(m10, _mm_loadu_ps(o.m10));
        for (int i = 0; i < 30; ++i)
            b[i] = o.b[i];
        return *this;
    }
};


static DECOMP_NOINLINE Record* CopyRecord_1406B9F50(Record* destination, const Record* source)
{
    return &(*destination = *source);
}

using Compare = bool (*)(const Record&,const Record&);

// @decomp va=0x1406b96f0 symbol=BuildRecordHeap status=cleaned name=BuildRecordHeap subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildRecordHeap(Record* first, Record* last, Compare less)
{
    s64 count = last - first;
    for (s64 top = count >> 1; top > 0;)
    {
        --top;
        alignas(16) Record value = first[top];
        s64 hole = top;
        s64 child = top;
        s64 lastParent = (count - 1) >> 1;
        while (child < lastParent)
        {
            child = 2 * child + 2;
            if (less(first[child], first[child - 1]))
                --child;
            first[hole] = first[child];
            hole = child;
        }
        if (child == lastParent && count % 2 == 0)
        {
            CopyRecord_1406B9F50(first + hole, first + count - 1);
            hole = count - 1;
        }
        for (s64 parent = (hole - 1) >> 1; top < hole && less(first[parent], value); parent = (hole - 1) >> 1)
        {
            first[hole] = first[parent];
            hole = parent;
        }
        CopyRecord_1406B9F50(first + hole, &value);
    }
}
}
} // namespace src_m0

// --- Merged from zq2c_hud_chat_scheme.cpp ---
namespace src_m1 {
namespace
{
struct Color
{
    u32 rgba;

    Color& operator=(const Color& src)
    {
        rgba = src.rgba;
        return *this;
    }
};

struct Scheme
{
    virtual void Reserved() = 0;
    virtual const char* GetResourceString(const char*) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual Color GetColor(const char*, Color) = 0;
};
struct FontManager
{
    struct Methods
    {
        void* pad00[0x500 / 8];
        uint16_t (*GetFont)(FontManager*, const char*);
    }* methods;
};
struct ChatInput
{
    struct Methods
    {
        void* pad00[0x7a8 / 8];
        void (*SetFont)(ChatInput*, uint16_t);
        void (*SetAsianFont)(ChatInput*, uint16_t);
        void (*SetFontHeight)(ChatInput*, int);
        void (*SetAsianFontHeight)(ChatInput*, int);
    }* methods;
};
struct HudChat
{
    struct Methods
    {
        void* pad00[0x470 / 8];
        void (*SetKeyboardInput)(HudChat*, bool);
        void (*SetMouseInput)(HudChat*, bool);
    }* methods;
    byte pad08[0x2dc - 8];
    uint16_t font;
    uint16_t asianFont;
    int fontHeight;
    int asianFontHeight;
    int asianBoxHeight;
    int pad2ec;
    int inputMode;
    byte pad2f4[0xc];
    Color friendly;
    Color enemy;
    Color neutral;
    Color room;
    byte pad310[0x18];
    ChatInput* input;
};
extern "C" FontManager* g_FontManager_14D40B3B0;
extern "C" void ApplyBasePanelScheme_1404C98C0(HudChat*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1406f3900 symbol=ApplyHudChatScheme_1406F3900 status=cleaned name=CBaseHudChat::ApplySchemeSettings subsys=client_entities
extern "C" void ApplyHudChatScheme_1406F3900(HudChat* chat, Scheme* scheme)
{
    ApplyBasePanelScheme_1404C98C0(chat, scheme);

    chat->friendly = scheme->GetColor("Chat.FriendlyFontColor", chat->friendly);
    chat->enemy = scheme->GetColor("Chat.EnemyFontColor", chat->enemy);
    chat->neutral = scheme->GetColor("Chat.NeutralFontColor", chat->neutral);
    chat->room = scheme->GetColor("Chat.ChatroomNameColor", chat->room);

    auto* manager = g_FontManager_14D40B3B0;
    auto* methods = manager->methods;
    chat->font = methods->GetFont(manager, scheme->GetResourceString("Chat.RuiFont"));
    manager = g_FontManager_14D40B3B0;
    methods = manager->methods;
    chat->asianFont = methods->GetFont(manager, scheme->GetResourceString("Chat.RuiAsianFont"));
    chat->fontHeight = ParseInt_1411ADD80(scheme->GetResourceString("Chat.RuiFontHeight"));
    chat->asianBoxHeight = ParseInt_1411ADD80(scheme->GetResourceString("Chat.AsianBoxHeight"));

    auto* input = chat->input;
    input->methods->SetFont(input, chat->font);
    input = chat->input;
    input->methods->SetAsianFont(input, chat->asianFont);
    input = chat->input;
    input->methods->SetFontHeight(input, chat->fontHeight);
    input = chat->input;
    input->methods->SetAsianFontHeight(input, chat->asianFontHeight);
    chat->methods->SetMouseInput(chat, chat->inputMode != 0);
    chat->methods->SetKeyboardInput(chat, chat->inputMode != 0);
}
} // namespace src_m1

// --- Merged from zq2c_layers.cpp ---
namespace src_m2 {
namespace
{
struct RenderContext;

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x3f0 / 8];
        RenderContext* (*GetContext)(MaterialSystem*);
    }* methods;
};
struct ViewLayer
{
    byte reserved[0x220];
    void* renderList;
};
static_assert(sizeof(ViewLayer) == 0x228, "view layer stride");

struct ViewLayers
{
    byte reserved[0x8a0];
    ViewLayer opaque;
    ViewLayer translucent;
};
struct View
{
    byte viewport[0x40];
    byte reservedToDepth[0x150];
    float depthRange;
    byte reservedToScale[0x14];
    int scale;
};
struct Renderer
{
    byte reserved[0x1a9414];
    bool depthOverride;
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
struct ParticleManager
{
    byte reserved[0x6e];
    bool ready;
};
template<typename Method>
__forceinline Method Command(void* object, size_t offset)
{
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(object))[offset / 8]);
}
}
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" MaterialSystem* g_Renderer_14D40B330;
extern "C" ConVar* g_DrawParticles_1422E3BF8;
extern "C" ConVar* g_DrawParticlePass_1422DA138;
extern "C" const float g_DepthEnd_1415BB7F4;
extern "C" const float g_DepthStart_1415BB760;
extern "C" void PrepareView_140759770(View*, RenderContext*, bool);
extern "C" void DrawLayer_1407616D0(View*, ViewLayer*, void*, int);
extern "C" ParticleManager* ParticleMgr_Get_14072C760();
extern "C" void DrawParticlePass_140B1C240(View*, View*, RenderContext*, int);
static DECOMP_NOINLINE void DrawParticles_140B1C240(View*, View* view, RenderContext* context, int pass)
{
    DrawParticlePass_140B1C240(nullptr, view, context, pass);
}
extern "C" __declspec(dllexport) void DrawViewParticlePass(View* view, RenderContext* context, int pass)
{
    DrawParticles_140B1C240(nullptr, view, context, pass);
}
extern "C" void FinishParticles_1403FB040(View*);

// @decomp va=0x14075ca80 symbol=DrawViewLayers_14075CA80 status=cleaned name=DrawViewLayers subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawViewLayers_14075CA80(Renderer* renderer, View* view, ViewLayers* layers, void* drawInfo)
{
    ViewLayer* opaque = &layers->opaque;
    ViewLayer* translucent = &layers->translucent;
    if (!opaque->renderList && !translucent->renderList)
        return;

    MaterialSystem* materials = g_Materials_14D40B378;
    auto* context = materials->methods->GetContext(materials);
    u64 address;
    _addcarry_u64(0, 0, u64(context), &address);
    context = reinterpret_cast<RenderContext*>(address);
    materials = g_Renderer_14D40B330;
    auto* ptr3 = view->viewport + 0x30;
    auto* ptr2 = view->viewport + 0x20;
    auto* ptr0 = view->viewport;
    auto* ptr1 = view->viewport + 0x10;
    Command<void (*)(MaterialSystem*, int, byte*, byte*, byte*, byte*, float, float)>(materials, 0x90)(
        materials, 1, ptr0, ptr2, ptr3, ptr1,
        view->depthRange, static_cast<float>(view->scale));

    if (renderer->depthOverride)
        Command<void (*)(RenderContext*, float, float)>(context, 0xb8)(context, g_DepthStart_1415BB760, g_DepthEnd_1415BB7F4);
    else
        Command<void (*)(RenderContext*, bool, bool, bool)>(context, 0xd0)(context, false, true, true);

    Command<void (*)(RenderContext*, int)>(context, 0x210)(context, 0);
    Command<void (*)(RenderContext*, int)>(context, 0x260)(context, 0);
    Command<void (*)(RenderContext*, int)>(context, 0x228)(context, 0);
    PrepareView_140759770(view, context, false);
    DrawLayer_1407616D0(view, opaque, drawInfo, 0x1011);
    DrawLayer_1407616D0(view, translucent, drawInfo, 0x1012);
    if (g_DrawParticles_1422E3BF8->value && ParticleMgr_Get_14072C760()->ready && g_DrawParticlePass_1422DA138->value)
    {
        DrawParticles_140B1C240(view, view, context, 3);
        FinishParticles_1403FB040(view);
    }

    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 2);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 1);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 5);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 4);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 0);
    Command<void (*)(RenderContext*)>(context, 0x230)(context);
    if (renderer->depthOverride)
        Command<void (*)(RenderContext*, float, float)>(context, 0xb8)(context, 0.0f, g_DepthEnd_1415BB7F4);

    materials = g_Renderer_14D40B330;
    Command<void (*)(MaterialSystem*)>(materials, 0x98)(materials);
    Command<void (*)(RenderContext*)>(context, 8)(context);
}
} // namespace src_m2

// --- Merged from zq2c_loading_event.cpp ---
namespace src_m3 {
namespace
{
struct Panel;
struct Flyout;
struct Registry;
struct Surface;
struct PanelMethods
{
    void* pad00[0x860 / 8];
    void (*Close)(Panel*);
};
struct FlyoutMethods
{
    void* pad00[0x138 / 8];
    bool (*IsOpen)(Flyout*);
};
struct RegistryMethods
{
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct SurfaceMethods
{
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const char*);
};
struct Panel
{
    PanelMethods* methods;
    byte pad008[0x41c - 8];
    int kind;
    byte pad420[0x770 - 0x420];
    float opacity;
};
struct Flyout { FlyoutMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct GameUI
{
    byte pad000[0x308];
    int64 handles[5];
    byte pad330[8];
    int current;
    byte pad33c[4];
    int kind4Index;
    int kind5Index;
    byte pad348[0x370 - 0x348];
    int activationState;
    byte pad374[5];
    bool showLoading;
    byte pad37a;
    bool closing;
};

extern "C" Flyout* g_ActiveFlyout_14D4DCFD8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
struct KeyValues
{
    byte pad00[3];
    byte nameLow;
    byte pad04[0x2a - 4];
    uint16 nameHigh;
};
struct Symbols;
struct SymbolMethods
{
    void* pad00[4];
    const char* (*String)(Symbols*, uint32);
};
struct Symbols { SymbolMethods* methods; };
extern "C" Symbols g_KeyValues_141F105C0;
extern "C" const char g_EmptyString_141324120[];
extern "C" int CompareNames_140466D30(const char*, const char*);
extern "C" __declspec(noalias) void ActivateUI_14092B9B0(GameUI*);
extern "C" void CloseLoadingWindow_14094AF70(Panel*);
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void CloseFlyout_14093BD40(Flyout*, Panel*);
extern "C" Panel* OpenGameUIWindow(GameUI*, const int*, void*, bool);
static DECOMP_NOINLINE Panel* FindUIWindow_14092AA60(GameUI* ui, const int* kind, void* parent, bool active, void*)
{
    return OpenGameUIWindow(ui, kind, parent, active);
}

extern "C" void SetWindowOpacity_14094B340(Panel*, float);

static FORCEINLINE Panel* PanelForHandle(int64 handle)
{
    if (handle == -1)
        return nullptr;
    void* panel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
    if (!panel)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, panel, g_ClientModule_167F4FAF0);
}
}

extern "C" __declspec(dllexport) Panel* DispatchEventWindow(GameUI* ui, const int* kind, void* parent, bool active, void* params)
{
    return FindUIWindow_14092AA60(ui, kind, parent, active, params);
}

// @decomp va=0x14092c300 symbol=GameUI_OnPanelEvent status=cleaned name=BaseModUI::CBaseModPanel::OnPanelEvent subsys=client_entities
extern "C" void GameUI_OnPanelEvent(GameUI* ui, KeyValues* message)
{
    const char* name;
    if (message)
        name = g_KeyValues_141F105C0.methods->String(&g_KeyValues_141F105C0, (uint32(message->nameHigh) << 8) | message->nameLow);
    else
        name = g_EmptyString_141324120;
    if (ui->activationState)
    {
        ui->activationState = 1;
        ActivateUI_14092B9B0(ui);
    }
    else if (!CompareNames_140466D30("OnEngineLevelLoadingSession", name) && ui->showLoading)
    {
        const int64 previousHandle = ui->handles[2];
        float previousOpacity = 0.0f;
        if (Panel* window = PanelForHandle(previousHandle))
        {
            previousOpacity = window->opacity;
            CloseLoadingWindow_14094AF70(window);
            ui->handles[2] = -1;
        }
        Flyout* flyout = g_ActiveFlyout_14D4DCFD8;
        const int empty = 0;
        const bool wasClosing = ui->closing;
        ui->closing = true;
        if (flyout && flyout->methods->IsOpen(flyout))
        {
            Flyout* active = g_ActiveFlyout_14D4DCFD8;
            g_ActiveFlyout_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(active, nullptr);
        }
        int64* handle = ui->handles;
        for (uint64 remaining = 4; remaining; --remaining, ++handle)
        {
            if (Panel* panel = PanelForHandle(*handle))
            {
                switch (panel->kind)
                {
                case 4:
                    ui->kind4Index = empty;
                    break;
                case 5:
                    ui->kind5Index = empty;
                    break;
                case 1:
                    goto close;
                default:
                close:
                    panel->methods->Close(panel);
                    *handle = -1;
                    break;
                }
            }
        }
        ui->current = empty;
        int kind;
        int* kindPtr = &kind;
        new (&ui->closing) bool(wasClosing);
        *kindPtr = 2;
        if (Panel* window = FindUIWindow_14092AA60(ui, kindPtr, nullptr, true, nullptr))
            SetWindowOpacity_14094B340(window, previousOpacity);
    }
}
} // namespace src_m3

// --- Merged from zq2c_model_link.cpp ---
namespace src_m4 {
namespace ModelLinks
{
constexpr unsigned Invalid = 0xffff;
struct Leaf
{
    u16 id, object;
    u16 prev, next;
};
struct Object
{
    int id;
    u16 leaf, pad;
    u16 prev, next;
};
template<class Node>
struct Pool
{
    Node *data;
    byte pad[16];
    unsigned first, last, free, count;
    byte pad2[16];
};

struct Links
{
    Pool<Leaf> leaves;
    Pool<Object> objects;
    u16 *(*LeafHead)(u16);
    u16 *(*ObjectHead)(int);
};

extern "C"
{
    unsigned Allocate_1406B5D10(Pool<Leaf>*);
    unsigned Allocate_1406B5FA0(Pool<Object>*);
    void Detach_1406B5C80(Pool<Leaf>*, unsigned);
    void Detach_1406B5F10(Pool<Object>*, unsigned);
}

static FORCEINLINE Leaf& Previous(Pool<Leaf>& pool, u16 index)
{
    return pool.data[index];
}

static FORCEINLINE Object& Previous(Pool<Object>& pool, u16 index)
{
    auto address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&pool)));
    return reinterpret_cast<Pool<Object>*>(address)->data[index];
}

template<class Node>
static FORCEINLINE void Insert(Pool<Node>& pool, unsigned index, u16& head,
                               void (*detach)(Pool<Node>*, unsigned))
{
    u16 next = head;
    if (next != Invalid)
    {
        detach(&pool, index);
        Node& node = pool.data[index];
        node.next = next;
        Node& after = pool.data[next];
        u16 prev = after.prev;
        node.prev = prev;
        after.prev = (u16)index;
        if (prev == Invalid)
            pool.first = index;
        else
            Previous(pool, prev).next = (u16)index;
        ++pool.count;
    }
    head = (u16)index;
}

template<class Node>
static FORCEINLINE unsigned Allocate(Pool<Node>& pool, unsigned (*allocate)(Pool<Node>*))
{
    unsigned index = allocate(&pool);
    return index == Invalid ? Invalid : index;
}

// @decomp va=0x140697250 symbol=AddModelLink_140697250 status=cleaned name=AddModelLink subsys=client_entities
extern "C" bool AddModelLink_140697250(Links *links, int object, u16 leaf)
{
    unsigned leafIndex = Allocate(links->leaves, Allocate_1406B5D10);
    unsigned objectIndex = Allocate(links->objects, Allocate_1406B5FA0);
    if (leafIndex == Invalid || objectIndex == Invalid)
        return false;
    links->leaves.data[leafIndex].id = leaf;
    links->leaves.data[leafIndex].object = (u16)objectIndex;
    links->objects.data[objectIndex].id = object;
    links->objects.data[objectIndex].leaf = (u16)leafIndex;
    Insert(links->leaves, leafIndex, *links->ObjectHead(object), Detach_1406B5C80);
    Insert(links->objects, objectIndex, *links->LeafHead(leaf), Detach_1406B5F10);
    return true;
}
}
} // namespace src_m4

// --- Merged from zq2c_node_pool.cpp ---
namespace src_m5 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* AllocatorHandle(Allocator* allocator)
{
    return reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(allocator))));
}

struct Entry
{
    byte data[20];
    u16 previous, next;
};
struct Pool
{
    Entry* data;
    s64 capacity;
    s64 grow;
    byte pad[0x38];
    u16 free, count;
    int allocated;
    Entry* entries;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nAllocationCount;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        Allocator* allocator = g_MemAlloc_14D40B538;
        capacity = nNew;
        _ReadWriteBarrier();
        Entry* memory = data;
        if (memory)
        {
            allocator = AllocatorHandle(allocator);
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                nNew = capacity;
                memory = data;
                g_MemAlloc_14D40B538 = allocator;
            }
            data = static_cast<Entry*>(AllocatorHandle(allocator)->Reallocate(memory, nNew * sizeof(Entry)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            allocator = AllocatorHandle(allocator);
            if (!allocator)
                g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
            data = static_cast<Entry*>(allocator->Allocate(bytes));
        }
    }
};
}

extern "C" int full_1696CCF50;
extern "C" int failed_1696D04F0;

// @decomp va=0x14069b1b0 symbol=AllocateNode_14069B1B0 status=cleaned name=AllocateNode subsys=client_entities
extern "C" u16 AllocateNode_14069B1B0(Pool* self)
{
    u16 index;
    if (self->free == 0xffff)
    {
        int next = self->allocated;
        if (u16(next) != next || u16(next) == 0xffff)
        {
            if (full_1696CCF50 < 10)
                ++full_1696CCF50;
            return 0xffff;
        }
        if (self->allocated == self->capacity)
        {
            self->EnsureCapacity(self->capacity + 1);
            self->entries = self->data;
            if (self->allocated >= self->capacity)
            {
                if (failed_1696D04F0 < 10)
                    ++failed_1696D04F0;
                return 0xffff;
            }
        }
        index = u16(self->allocated++);
    }
    else
    {
        index = self->free;
        self->free = self->data[self->free].next;
    }
    self->data[index].previous = index;
    self->data[index].next = index;
    ++self->count;
    return index;
}
} // namespace src_m5

// --- Merged from zq2c_pending_observers.cpp ---
namespace src_m6 {
// Register pending observers.

namespace
{
static FORCEINLINE s64 AllocationSize(s64 value)
{
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(value));
}

struct IMemAlloc
{
    virtual void  Reserved0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  Reserved2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  Reserved4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)Memory()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)Memory()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = AllocationSize((s64)(elem + 1)) - AllocationSize(m_Memory.m_nAllocationCount);
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        ++m_Size;
        return elem;
    }
};

struct Registration
{
    byte reserved[0x10];
    CUtlVector<void*> observers;
};

struct Node
{
    int left, right;
    byte reserved[8];
    void* key;
    Registration* registration;
};

extern "C"
{
    extern bool (*g_Less_142323380)(void* const*, void* const*);
    extern Node* g_Nodes_142323388;
    extern int g_Root_1423233A0;
    struct PendingObserver
    {
        void* key;
        void* observer;
        PendingObserver* next;
    };
    extern PendingObserver* g_PendingObservers_14D4150E8;
}

static DECOMP_NOINLINE Node* TreeLinks_140901340(void*, int index)
{
    static Node nil = {-1, -1};
    return index == -1 ? &nil : &g_Nodes_142323388[index];
}

}

// @decomp va=0x1406de580 symbol=AddPendingObservers_1406DE580 status=cleaned name=AddPendingObservers subsys=client_entities
extern "C" DECOMP_NOINLINE void AddPendingObservers_1406DE580()
{
    for (auto* pending = g_PendingObservers_14D4150E8; pending; pending = pending->next)
    {
        void* key = pending->key;
        void* observer = pending->observer;
        if (!key)
            continue;
        struct Lookup
        {
            void* key;
            Registration* registration;
        } lookup;
        lookup.key = key;
        int index = g_Root_1423233A0;
        if (index == -1)
            continue;
        ptrdiff_t previous;
        do
        {
            previous = index;
            if (g_Less_142323380(&lookup.key, &g_Nodes_142323388[index].key))
            {
                index = TreeLinks_140901340(nullptr, index)->left;
                continue;
            }
            if (!g_Less_142323380(&g_Nodes_142323388[previous].key, &lookup.key))
                goto found;
            index = TreeLinks_140901340(nullptr, index)->right;
        } while (index != -1);
        continue;

    found:
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(index)) != -1)
        {
            Registration* registration = g_Nodes_142323388[previous].registration;
            auto& vector = registration->observers;
            int found = -1;
            for (int i = 0; i < vector.m_Size; ++i)
            {
                if (vector.m_Memory.m_pMemory[i] == observer)
                {
                    found = i;
                    break;
                }
            }
            if (found >= 0)
                continue;
            const int slot = vector.AddToTail();
            vector.m_Memory.m_pMemory[slot] = observer;
        }
    }
}
} // namespace src_m6

// --- Merged from zq2c_physics_prop_keyvalue.cpp ---
namespace src_m7 {
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct PhysicsProp
{
    byte reservedBeforeModel[0x30];
    const char* modelName;
    byte reservedBeforeHealth[0x3e0 - 0x38];
    int health;
    byte reservedBeforeFadeIndex[0x742 - 0x3e4];
    unsigned short fadeIndex;
    byte reservedBeforeFadeDistance[0x804 - 0x744];
    float fadeDistance;
    byte reservedBeforePhysicsMode[0x1310 - 0x808];
    int physicsMode;
    byte reservedBeforeDamageScale[0x131c - 0x1314];
    float physicsDamageScale;
    unsigned spawnFlags;
    float inertiaScale;
    float gravityScale;
    float angularDamping;
    float linearDamping;
};

struct FadeRecord
{
    float distance;
    byte reserved[12];
};
DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

extern "C" byte g_ModelNamePool_1647CCF48;
extern "C" FadeRecord g_FadeRecords_1643F2B64[];
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" long long ParseInteger_14047C560(const char*);
extern "C" float ParseFloat_14047C650(const char*);
extern "C" const char* InternModelName_14047BDA0(void*, const char*);
extern "C" void SetPropSkin_1405F9DE0(PhysicsProp*, long long);
extern "C" bool BaseKeyValue_1407D59C0(PhysicsProp*, const char*, const char*);

// @decomp va=0x140738a70 symbol=PhysicsPropKeyValue_140738A70 status=cleaned name=C_PhysPropClientside::vfunc_29 subsys=client_entities
extern "C" DECOMP_NOINLINE bool PhysicsPropKeyValue_140738A70(PhysicsProp* prop, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "physdamagescale"))
    {
        prop->physicsDamageScale = static_cast<float>(ParseDouble_1411B2F0C(value));
    }
    else if (!Compare_140466D30(key, "health"))
    {
        prop->health = static_cast<int>(ParseInteger_14047C560(value));
    }
    else if (!Compare_140466D30(key, "spawnflags"))
    {
        prop->spawnFlags = static_cast<unsigned>(ParseInteger_14047C560(value));
    }
    else if (!Compare_140466D30(key, "model"))
    {
        prop->modelName = value && *value ? InternModelName_14047BDA0(&g_ModelNamePool_1647CCF48, value) : nullptr;
    }
    else if (!Compare_140466D30(key, "fadedist"))
    {
        const float distance = ParseFloat_14047C650(value);
        const unsigned index = prop->fadeIndex;
        prop->fadeDistance = distance;
        g_FadeRecords_1643F2B64[index].distance = distance;
    }
    else if (!Compare_140466D30(key, "inertiaScale"))
    {
        prop->inertiaScale = ParseFloat_14047C650(value);
    }
    else if (!Compare_140466D30(key, "GravityScale"))
    {
        const __m128 gravity = _mm_set_ss(ParseFloat_14047C650(value));
        prop->gravityScale = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(gravity, _mm_setzero_ps()), _mm_set_ss(1.0f)));
    }
    else if (!Compare_140466D30(key, "AngularDamping"))
    {
        const __m128 damping = _mm_set_ss(ParseFloat_14047C650(value));
        prop->angularDamping = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), damping));
    }
    else if (!Compare_140466D30(key, "LinearDamping"))
    {
        const __m128 damping = _mm_set_ss(ParseFloat_14047C650(value));
        prop->linearDamping = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), damping));
    }
    else if (!Compare_140466D30(key, "skin"))
    {
        SetPropSkin_1405F9DE0(prop, ParseInteger_14047C560(value));
    }
    else if (!Compare_140466D30(key, "physicsmode"))
    {
        prop->physicsMode = static_cast<int>(ParseInteger_14047C560(value));
    }
    else if (!BaseKeyValue_1407D59C0(prop, key, value))
        return false;
    return true;
}
} // namespace src_m7
