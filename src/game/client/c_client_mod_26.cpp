// Consolidated Source Engine decompilation unit.
#include "tier0/memalloc.h"
#include <string.h>
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from zqsl_glyphbackground.cpp ---
namespace src_m0 {
namespace
{
struct Key
{
    const char* name;
    void* texture;
};
struct Node
{
    int left, right, parent, color;
    Key key;
};
struct Tree
{
    bool (*less)(const Key*, const Key*);
    Node* nodes;
    u64 capacity, grow;
    int root;
};
extern "C" Tree g_Textures_1422CD618;
extern "C" Node* GetNode_140711BF0(Tree*, int);
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE void SetName(char* output, const char* name)
{
    strncpy(output, name, 256);
    output[255] = 0;
}
}

// @decomp va=0x1409a3390 symbol=GetButtonBackgroundTexture_1409A3390 status=cleaned name=MixedFontMessage::GetButtonBackgroundTexture subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* GetButtonBackgroundTexture_1409A3390(const char* button, bool* showLabel)
{
    if (showLabel)
        *showLabel = false;
    char output[256];
    if (!strcmp(button, "X_BUTTON")
        || !strcmp(button, "Y_BUTTON")
        || !strcmp(button, "A_BUTTON")
        || !strcmp(button, "B_BUTTON")
        || !strcmp(button, "L_SHOULDER")
        || !strcmp(button, "R_SHOULDER")
        || !strcmp(button, "BACK")
        || !strcmp(button, "START")
        || !strcmp(button, "STICK1")
        || !strcmp(button, "STICK2")
        || !strcmp(button, "L_TRIGGER")
        || !strcmp(button, "R_TRIGGER")
        || !strcmp(button, "UP")
        || !strcmp(button, "DOWN")
        || !strcmp(button, "LEFT")
        || !strcmp(button, "RIGHT"))
        return nullptr;
    if (!strcmp(button, "MOUSE1"))
        SetName(output, "icon_mouseLeft");
    else if (!strcmp(button, "MOUSE2"))
        SetName(output, "icon_mouseRight");
    else if (!strcmp(button, "MOUSE3"))
        SetName(output, "icon_mouseThree");
    else if (!strcmp(button, "MWHEELUP"))
        SetName(output, "icon_mouseWheel_up");
    else if (!strcmp(button, "MWHEELDOWN"))
        SetName(output, "icon_mouseWheel_down");
    else if (!strcmp(button, "UPARROW"))
        SetName(output, "icon_key_up");
    else if (!strcmp(button, "LEFTARROW"))
        SetName(output, "icon_key_left");
    else if (!strcmp(button, "DOWNARROW"))
        SetName(output, "icon_key_down");
    else if (!strcmp(button, "RIGHTARROW"))
        SetName(output, "icon_key_right");
    else
    {
        const char* name;
        if (!Compare_140466D30(button, "SEMICOLON") || !Compare_140466D30(button, "F10")
            || !Compare_140466D30(button, "F11") || !Compare_140466D30(button, "F12")
            || s64(strlen(button)) <= 2)
            name = "icon_key_generic";
        else
            name = "icon_key_wide";
        SetName(output, name);
        if (showLabel)
            *showLabel = true;
    }
    Key key;
    key.name = output;
    auto& tree = g_Textures_1422CD618;
    int index = tree.root;
    while (index != -1)
    {
        if (tree.less(&key, &tree.nodes[index].key))
            index = GetNode_140711BF0(&tree, index)->left;
        else if (tree.less(&tree.nodes[index].key, &key))
            index = GetNode_140711BF0(&tree, index)->right;
        else
            break;
    }
    return index != -1 ? tree.nodes[index].key.texture : nullptr;
}
} // namespace src_m0

// --- Merged from zqsl_grid_button_settings.cpp ---
namespace src_m1 {
namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

struct Button
{
    struct Methods
    {
        void* (*GetVPanel)(Button*);
        void* reserved[250];
        void (*SetRuiFont)(Button*, unsigned int);
    }* methods;
    byte pad[0x2f1];
    byte labelColor, activeColor, labelAlpha, activeAlpha;
    byte reserved[0x18c];
    bool settingsApplied;
    byte data[0x246];
    byte ruiSettings[0x90];
    bool label;
    byte pad2[3];
    int defaultHeight;
};

struct Surface
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(Surface*, void*, int*, int*);
        void* pad[44];
        void (*SetLayer)(Surface*, void*, int);
        void* unused[102];
        u16 (*GetRuiFont)(Surface*, const char*);
    }* methods;
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" void ApplyRuiSettings_140938260(byte*, Button*, Key*);
extern "C" void ApplyBaseSettings_140946BF0(Button*, Key*);
extern "C" void RefreshLabel_1404AE230(Button*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);

static FORCEINLINE int GetInt(Key* settings, const char* name, int fallback = 0)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
    {
        switch (key->type)
        {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            return 0;
        default:
            return key->integer;
        }
    }
    return fallback;
}
}

// @decomp va=0x140938ee0 symbol=GridButton_ApplySettings status=cleaned name=GridButton::vfunc_95 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_ApplySettings(Button* button, Key* settings)
{
    Surface* panelSurface = g_PanelSurface_14D40B358;
    auto* panelMethods = panelSurface->methods;
    panelMethods->SetLayer(panelSurface, button->methods->GetVPanel(button), 5);
    ApplyRuiSettings_140938260(button->ruiSettings, button, settings);
    ApplyBaseSettings_140946BF0(button, settings);

    int label = GetInt(settings, "behave_as_label");
    button->label = label != 0;
    if (label)
    {
        int wide, tall;
        Surface* surface = g_PanelSurface_14D40B358;
        auto* methods = surface->methods;
        methods->GetSize(surface, button->methods->GetVPanel(button), &wide, &tall);
        int height = GetInt(settings, "ruiDefaultHeight", tall);
        surface = g_Surface_14D40B3B0;
        button->defaultHeight = height;
        methods = surface->methods;
        surface = reinterpret_cast<Surface*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)surface)));
        u16 font = methods->GetRuiFont(surface, GetString_140474AE0(settings, "ruiFont", ""));
        button->methods->SetRuiFont(button, font);
        button->activeColor = button->labelColor;
        button->activeAlpha = button->labelAlpha;
        RefreshLabel_1404AE230(button);
    }
    button->settingsApplied = true;
}
} // namespace src_m1

// --- Merged from zqsl_hudrecord.cpp ---
namespace src_m2 {
namespace
{
struct String
{
    const char* data;
    u64 capacity, grow, size;
};
struct Array
{
    void* data;
    u64 capacity, grow;
    int count;
};
struct List
{
    void** vtable;
    Array array;
};
struct Record
{
    String name;
    List lists[4];
};
struct Node
{
    u16 left, right, parent, color;
    Record record;
};
static_assert(sizeof(Node) == 200, "Record tree node stride");
struct Tree
{
    bool (*less)(const Record*, const Record*);
    Node* nodes;
    u64 capacity, grow;
    u16 root, count;
};
extern "C" const Node* GetNode_1409C51E0(Tree*, u16);
extern "C" u16 AllocateNode_1409C4FA0(Tree*);
extern "C" void Rebalance_1409C5D90(Tree*, u16);
extern "C" void CUtlString_SetDirect(String*, const char*, u64);
extern "C" void CopyArray_1409B4950(Array*, void*, int);
extern "C" void* g_ListTable_141491C58[];

static FORCEINLINE void Copy(List& dst, const List& src)
{
    Array* array = &dst.array;
    array->data = nullptr;
    array->capacity = 0;
    array->grow = 0;
    array->count = 0;
    dst.vtable = g_ListTable_141491C58;
    CopyArray_1409B4950(array, src.array.data, src.array.count);
}

extern "C" void FourVecs_Dtor_hm(List*);

static FORCEINLINE void InitializeList(List& list)
{
    list.array.data = nullptr;
    list.array.capacity = 0;
    list.array.grow = 0;
    list.array.count = 0;
    list.vtable = g_ListTable_141491C58;
}
}

// @decomp va=0x1409b05b0 symbol=FindHudRecord_1409B05B0 status=cleaned name=FindHudRecord subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u16 FindHudRecord_1409B05B0(Tree* tree, const String* key)
{
    alignas(16) Record record;
    _mm_store_si128(reinterpret_cast<__m128i*>(&record.name), _mm_setzero_si128());
    _mm_store_si128(reinterpret_cast<__m128i*>(&record.name.grow), _mm_castps_si128(_mm_setzero_ps()));
    InitializeList(record.lists[0]);
    InitializeList(record.lists[1]);
    InitializeList(record.lists[2]);
    InitializeList(record.lists[3]);
    CUtlString_SetDirect(&record.name, key->data, key->size);
    u16 index = tree->root;
    while (index != 0xffff)
    {
        if (tree->less(&record, &tree->nodes[index].record))
            index = GetNode_1409C51E0(tree, index)->left;
        else if (tree->less(&tree->nodes[index].record, &record))
            index = GetNode_1409C51E0(tree, index)->right;
        else
            break;
    }

    FourVecs_Dtor_hm(record.lists);
    record.name.size = 0;
    if (s64(record.name.grow) >= 0 && record.name.data)
        MemAlloc_Get()->FreeImpl(const_cast<char*>(record.name.data));
    return index;
}

// @decomp va=0x1409b4a90 symbol=InsertHudRecord_1409B4A90 status=cleaned name=InsertHudRecord subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u16 InsertHudRecord_1409B4A90(Tree* tree, const Record* value)
{
    u16 index = tree->root;
    u16 parent = 0xffff;
    bool left = false;
    while (index != 0xffff)
    {
        parent = index;
        if (tree->less(value, &tree->nodes[index].record))
        {
            index = GetNode_1409C51E0(tree, index)->left;
            left = true;
        }
        else
        {
            index = GetNode_1409C51E0(tree, index)->right;
            left = false;
        }
    }
    u16 id = AllocateNode_1409C4FA0(tree);
    Node& node = tree->nodes[id];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            tree->nodes[parent].left = id;
        else
            tree->nodes[parent].right = id;
    }
    else
        tree->root = id;
    Rebalance_1409C5D90(tree, id);
    ++tree->count;
    Record& dst = tree->nodes[id].record;
    dst.name.data = nullptr;
    dst.name.capacity = 0;
    dst.name.grow = 0;
    dst.name.size = 0;
    const char* text = !value->name.size ? "" : value->name.data;
    CUtlString_SetDirect(&dst.name, text, text ? strlen(text) + 1 : 0);
    Copy(dst.lists[0], value->lists[0]);
    Copy(dst.lists[1], value->lists[1]);
    Copy(dst.lists[2], value->lists[2]);
    Copy(dst.lists[3], value->lists[3]);
    return id;
}
} // namespace src_m2

// --- Merged from zqsl_hudrelease.cpp ---
namespace src_m3 {
namespace
{
struct Entry { u32 flags; byte data[12]; };
struct Manager { byte pad[0x60]; byte* storage; };
struct Context { byte pad[8]; Manager* manager; };
struct Item;
struct Registry
{
    byte pad[0xfa20];
    Context* context;
    int slot;
    Item** items;
    byte reserved[16];
    int count;

    FORCEINLINE int Find(Item* item)
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == item)
                return i;
        return -1;
    }
    FORCEINLINE void Remove(Item* item)
    {
        int i = Find(item);
        if (i != -1 && count > 0)
        {
            if (i != count - 1)
                items[i] = items[count - 1];
            --count;
        }
    }
};
struct Link { Link* prev; Link* next; Item* item; };
struct Parent { byte pad[0x150]; Item* slots[1]; };
struct Resource
{
    struct Methods { void (*Destroy)(Resource*, unsigned); }* methods;
};
extern "C" void* g_HudTable_1414912D0[];
extern "C" void* g_BaseTable_141491BF0[];
extern "C" void Unregister_140B34440(void*, Entry*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

struct Item
{
    void** table;
    Link link;
    byte pad[8];
    Parent* parent;
    byte pad2[8];
    Registry* registry;
    byte pad3[0x118];
    Resource* resource;
    byte pad4[8];
    Entry* groups[28];
    Entry* extra[4];
    Entry* single;

    FORCEINLINE void Reset()
    {
        if (resource)
        {
            resource->methods->Destroy(resource, 1);
            resource = nullptr;
        }
    }
    static FORCEINLINE void Release(Context* context, Entry*& slot)
    {
        Entry* entry = slot;
        if (entry)
        {
            if (entry->flags & 0x8000000)
                Unregister_140B34440(context->manager->storage + 0x4050, entry);
            SizedDelete_14117FCF0(entry, sizeof(Entry));
            slot = nullptr;
        }
    }
};
}

// @decomp va=0x14097d7e0 symbol=DestroyItem_14097D7E0 status=cleaned name=HudItem__Destroy subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DestroyItem_14097D7E0(Item* self)
{
    self->table = g_HudTable_1414912D0;
    self->registry->Remove(self);
    self->Reset();
    Context* context = self->registry->context;
    Entry** slot = self->groups;
    for (size_t i = 7; i > 0; --i)
        for (size_t j = 4; j > 0; --j)
            Item::Release(context, *slot++);
    slot = self->extra;
    for (size_t j = 4; j > 0; --j)
        Item::Release(context, *slot++);
    Entry* single = self->single;
    Item::Release(context, single);
    self->single = nullptr;
    self->Reset();
    if (self->parent)
    {
        self->parent->slots[self->registry->slot] = nullptr;
    }
    self->parent = nullptr;
    _ReadWriteBarrier();
    if (self->link.next)
    {
        Link* current = self->link.next;
        do
        {
            Link* next = current->next;
            current->prev = nullptr;
            current->next = nullptr;
            current->item = nullptr;
            current = next;
        } while (current);
    }
    reinterpret_cast<Item*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self)))->link.next = nullptr;
    if (self->link.prev)
    {
        self->link.prev->next = nullptr;
        if (self->link.next)
            self->link.next->prev = self->link.prev;
    }
    self->link.item = nullptr;
    static_cast<volatile Item*>(self)->table = g_BaseTable_141491BF0;
}
} // namespace src_m3

// --- Merged from zqsl_hudreset.cpp ---
namespace src_m4 {
namespace
{
struct NPC { byte pad[0x1754]; float times[3]; };
struct Player
{
    struct Methods
    {
        void* pad[0x528/8];
        bool (*IsNPC)(Player*);
        void* pad2[3];
        NPC* (*GetNPC)(Player*);
    }* methods;
    byte pad[0x50];
    u32 flags;
    byte pad2[0x730-0x5c];
    bool excluded;
    byte pad3[0x9e8-0x731];
    u64 mask;
    byte pad4[0x1340-0x9f0];
    float times[3];

    FORCEINLINE bool Eligible() { return !(flags & 1) && (mask & 1); }
};
struct Node { Player* player; u16 previous, next; u32 unused; };
extern "C" Player** g_Others_14231EB30;
extern "C" int g_NumOthers_14231EB48;
extern "C" Node* g_Nodes_14233F328;
extern "C" u16 g_First_14233F340;
extern "C" Player** g_Decoys_164C7C8E0;
extern "C" s64 g_NumDecoys_164C7C8F8;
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
static FORCEINLINE Player* GetPlayer(s64 i, int n, Slot* forward, Slot* reverse, int limit)
{
    if (i < 1 || n > limit)
        return nullptr;
    Slot* slot;
    if (i <= -2)
        slot = reinterpret_cast<Slot*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)reverse)));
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


}

// @decomp va=0x14096d280 symbol=ResetHudTimes_14096D280 status=cleaned name=Hud__ResetTimes subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ResetHudTimes_14096D280()
{
    Player* players[128];
    int count = 0;
    int i = 1;
    int limit = g_Globals_14171F448->maxPlayers;
    if (i <= limit)
    {
        Slot* forward = &g_Entities_141F33F58[1];
        Slot* reverse = &g_Entities_141F33F58[16381];
        s64 index = i;
        do
        {
            Player* player = GetPlayer(index, i, forward, reverse, limit);
            if (player && player->Eligible())
            {
                if (s64(count) >= 128)
                    break;
                players[count++] = player;
            }
        } while (++i, index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index + 1)), --reverse, ++forward, i <= (limit = g_Globals_14171F448->maxPlayers));
    }

    Player** others = g_NumOthers_14231EB48 > 0 ? g_Others_14231EB30 : nullptr;
    int n = g_NumOthers_14231EB48 < 128 - count ? g_NumOthers_14231EB48 : 128 - count;
    for (int j = 0; j < n; ++j)
        if (others[j]->Eligible())
            players[count++] = others[j];
    for (u16 j = g_First_14233F340; j != 0xffff && s64(count) < 128; j = g_Nodes_14233F328[j].next)
    {
        Player* player = g_Nodes_14233F328[j].player;
        if (player->mask & 1)
            players[count++] = player;
    }
    // Decoy registration supplies non-null entries for the mask test.
    u64 decoys;
    _addcarry_u64(0, 0, g_NumDecoys_164C7C8F8, &decoys);
    for (int j = 0; j < int(decoys) && s64(count) < 128; ++j)
    {
        Player* player = g_Decoys_164C7C8E0[j];
        if (player && ((player->flags & 1) || player->excluded))
            continue;
        if (player->mask & 1)
            players[count++] = player;
    }
    for (int j = 0; j < count; ++j)
    {
        Player* player = players[j];
        if (player->methods->IsNPC(player))
        {
            NPC* npc = player->methods->GetNPC(player);
            npc->times[2] = npc->times[1] = npc->times[0] = -1000.0f;
        }
        else
            player->times[2] = player->times[1] = player->times[0] = -1000.0f;
    }
}
} // namespace src_m4

// --- Merged from zqsl_modelrecord.cpp ---
namespace src_m5 {
namespace
{
struct Frame { byte data[0x4d8]; };
struct Frames { Frame* data; s64 capacity, grow; int count; };
struct Record
{
    void* model;
    int index, flags;
    void* methods;
    Frames frames;
};
struct Node { u16 left, right, parent, tag; Record entry; };
struct Tree
{
    bool (*less)(const Record*, const Record*);
    Node* nodes;
    u64 capacity, grow;
    u16 root, count;
};
extern "C" Node* TreeLinks_140911CB0(Tree*, u16);
extern "C" u16 NewTreeNode_140911AC0(Tree*);
extern "C" void Tree_InsertRebalanceShort_140911D60(Tree*, u16);
extern "C" void UtlVec4D8_Grow_911980(Frames*, int);
extern "C" void* g_RecordMethods_14147A830[];
static_assert(sizeof(Node) == 64, "Tree node size");
}

// @decomp va=0x140911640 symbol=InsertModelRecord_140911640 status=cleaned name=InsertModelRecord subsys=client_entities
extern "C" DECOMP_NOINLINE u16 InsertModelRecord_140911640(Tree* tree, const Record* record)
{
    u16 parent = 0xffff;
    u16 index = tree->root;
    bool left = false;
    while (index != 0xffff)
    {
        parent = index;
        if (tree->less(record, &tree->nodes[index].entry))
        {
            index = TreeLinks_140911CB0(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_140911CB0(tree, index)->right;
            left = false;
        }
    }

    index = NewTreeNode_140911AC0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.tag = 0;
    if (parent != 0xffff)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    Tree_InsertRebalanceShort_140911D60(tree, index);
    ++tree->count;
    record = reinterpret_cast<const Record*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)record)));
    Record& entry = tree->nodes[index].entry;
    entry.model = record->model;
    entry.index = record->index;
    entry.flags = record->flags;
    Frames& dest = entry.frames;
    dest.data = nullptr;
    dest.capacity = 0;
    dest.grow = 0;
    static_cast<volatile Frames&>(dest).count = 0;
    entry.methods = g_RecordMethods_14147A830;
    int count = record->frames.count;
    Frame* src = record->frames.data;
    dest.count = 0;
    if (count)
    {
        UtlVec4D8_Grow_911980(&dest, count);
        s64 move = dest.count - count;
        if (move > 0 && count > 0)
            memmove(dest.data + count, dest.data, move * sizeof(Frame));
        for (int i = 0; i < count; ++i)
            memset(dest.data + i, 0, sizeof(Frame));
    }
    for (int i = 0; i < count; ++i)
        dest.data[i] = src[i];
    return index;
}
} // namespace src_m5

// --- Merged from zqsl_resolution.cpp ---
namespace src_m6 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Init_140462930();
template<class T, class N>
struct Buffer
{
    T* data;
    u64 capacity;
    s64 grow;
    N count;
    FORCEINLINE void Purge()
    {
        count = 0;
        if (grow >= 0)
        {
            if (data)
            {
                auto* allocator = g_Allocator_14D40B538;
                T* storage = data;
                if (!allocator)
                {
                    allocator = Init_140462930();
                    storage = data;
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->methods->Free(allocator, storage);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Option
{
    Buffer<char, u64> name, value;
    u64 flags;
};
struct Selector
{
    byte pad[0x4a8];
    int selected;
    byte gap[0x548 - 0x4ac];
    Buffer<Option, int> options;
};
struct Panel
{
    byte pad[0x3f0];
    Selector* mode;
    void* other;
    Selector* resolutions;
    byte gap[0x524 - 0x408];
    struct { int width, height; byte pad[12]; } modes[1];
};
struct Engine
{
    struct Methods
    {
        void* slots[23];
        void (*Execute)(Engine*, const char*);
    }* methods;
};
struct Setting { byte pad[0x6c]; int value; };
extern "C" Panel* g_Panel_14D4E6D08;
extern "C" Engine* g_Engine_14D415040;
extern "C" Setting* g_Reset_142335CF8;
extern "C" byte g_Changed_14D4DCFCF;
extern "C" void Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Rebuild_1409AD2F0(Panel*);
extern "C" void Refresh_1409AE910(Panel*);
}

// @decomp va=0x1409ac110 symbol=ResolutionChanged_1409AC110 status=cleaned name=VideoOptionsPanel::ResolutionChanged subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ResolutionChanged_1409AC110(void*, int, int, int, int, int width, int height)
{
    Panel* panel = g_Panel_14D4E6D08;
    int mode = panel->mode->selected;
    if (g_Reset_142335CF8->value)
        g_Engine_14D415040->methods->Execute(g_Engine_14D415040, "uiscript_reset");
    char command[256];
    Format_14047CBE0(command, sizeof(command), "uiscript_resolutionchanged %d\n", g_Changed_14D4DCFCF);
    g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
    g_Changed_14D4DCFCF = 0;
    if ((panel->modes[mode].width != width || panel->modes[mode].height != height) && !g_Reset_142335CF8->value)
    {
        auto* list = panel->resolutions;
        list->selected = 0;
        _ReadWriteBarrier();
        for (int i = list->options.count - 1; i >= 0; --i)
        {
            auto& item = list->options.data[i];
            item.value.Purge();
            item.name.Purge();
        }
        list->options.Purge();
        Rebuild_1409AD2F0(panel);
        Refresh_1409AE910(panel);
    }
}
} // namespace src_m6

// --- Merged from zqsl_scripts.cpp ---
namespace src_m7 {
namespace
{
struct Document;
struct Pool
{
    void* allocator;
    void (*release)(Pool*, Document*);
};
struct VM
{
    byte pad[0x60];
    void* context;
};
struct Scripts
{
    byte pad[8];
    VM* vm;
    byte reserved[0x28];
    int type;
};
extern "C" {
extern bool g_Reset_14D4E6FBA;
extern bool g_HasLevel_14D4D9694[];
extern bool g_Missing_14D4D969C[];
extern Pool g_Pool_14171C180;
const char* LevelName_1408B1A70();
int Format_14047CBE0(char*, size_t, const char*, ...);
Document* Load_140C957E0(const char*);
void Error_140464C60(const char*, ...);
void Prepare_1408B16D0(int, Document*);
void Gather_140C958E0(int, const char*, Document*, const char**, int*, const char**, int);
bool Run_1408B14B0(Scripts*, int, const char**, int);
void FreeValue_140444890(Document*, Pool*);
void Clean_1410656A0(VM*);
void Finish_140B34FF0(void*);
}
}

// @decomp va=0x1408b1740 symbol=LoadScripts_1408B1740 status=cleaned name=LoadScripts subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadScripts_1408B1740(Scripts* self)
{
    int type = self->type;
    g_Reset_14D4E6FBA = false;
    char level[128];
    Format_14047CBE0(level, sizeof(level), "%s%s.rson", "scripts/levels/", LevelName_1408B1A70());
    const char* path = "scripts/vscripts/scripts.rson";
    Document* base = Load_140C957E0(path);
    if (!base)
        Error_140464C60("Could not open %s\n", path);
    Document* extra = nullptr;
    if (type != 2)
        extra = Load_140C957E0(level);
    int count = 0;
    const char* files[1024];
    Prepare_1408B16D0(type, base);
    Gather_140C958E0(type, path, base, files, &count, nullptr, 0);
    int baseCount = count;
    bool success = Run_1408B14B0(self, type, files, baseCount);
    g_HasLevel_14D4D9694[type] = false;
    g_Missing_14D4D969C[type] = false;
    if (success && type != 2)
    {
        count = 0;
        if (extra)
        {
            g_HasLevel_14D4D9694[type] = true;
            Prepare_1408B16D0(type, extra);
            const char* levelFiles[1024];
            Gather_140C958E0(type, level, extra, levelFiles, &count, files, baseCount);
            success = Run_1408B14B0(self, type, levelFiles, count);
        }
        else
            g_Missing_14D4D969C[type] = true;
    }
    if (extra)
    {
        FreeValue_140444890(extra, &g_Pool_14171C180);
        g_Pool_14171C180.release(&g_Pool_14171C180, extra);
    }
    FreeValue_140444890(base, &g_Pool_14171C180);
    if (base)
        g_Pool_14171C180.release(&g_Pool_14171C180, base);
    Clean_1410656A0(self->vm);
    if (success)
        Finish_140B34FF0(self->vm->context);
    return success;
}
} // namespace src_m7

// --- Merged from zqsl_sliderkey.cpp ---
namespace src_m8 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* obj, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Slider
{
    void** methods;
    byte pad[0x310 - 8];
    bool inverted;
    byte gap[15];
    float value, step;
};
struct User { byte pad[0x34c]; int active; };
extern "C" Object* Surface_14D40B3B0;
extern "C" Object* System_14D40B350;
extern "C" void* Context_14D4108C0;
extern "C" bool Pending_14D410873;
extern "C" User* g_User_14D4DCFE8;
extern "C" void PanelKey_1404C72B0(Slider*, int);
extern "C" void SetSliderValue_14094DD90(Slider*, float, bool);

static FORCEINLINE int Controller(int key, int offset)
{
    if (unsigned(offset) <= 193)
    {
        if (unsigned(offset) <= 127) return offset / 32;
        if (key >= 243 && key <= 258) return (key - 243) / 4;
        if (key >= 259 && key <= 306) return (key - 259) / 12;
    }
    return 0;
}
static FORCEINLINE int Normalize(int key, int offset)
{
    if (unsigned(offset) <= 127) return offset % 32 + 115;
    if (key >= 243 && key <= 258) return (key - 243) % 4 + 243;
    if (key >= 259 && key <= 306) return (key - 259) % 12 + 259;
    return key;
}
static FORCEINLINE void BeginNavigation(int offset)
{
    if (unsigned(offset) > 193 && !Context_14D4108C0)
    {
        Context_14D4108C0 = Call<0x40, void*>(System_14D40B350);
        Call<0x58, void>(System_14D40B350, Context_14D4108C0, nullptr);
        Call<0x228, void>(Surface_14D40B3B0, true);
    }
}
}

// @decomp va=0x14094f160 symbol=SliderKey_14094F160 status=cleaned name=HudSlider::OnKeyCodePressed subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderKey_14094F160(Slider* self, int key)
{
    int offset = key - 115;
    int index = Controller(key, offset);
    int code = Normalize(key, offset);
    if (index != g_User_14D4DCFE8->active || index < 0)
        return;
    switch (code)
    {
    case 88: case 243:
        Call<0x5b8, void>(self);
        BeginNavigation(offset);
        Pending_14D410873 = true;
        Call<0x338, void>(Surface_14D40B3B0, "Menu.Focus");
        break;
    case 90: case 245:
        Call<0x5c0, void>(self);
        BeginNavigation(offset);
        Pending_14D410873 = true;
        Call<0x338, void>(Surface_14D40B3B0, "Menu.Focus");
        break;
    case 91: case 244: case 265:
        BeginNavigation(offset);
        {
            auto methods = self->methods;
            Pending_14D410873 = true;
            if (reinterpret_cast<bool (*)(Slider*)>(methods[0x1f8 / 8])(self))
            {
                if (!self->inverted)
                    SetSliderValue_14094DD90(self, self->value + self->step, false);
                else
                    SetSliderValue_14094DD90(self, self->value - self->step, false);
            }
        }
        break;
    case 89: case 246: case 266:
        BeginNavigation(offset);
        {
            auto methods = self->methods;
            Pending_14D410873 = true;
            if (reinterpret_cast<bool (*)(Slider*)>(methods[0x1f8 / 8])(self))
            {
                if (!self->inverted)
                    SetSliderValue_14094DD90(self, self->value - self->step, false);
                else
                    SetSliderValue_14094DD90(self, self->value + self->step, false);
            }
        }
        break;
    default:
        PanelKey_1404C72B0(self, key);
        break;
    }
}
} // namespace src_m8

// --- Merged from zqsl_tag.cpp ---
namespace src_m9 {
namespace
{
struct Effect
{
    float fraction;
    int system;
    int type;
    float start, end;
    char name[32];
};
struct Effects
{
    Effect* items;
    s64 capacity, grow;
    int count;
};
struct HealthEffect
{
    float fraction;
    int system;
    char name[32], secondary[32], tertiary[32];
    bool loop;
};
struct HealthEffects
{
    HealthEffect* items;
    s64 capacity, grow;
    int count;
};
struct Tag
{
    byte pad[0x28];
    HealthEffects health;
    Effects damage;
};
struct Node
{
    int left, right, parent, color;
    const char* name;
    Tag* tag;
};
struct Tree
{
    bool (*less)(const char* const*, const char* const*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
struct Group { byte reserved; bool dirty; byte pad[6]; Tree tree; };
struct Systems
{
    struct Methods
    {
        void* pad[8];
        void (*Precache)(Systems*, int, const char*, int, void*);
        int (*Find)(Systems*, const char*);
    }* methods;
};

extern "C"
{
    extern Group* g_Group_14D415130;
    extern Systems* g_Systems_14D414768;
    extern bool* g_Dirty_14D415058;
    void Error_1408DDB70(const char*, ...);
    Node* TreeLinks_140711EC0_W8(Tree*, int);
    int AddTag_1406EB2B0(const char*);
    char* CopyName_1411BD6D0(char*, const char*, size_t);
    void ModelFxGroup_Bind_1406EBA20();
    int UtlVec6C_AddToTail_70A130(HealthEffects*, const HealthEffect*);
    int UtlVec34_AddToTail_70A2A0(Effects*, const Effect*);
}

static FORCEINLINE int FindTag(Group* group, const char* name)
{
    if (name)
    {
        Tree& tree = group->tree;
        int i = tree.root;
        const char* key = name;
        while (i != -1)
        {
            if (tree.less(&key, &tree.nodes[i].name))
                i = TreeLinks_140711EC0_W8(&tree, i)->left;
            else if (tree.less(&tree.nodes[i].name, &key))
                i = TreeLinks_140711EC0_W8(&tree, i)->right;
            else
                break;
        }
        i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i));
        if (i != -1)
            return i;
    }
    return AddTag_1406EB2B0(name);
}

static FORCEINLINE int FindSystem(const char* name)
{
    if (name && *name)
    {
        int system = g_Systems_14D414768->methods->Find(g_Systems_14D414768, name);
        if (system != 0xffff)
            return system;
        Error_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
    }
    return 0;
}

template<typename T>
static FORCEINLINE T* EffectList(T& list)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&list))));
}

static FORCEINLINE void AddDamageEffect(int type, float fraction, const char* tag, const char* name, float start, float end)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) Effect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    effect.start = start;
    effect.end = end;
    effect.system = FindSystem(name);
    effect.fraction = fraction;
    effect.type = type;
    Tag* owner = g_Group_14D415130->tree.nodes[index].tag;
    Effects& effects = owner->damage;
    if (effects.count > 0 && fraction >= effects.items[effects.count - 1].fraction)
        Error_1408DDB70("ModelFX_AddTagHealthDamageFX: adding an effect '%s' to tag '%s' with healthFrac %0.3f <= previous", name, tag, fraction);

    UtlVec34_AddToTail_70A2A0(EffectList(effects), &effect);
    *g_Dirty_14D415058 = true;
    ModelFxGroup_Bind_1406EBA20();
}
}

// @decomp va=0x1406ec590 symbol=AddTagDamageEffect_1406EC590 status=cleaned name=ModelFX_AddTagHealthDamageFX subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagDamageEffect_1406EC590(int type, float fraction, const char* tag, const char* name)
{
    AddDamageEffect(type, fraction, tag, name, -1, -1);
}

// @decomp va=0x1406ec380 symbol=AddTagDamageEffect_1406EC380 status=cleaned name=ModelFX_AddTagHealthDamageFX subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagDamageEffect_1406EC380(int type, float fraction, const char* tag, const char* name, float start, float end)
{
    AddDamageEffect(type, fraction, tag, name, start, end);
}

// @decomp va=0x1406eb5e0 symbol=AddTagHealthEffect_1406EB5E0 status=cleaned name=ModelFX_AddTagHealthFX subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagHealthEffect_1406EB5E0(float fraction, const char* tag, const char* name, bool loop)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) HealthEffect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    effect.secondary[0] = 0;
    effect.tertiary[0] = 0;
    effect.system = FindSystem(name);
    effect.fraction = fraction;
    effect.loop = loop;
    Tag* owner = g_Group_14D415130->tree.nodes[index].tag;
    HealthEffects& effects = owner->health;
    if (effects.count > 0 && fraction >= effects.items[effects.count - 1].fraction)
        Error_1408DDB70("ModelFX_AddTagHealthFX: adding an effect '%s' to tag '%s' with healthFrac %0.3f <= previous", name, tag, fraction);

    UtlVec6C_AddToTail_70A130(EffectList(effects), &effect);
    *g_Dirty_14D415058 = true;
    g_Group_14D415130->dirty = true;
}
} // namespace src_m9

// --- Merged from zqsl_tagsound.cpp ---
namespace src_m10 {
namespace
{
struct HealthEffect
{
    float fraction;
    int system;
    char name[32], secondary[32], tertiary[32];
    bool loop;
};
struct HealthEffects
{
    HealthEffect* items;
    s64 capacity, grow;
    int count;
};
struct Tag
{
    byte pad[0x28];
    HealthEffects health;
};
struct Node
{
    int left, right, parent, color;
    const char* name;
    Tag* tag;
};
struct Tree
{
    bool (*less)(const char* const*, const char* const*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
struct Group { byte reserved; bool dirty; byte pad[6]; Tree tree; };
struct Systems
{
    struct Methods
    {
        void* pad[8];
        void (*Precache)(Systems*, int, const char*, int, void*);
        int (*Find)(Systems*, const char*);
    }* methods;
};

extern "C"
{
    extern Group* g_Group_14D415130;
    extern Systems* g_Systems_14D414768;
    extern bool* g_Dirty_14D415058;
    void Error_1408DDB70(const char*, ...);
    Node* TreeLinks_140711EC0_W8(Tree*, int);
    int AddTag_1406EB2B0(const char*);
    char* CopyName_1411BD6D0(char*, const char*, size_t);
    int UtlVec6C_AddToTail_70A130(HealthEffects*, const HealthEffect*);
}

static FORCEINLINE int FindTag(Group* group, const char* name)
{
    if (name)
    {
        Tree& tree = group->tree;
        int i = tree.root;
        const char* key = name;
        while (i != -1)
        {
            if (tree.less(&key, &tree.nodes[i].name))
                i = TreeLinks_140711EC0_W8(&tree, i)->left;
            else if (tree.less(&tree.nodes[i].name, &key))
                i = TreeLinks_140711EC0_W8(&tree, i)->right;
            else
                break;
        }
        i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i));
        if (i != -1)
            return i;
    }
    return AddTag_1406EB2B0(name);
}

static FORCEINLINE int FindSystem(const char* name)
{
    if (name && *name)
    {
        int system = g_Systems_14D414768->methods->Find(g_Systems_14D414768, name);
        if (system != 0xffff)
            return system;
        Error_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
    }
    return 0;
}

template<typename T>
static FORCEINLINE T* EffectList(T& list)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&list))));
}

}

// @decomp va=0x1406eb7e0 symbol=AddTagHealthEffect_1406EB7E0 status=cleaned name=ModelFX_AddTagHealthFXAndSound subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagHealthEffect_1406EB7E0(float fraction, const char* tag, const char* name, bool loop, const char* start, const char* stop)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) HealthEffect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    CopyName_1411BD6D0(effect.secondary, start, sizeof(effect.secondary));
    effect.secondary[31] = 0;
    CopyName_1411BD6D0(effect.tertiary, stop, sizeof(effect.tertiary));
    effect.tertiary[31] = 0;
    effect.system = FindSystem(name);
    effect.fraction = fraction;
    effect.loop = loop;
    Tag* owner = g_Group_14D415130->tree.nodes[index].tag;
    HealthEffects& effects = owner->health;
    if (effects.count > 0 && fraction >= effects.items[effects.count - 1].fraction)
        Error_1408DDB70("ModelFX_AddTagHealthFXAndSound: adding an effect '%s' to tag '%s' with healthFrac %0.3f <= previous", name, tag, fraction);

    UtlVec6C_AddToTail_70A130(EffectList(effects), &effect);
    *g_Dirty_14D415058 = true;
    g_Group_14D415130->dirty = true;
}
} // namespace src_m10

// --- Merged from zqsl_visitnode.cpp ---
namespace src_m11 {
namespace
{
struct Vec { float x, y, z; };
struct Node
{
    Vec min;
    unsigned children : 8, firstChild : 22;
    Vec max;
    unsigned count : 8, first : 22;
};
struct Tree { Node* nodes; unsigned* counts; };
struct Span { unsigned first, count; };
struct Result { Span spans[32768]; unsigned count; };
// The count array begins at the end of the first span buffer.
struct Counts { unsigned count; Span pad[32768]; };
extern "C" Counts g_Counts_1685F4A90[];
struct Variable { byte pad[0x6c]; int flags; };
struct Overlay
{
    struct Methods
    {
        byte pad[16];
        void (*Box)(Overlay*, Vec*, Vec*, Vec*, int, int, int, int, bool, float);
        byte gap[0xc0 - 24];
        void (*Text)(Overlay*, const Vec&, int, float, int, int, int, int, const char*, ...);
    } *methods;
};
extern "C" Tree* g_Tree_1685B4A80;
extern "C" void* g_Frustum_1685B4A88;
extern "C" Result g_Visible_1685B4A90[];
extern "C" Variable* g_Debug_142330728;
extern "C" Vec g_Origin_167215060;
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" __declspec(noalias) int Cull_140919600(void*, Node*, unsigned*);
}

// @decomp va=0x140919c60 symbol=VisitNode_140919C60 status=cleaned name=VisitVisibilityNode subsys=client_entities
extern "C" DECOMP_NOINLINE bool VisitNode_140919C60(int view, unsigned index, unsigned mask)
{
    Node& node = g_Tree_1685B4A80->nodes[index];
    int result = Cull_140919600(g_Frustum_1685B4A88, &node, &mask);
    if (!result)
        return false;
    unsigned children = node.children;
    unsigned count = node.count;
    if (result == 1)
    {
        unsigned first = node.firstChild;
        for (unsigned i = 0; i < children; ++i)
            VisitNode_140919C60(view, first + i, mask);
    }
    else if (children)
        count = g_Tree_1685B4A80->counts[index];
    if (count)
    {
        if (g_Debug_142330728->flags & 1)
        {
            g_Overlay_14D4ECC50->methods->Box(g_Overlay_14D4ECC50, &g_Origin_167215060, &node.min, &node.max, 0, 255, 0, 0, true, 0);
            float minX = node.min.x;
            float x = (minX + static_cast<volatile float&>(node.max.x));
            float y = (node.min.y + node.max.y);
            float z = (node.min.z + node.max.z);
            auto* methods = g_Overlay_14D4ECC50->methods;
            methods->Text(g_Overlay_14D4ECC50, Vec{x * 0.5f, y * 0.5f, z * 0.5f}, 0, 0.0f, 0, 255, 0, 255, "b%u", index);
        }
        Result& out = g_Visible_1685B4A90[view];
        Span& span = out.spans[g_Counts_1685F4A90[view].count];
        span.first = node.first;
        span.count = count;
        ++g_Counts_1685F4A90[view].count;
    }
    return true;
}
} // namespace src_m11

// --- Merged from zqsp_aspect.cpp ---
namespace src_m12 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Entity
{
    byte pad[0xb43];
    bool stretch;
};
struct Entry
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry Entries_141F33F58[];
struct Handle
{
    u32 value;
    FORCEINLINE Entity* Get() const
    {
        if (value == 0xffffffff)
            return nullptr;
        Entry& entry = Entries_141F33F58[value & 0xffff];
        if (entry.serial == (value >> 16))
            return entry.entity;
        return nullptr;
    }
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte padding[0x2fc - 8];
    Handle target;
    int reserved;
    int height, width;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
}

// @decomp va=0x14074faa0 symbol=FitImage_14074FAA0 status=cleaned name=FitImage subsys=client_entities
extern "C" DECOMP_NOINLINE void FitImage_14074FAA0(Panel* __restrict self, int imageWidth, int imageHeight)
{
    // Each dimension query writes a separate pair of measurements.
    struct Scratch { int a, b, c, d; } m;
    int w, h;
    auto target = self->target;
    if (target.Get() && target.Get()->stretch)
    {
        self->width = self->Width(w, m.a);
        self->height = self->Height(m.b, h);
        return;
    }

    float panelAspect = float(self->Width(w, m.b)) / float(self->Height(m.c, h));
    float imageAspect = float(imageWidth) / float(imageHeight);
    if (imageAspect > panelAspect)
    {
        self->width = self->Width(m.a, m.d);
        self->height = int(float(self->Width(w, h)) / imageAspect);
    }
    else if (panelAspect > imageAspect)
    {
        self->width = int(float(self->Height(m.d, m.a)) * imageAspect);
        self->height = self->Height(h, w);
    }
    else
    {
        self->width = self->Width(m.a, m.d);
        self->height = self->Height(h, w);
    }
}
} // namespace src_m12

// --- Merged from zqsp_batchbits.cpp ---
namespace src_m13 {
namespace
{
struct Range { u32 start, count; };
struct Bucket
{
    Range ranges[32768];
    u32 count;
};
struct View
{
    byte pad[0x180cc];
    u32 words;
    byte data[16];
    FORCEINLINE u64* Bits() { return reinterpret_cast<u64*>(this + 1); }
};
struct Scene
{
    byte pad[0x1d4];
    u32 flags;
    byte gap[0x210 - 0x1d8];
    View* view;
};
struct Queue { int value; byte pad[124]; };
extern "C"
{
extern Bucket Buckets_168CB4B20[28];
extern byte QueueIndex_14D4D975D;
extern Queue Queues_167EE1E2C[];
extern u32 Job_1693B4C4C;
extern void* Input_168CB4B10;
extern void* Output_168CB4B18;
extern View* View_1693B4B90;
extern u32* Indices_1693B4C20;
int Submit_14045D0B0(byte, int, void*, void*, u64, bool, int);
void Wait_14045BF20(int, void*, u64);
void* Clear_14119FFD0(void*, int, size_t);
void Update_140914D80(View*);
void Complete_140914AB0(View*);
void Finish_140912280(Scene*);
}
}

// @decomp va=0x140919a50 symbol=BatchBits_140919A50 status=cleaned name=CollectBatchBits subsys=client_entities
extern "C" DECOMP_NOINLINE void BatchBits_140919A50(Scene* self, void* input, void* output)
{
    for (int i = 0; i < 28; ++i)
        Buckets_168CB4B20[i].count = 0;
    View* view = self->view;
    Input_168CB4B10 = input;
    Output_168CB4B18 = output;
    View_1693B4B90 = view;
    byte queue = QueueIndex_14D4D975D;
    int handle = Submit_14045D0B0(queue, 0, nullptr, nullptr, Job_1693B4C4C, false, Queues_167EE1E2C[queue].value);
    Wait_14045BF20(handle, nullptr, ~0ull);
    u64* bits = view->Bits();
    Clear_14119FFD0(bits, 0, sizeof(u64) * view->words);
    const u32* indices = Indices_1693B4C20;
    Bucket* bucket = Buckets_168CB4B20;
    for (s64 remaining = 28; remaining; --remaining, ++bucket)
    {
        if (!bucket->count)
            continue;
        Range* range = bucket->ranges;
        u64 count = bucket->count;
        do
        {
            u32 k = range->start;
            u32 end;
            _addcarry_u32(0, range->count, k, &end);
            do
            {
                u32 index = indices[k++];
                bits[index >> 6] |= 1ull << (index & 63);
            } while (k != end);
            ++range;
        } while (--count);
    }
    if ((self->flags & 0xc0) != 0xc0)
    {
        Update_140914D80(view);
        Complete_140914AB0(view);
    }
    if (!(self->flags & 0x900))
        Finish_140912280(self);
}
} // namespace src_m13

// --- Merged from zqsp_batchitems.cpp ---
namespace src_m14 {
namespace
{
struct Settings
{
    byte data[24];
    u32 flags;
    u32 extra;
};
struct Record { byte data[24]; };
struct Entry { byte data[16]; };
struct Batch
{
    byte pad[16];
    long recordCount;
    byte gap[12];
    long entryCount;
    void* context;
    Settings* settings;
    void* items[8192];
    Record records[8192];
    u16 recordStart[8192];
    u16 recordSize[8192];
    u32 modeStart, modeCount;
    u32 flagStart, flagCount;
    Entry entries[8192];
    u16 entryStart[8192];
    u16 entrySize[8192];
};
extern "C" void Collect_140735D40(void*, Settings*, void*, int, Record**, Record*, Entry**, Entry*);

template<class T>
static FORCEINLINE u32 Append(T* data, T* end, T* dest, long* total, u16& size)
{
    u32 start = 0;
    u32 n = static_cast<u32>(end - data);
    if (n)
    {
        start = _InterlockedExchangeAdd(total, n);
        if (start + n > 8192)
            n = 0;
        memcpy(dest + start, data, n * sizeof(T));
    }
    size = static_cast<u16>(n);
    return start;
}
}

// @decomp va=0x14075f820 symbol=BatchItems_14075F820 status=cleaned name=BatchItems subsys=client_entities
extern "C" DECOMP_NOINLINE void BatchItems_14075F820(Batch* batch, u64 index, u64 count)
{
    u32 i = static_cast<u32>(index);
    _ReadWriteBarrier();
    u32 begin = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u32>(index)));
    Settings settings;
    auto* source = reinterpret_cast<const float*>(batch->settings);
    auto* dest = reinterpret_cast<float*>(&settings);
    __m128 upper = _mm_loadu_ps(source + 4);
    __m128 lower = _mm_loadu_ps(source);
    _mm_storeu_ps(dest + 4, upper);
    _mm_storeu_ps(dest, lower);
    u32 flags = settings.flags;
    u32 special = flags | 0x1000;
    do
    {
        Record records[8192];
        Entry entries[8192];
        Record* record = records;
        Entry* entry = entries;
        int mode = i >= batch->modeStart && i < batch->modeStart + batch->modeCount ? 2 : 1;
        settings.flags = i >= batch->flagStart && i < batch->flagStart + batch->flagCount ? special : flags;
        Collect_140735D40(batch->items[i], &settings, batch->context, mode,
                          &record, records + 8192, &entry, entries + 8192);
        u32 start = Append(records, record, batch->records, &batch->recordCount, batch->recordSize[i]);
        batch->entryStart[i] = static_cast<u16>(Append(entries, entry, batch->entries, &batch->entryCount, batch->entrySize[i]));
        _WriteBarrier();
        batch->recordStart[i] = static_cast<u16>(start);
        ++i;
    } while (i - begin != count);
    batch->settings->flags = flags;
}
} // namespace src_m14

// --- Merged from zqsp_boardkeys.cpp ---
namespace src_m15 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" Object* Client_14D415040;

struct Entry
{
    bool valid;
    byte rest[0xd7];
};
struct Board
{
    byte pad[0x318];
    int height, width, gap;
    byte data[0x350 - 0x324];
    s64 hover;
    byte extra[8];
    bool active;
    byte reserved[11];
    char name[0x60];
    byte slot;
    byte more[0x25];
    bool local;
    byte unknown[13];
    u64 user;
    byte unused[8];
    byte mode;
    char profile[0x17];
    int offset;
    byte space[12];
    Entry down, up, right, left;
    int scroll, step;
    bool overflow;

    FORCEINLINE int RowSize() { return gap + height; }
};
extern "C" void BaseKey_1404C72B0(Board*, int);
extern "C" int Height_1404C8D40(Board*);
extern "C" void Focus_1409362A0(Board*, Entry*);
extern "C" void Notify_14078E990(byte, u64);

static DECOMP_NOINLINE int Normalize_1402298B0(int code)
{
    if (code >= 0x73 && code <= 0xF2)
        return ((code - 0x73) % 32) + 0x73;
    if (code >= 0xF3 && code <= 0x102)
        return ((code - 0xF3) % 4) + 0xF3;
    if (code >= 0x103 && code <= 0x132)
        return ((code - 0x103) % 12) + 0x103;
    return code;
}
}

// @decomp va=0x1409365b0 symbol=BoardKey_1409365B0 status=cleaned name=BoardKey subsys=client_entities
extern "C" DECOMP_NOINLINE void BoardKey_1409365B0(Board* self, int key)
{
    if (!self->active)
        return BaseKey_1404C72B0(self, key);
    switch (Normalize_1402298B0(key))
    {
    case 88: case 243: case 262: case 268:
        if (self->up.valid)
        {
            int row = self->offset / self->RowSize();
            Focus_1409362A0(self, &self->up);
            if (self->scroll && self->active && row <= 1)
            {
                self->offset += self->RowSize();
                self->scroll -= self->step;
                if (self->scroll < 0)
                    self->scroll = 0;
            }
        }
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 90: case 245: case 261: case 267:
        if (self->down.valid)
        {
            int size = self->RowSize();
            int rows = Height_1404C8D40(self) / size;
            bool scroll = self->overflow && self->active && self->offset / size + 2 >= rows;
            Focus_1409362A0(self, &self->down);
            if (scroll)
            {
                if (self->active)
                    self->offset -= self->RowSize();
                self->scroll += self->step;
            }
        }
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 89: case 246: case 260: case 266:
        if (self->left.valid)
            Focus_1409362A0(self, &self->left);
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 91: case 244: case 259: case 265:
        if (self->right.valid)
            Focus_1409362A0(self, &self->right);
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 115:
        Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Accept");
        Call<0x5e8, void>(Client_14D415040, self->user);
        Notify_14078E990(self->slot, self->user);
        break;
    case 117:
        Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Accept");
        if (self->local)
            Call<0xc00, void>(Client_14D415040);
        else
            Call<0xc20, void>(Client_14D415040, self->user);
        break;
    case 120:
        if (!self->local && self->profile[0])
        {
            Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Accept");
            Call<0xc08, void>(Client_14D415040, self->user, self->name, self->profile, nullptr, self->mode);
        }
        else
            Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Deny");
        break;
    default:
        return BaseKey_1404C72B0(self, key);
    }
    self->hover = -1;
}
} // namespace src_m15

// --- Merged from zqsp_caption.cpp ---
namespace src_m16 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[47];
        void (*SetParent)(Panel*, void*);
    }* methods;
    byte base[0x90];
    int flags;
    byte gap[0x280 - 0x9c];
};
struct HudCloseCaptionMPPositioningProxy
{
    struct Methods { void* head; }* methods;
    bool registered;
    int flags;
    int handle;
    const char* name;
    u16 index;
    void* inputs[3];
    int count;
    void* metadata;
    Panel panel;
};
struct UI
{
    struct Methods
    {
        void* pad[9];
        Panel* (*GetRoot)(UI*);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[30];
        void (*SetVisible)(Manager*, void*, bool);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Manager* Manager_14D40B358;
extern "C" UI UI_141F29880;
extern "C" void PanelInit_1404C1920(Panel*, void*, const char*);
extern "C" void Enable_1404CDFD0(Panel*, bool);
extern "C" HudCloseCaptionMPPositioningProxy::Methods Base_1413FEDD0;
extern "C" Panel::Methods Panel_1413F92B8;
static_assert(sizeof(HudCloseCaptionMPPositioningProxy)==0x2d0, "caption panel size");
extern "C" HudCloseCaptionMPPositioningProxy::Methods Methods_1413EED00;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* CaptionName_1406F5670();
static bool g_MessagesRegistered_1696DDA82;
static bool g_AnimationsRegistered_1696DDA81;
static bool g_VariablesRegistered_1696DDA65;
}

// @decomp va=0x1406f5680 symbol=ConstructHudCloseCaptionMPPositioningProxy_1406F5680 status=cleaned name=HudCloseCaptionMPPositioningProxy_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE HudCloseCaptionMPPositioningProxy* ConstructHudCloseCaptionMPPositioningProxy_1406F5680()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<HudCloseCaptionMPPositioningProxy*>(Memory_14D40B538->Alloc(sizeof(HudCloseCaptionMPPositioningProxy)));
    Clear_14119FFD0(self, 0, sizeof(*self));
    if (self)
    {
        auto* obj = reinterpret_cast<decltype(self)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->methods = &Base_1413FEDD0;
        self->inputs[0] = nullptr;
        self->inputs[1] = nullptr;
        self->inputs[2] = nullptr;
        self->count = 0;
        obj->metadata = nullptr;
        obj->registered = false;
        obj->flags = 0;
        obj->name = "HudCloseCaptionMPPositioningProxy";
        obj->handle = -1;
        obj->index = 0;
        PanelInit_1404C1920(&obj->panel, nullptr, "HudCloseCaptionMPPositioningProxy");
        self->methods = &Methods_1413EED00;
        self->panel.methods = &Panel_1413F92B8;

        if (!g_MessagesRegistered_1696DDA82)
        {
            g_MessagesRegistered_1696DDA82 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "HudCloseCaptionMPPositioningProxy");
            entry->className = CaptionName_1406F5670;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }

        if (!g_AnimationsRegistered_1696DDA81)
        {
            g_AnimationsRegistered_1696DDA81 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "HudCloseCaptionMPPositioningProxy");
            entry->className = CaptionName_1406F5670;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }

        if (!g_VariablesRegistered_1696DDA65)
        {
            g_VariablesRegistered_1696DDA65 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "HudCloseCaptionMPPositioningProxy");
            entry->className = CaptionName_1406F5670;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }

        auto* root = UI_141F29880.methods->GetRoot(&UI_141F29880);
        auto* handlers = self->panel.methods;
        if (root)
            handlers->SetParent(&self->panel, root->methods->Handle(root));
        else
            handlers->SetParent(&self->panel, nullptr);
        Enable_1404CDFD0(&self->panel, true);
        self->panel.flags &= ~12;
        auto* manager = Manager_14D40B358;
        manager->methods->SetVisible(manager, self->panel.methods->Handle(&self->panel), false);
        return self;
    }
    return nullptr;
}
} // namespace src_m16

// --- Merged from zqsp_copybits.cpp ---
namespace src_m17 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Range { u32 start, count; };
struct Bucket
{
    Range ranges[32768];
    u32 count;
};
struct View
{
    byte pad[0x180cc];
    u32 words;
    byte data[8];
    bool copied;
    byte gap[7];
    FORCEINLINE u64* Bits() { return reinterpret_cast<u64*>(this + 1); }
};
struct Scene
{
    byte pad[0x1d4];
    u32 flags;
    byte gap[0x210 - 0x1d8];
    View* view;
};
struct Input
{
    byte pad[16];
    u32* indices;
};
extern "C"
{
extern Bucket Buckets_1685B4A90[28];
extern Object* System_14D415040;
extern Input* Input_1685B4A80;
extern void* Output_1685B4A88;
extern View* View_168CB4B00;
extern u32 BitCount_1693B4C4C;
void Collect_140919C60(int, int, int);
void* Copy_14119E100(void*, const void*, size_t);
void* Clear_14119FFD0(void*, int, size_t);
void Update_140914D80(View*);
void Complete_140914AB0(View*);
void Finish_140912280(Scene*);
}
}

// @decomp va=0x140919e80 symbol=CopyBits_140919E80 status=cleaned name=CopyBatchBits subsys=client_entities
extern "C" DECOMP_NOINLINE void CopyBits_140919E80(int id, Scene* self, Input* input, const u64* source, void* output)
{
    for (int i = 0; i < 28; ++i)
        Buckets_1685B4A90[i].count = 0;
    View* view = self->view;
    Input_1685B4A80 = input;
    Output_1685B4A88 = output;
    View_168CB4B00 = view;
    int index = Call<0x48, int>(System_14D415040);
    Collect_140919C60(id, Call<0x58, int>(System_14D415040, index), 0x1ff);
    u64* bits = view->Bits();
    u32 countToClear = static_cast<volatile u32&>(view->words);
    u32 size = BitCount_1693B4C4C;
    u32 rounded;
    _addcarry_u32(0, size, 63, &rounded);
    u32 words = rounded >> 6;
    view->copied = true;
    Clear_14119FFD0(bits, 0, sizeof(u64) * countToClear);
    Copy_14119E100(view->Bits() + view->words, source, sizeof(u64) * words);
    u32 last = _mm_cvtsi128_si32(_mm_cvtsi32_si128(words - 1));
    if (size & 63)
        view->Bits()[last + _mm_cvtsi128_si32(_mm_cvtsi32_si128(view->words))] &= ~(~0ull << (size & 63));
    Bucket* bucket = Buckets_1685B4A90;
    for (s64 remaining = 28; remaining; --remaining, ++bucket)
    {
        if (!bucket->count)
            continue;
        Range* range = bucket->ranges;
        u64 count = bucket->count;
        do
        {
            u32 k = range->start;
            u32 end;
            _addcarry_u32(0, range->count, k, &end);
            do
            {
                u32 index = input->indices[k++];
                bits[index >> 6] |= 1ull << (index & 63);
            } while (k != end);
            ++range;
        } while (--count);
    }
    if ((self->flags & 0xc0) != 0xc0)
    {
        Update_140914D80(view);
        Complete_140914AB0(view);
    }
    if (!(self->flags & 0x900))
        Finish_140912280(self);
}
} // namespace src_m17

// --- Merged from zqsp_footer.cpp ---
namespace src_m18 {
namespace
{
struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32(u8 r, u8 g, u8 b, u8 a)
    {
        _color[0] = r; _color[1] = g; _color[2] = b; _color[3] = a;
    }
    Color32& operator=(const Color32& o)
    {
        *reinterpret_cast<u32*>(_color) = *reinterpret_cast<const u32*>(o._color);
        return *this;
    }
};

struct Button
{
    struct Methods
    {
        void* pad[38];
        void (*Show)(Button*, bool);
    }* methods;
    byte base[0x98 - 8];
    int flags;
    byte gap[0x101 - 0x9c];
    bool active;
    byte pad[0x46b - 0x102];
    byte state[12];
    int ids[3];
};
struct Section
{
    void* data;
    u64 fields[25];
    int count;
};
struct CBaseModFooterPanel
{
    struct Methods { void* slot; }* methods;
    byte base[0x68-8];
    void* handle;
    byte padding[0x714 - 0x70];
    int index;
    Section sections[3];
    Button* buttons[6];
    void* data;
    int count;
    int capacity;
    u64 growth;
    void* items;
    void* current;
    Color32 colors[2];
    bool hidden;
    int selected[2];
};
// Reuse the unused third argument home slot for the color temporaries.
union Caption { const char* name; Color32 color; };
struct Text
{
    void* methods;
    byte prefix;
    char text[0x10f];
};
struct Manager
{
    struct Methods
    {
        void* pad[82];
        void (*Enable)(Manager*, void*, bool);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
static_assert(sizeof(Button)==0x488 && sizeof(Text)==0x118 && offsetof(CBaseModFooterPanel, buttons)==0x9a0, "footer layout");
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" Manager* Manager_14D40B358;
extern "C" Button::Methods ButtonMethods_1414825C8;
extern "C" const char* ButtonName_14093DC00();
extern "C" void* ConstructCBaseModFrame_140927140(CBaseModFooterPanel*, void*, const char*, bool, bool);
extern "C" void Enable_1404CDFD0(CBaseModFooterPanel*, bool);
extern "C" void SetTitle_140927810(CBaseModFooterPanel*, const char*, bool);
extern "C" Text* StudioLog_CtorFormat(Text*, const char*, ...);
extern "C" void* Button_Init_140496FF0(Button*, CBaseModFooterPanel*, const char*, const char*, void*, const char*);
static bool ButtonMessages_1696E97DD;
static bool ButtonAnimations_1696E98CB;
static bool ButtonVariables_1696E9AF3;
extern "C" CBaseModFooterPanel::Methods Methods_141488B30;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* FooterName_140926E00();
static bool g_MessagesRegistered_1696E9B77;
static bool g_AnimationsRegistered_1696E9B0B;
static bool g_VariablesRegistered_1696E9B83;
}

// @decomp va=0x14093df50 symbol=ConstructCBaseModFooterPanel_14093DF50 status=cleaned name=CBaseModFooterPanel_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CBaseModFooterPanel* ConstructCBaseModFooterPanel_14093DF50(CBaseModFooterPanel* self, void* parent, Caption name)
{
    ConstructCBaseModFrame_140927140(self, parent, "FooterPanel", false, false);
    self->methods = &Methods_141488B30;

    if (!g_MessagesRegistered_1696E9B77)
    {
        g_MessagesRegistered_1696E9B77 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModFooterPanel");
        entry->className = FooterName_140926E00;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModFrame");
    }

    if (!g_AnimationsRegistered_1696E9B0B)
    {
        g_AnimationsRegistered_1696E9B0B = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFooterPanel");
        entry->className = FooterName_140926E00;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFrame");
    }

    if (!g_VariablesRegistered_1696E9B83)
    {
        g_VariablesRegistered_1696E9B83 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseModFooterPanel");
        entry->className = FooterName_140926E00;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseModFrame");
    }

    // The initialization walks each section with two cursors. The
    // identity conversion retains the second cursor relative to the first.
    Section* section = self->sections;
    byte* cursor = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(section)))) + 0x30;
    for (int i = 0; i < 3; ++i)
    {
        u64* field = reinterpret_cast<u64*>(cursor);
        section->data = nullptr;
        ++section;
        field[-5] = 0;
        field[-4] = 0;
        field[-3] = 0;
        field[-2] = 0;
        field[-1] = 0;
        field[0] = 0;
        field[1] = 0;
        field[2] = 0;
        field[3] = 0;
        field[4] = 0;
        field[5] = 0;
        field[6] = 0;
        field[7] = 0;
        field[8] = 0;
        field[9] = 0;
        field[10] = 0;
        field[11] = 0;
        field[12] = 0;
        field[13] = 0;
        field[14] = 0;
        field[15] = 0;
        field[16] = 0;
        field[17] = 0;
        field[18] = 0;
        field[19] = 0;
        *reinterpret_cast<int*>(cursor + 0xa0) = 0;
        cursor += sizeof(Section);
    }
    auto* manager = Manager_14D40B358;
    *reinterpret_cast<u32*>(&self->colors[0]) = 0;
    *reinterpret_cast<u32*>(&self->colors[1]) = 0;
    manager->methods->Enable(manager, self->handle, true);
    Enable_1404CDFD0(self, true);
    SetTitle_140927810(self, "", false);
    self->data = nullptr;
    self->count = 0;
    self->capacity = 16;
    self->growth = 16;
    self->items = nullptr;
    self->current = nullptr;
    name.color._color[0] = 255;
    name.color._color[1] = 255;
    name.color._color[2] = 255;
    name.color._color[3] = 255;
    self->colors[0] = name.color;
    name.color._color[0] = 255;
    name.color._color[1] = 255;
    name.color._color[2] = 255;
    name.color._color[3] = 255;
    self->colors[1] = name.color;

    self->index = 0;

    for (int i = 0; i < 6; ++i)
    {
        if (!Memory_14D40B538)
            Memory_14D40B538 = CreateAllocator_140462930();
        auto* item = static_cast<Button*>(Memory_14D40B538->Alloc(sizeof(Button)));
        if (item)
        {
            // Two format buffers share a stack block with a 16-byte prefix.
            struct LabelTexts { void* reserved[2]; Text values[2]; } labels;
            auto* label = StudioLog_CtorFormat(&labels.values[0], "Btn%d", i);
            auto* id = StudioLog_CtorFormat(&labels.values[1], "Btn%d", i);
            Button_Init_140496FF0(item, self, id->text, label->text, nullptr, nullptr);
            item->methods = &ButtonMethods_1414825C8;

            if (!ButtonMessages_1696E97DD)
            {
                ButtonMessages_1696E97DD = true;
                auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CFooterBitmapButton");
                entry->className = ButtonName_14093DC00;
                entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Button");
            }

            if (!ButtonAnimations_1696E98CB)
            {
                ButtonAnimations_1696E98CB = true;
                auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CFooterBitmapButton");
                entry->className = ButtonName_14093DC00;
                entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Button");
            }

            if (!ButtonVariables_1696E9AF3)
            {
                ButtonVariables_1696E9AF3 = true;
                auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CFooterBitmapButton");
                entry->className = ButtonName_14093DC00;
                entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Button");
            }

            *reinterpret_cast<__unaligned u64*>(item->state) = 0;
            *reinterpret_cast<__unaligned u32*>(item->state + 8) = 0;
            _ReadWriteBarrier();
            item->flags |= 8;
            item->ids[0] = -1;
            item->ids[1] = -1;
            item->ids[2] = -1;
        }
        else
            item = nullptr;
        self->buttons[i] = item;
        item->methods->Show(item, false);
        self->buttons[i]->active = true;
    }
    self->selected[0] = 0;
    self->selected[1] = 0;
    self->hidden = false;
    return self;
}
} // namespace src_m18

// --- Merged from zqsp_persistent.cpp ---
namespace src_m19 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
using namespace ScriptNumeric;
struct Context { byte pad[0x34]; int singlePlayer; };
struct ConVar { byte pad[0x6c]; int value; };
struct Globals { byte pad[0x3c]; int mode; };
extern "C"
{
    extern ConVar* Disallowed_142320238;
    extern Globals* Globals_14171F448;
    extern Object* Engine_14D415040;
    extern const Value Null_142348B20;
    Context* Current_140C44B60();
    void Warn_1408DDB70(const char*, ...);
    bool Read_141061510(VM*, int, u32, Value**);
    void Bool_141061CD0(VM*, bool);
    void Integer_141061C70(VM*, int);
    void Float_141061DA0(VM*, float);
    void Text_141061A50(VM*, const char*, int);
}
}

// @decomp va=0x1408cdf20 symbol=GetPersistentVar_1408CDF20 status=cleaned name=GetPersistentVar subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPersistentVar_1408CDF20(VM* vm, void* key, void*, int client)
{
    if (Disallowed_142320238->value && Globals_14171F448->mode == 3 && Current_140C44B60()->singlePlayer > 0)
    {
        Warn_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!Call<0xac8, bool>(Engine_14D415040, client))
    {
        Warn_1408DDB70("Persistent data not available.\n");
        return -1;
    }
    Value* slot = nullptr;
    const char* name = nullptr;
    if (Read_141061510(vm, 2, 0x8000010, &slot))
        name = slot->stringObject + 0x40;
    // Both UI and player GetPersistentVar bindings declare ".s" for variableName.
    // The VM must supply a string in slot 2. The reader reports a type error otherwise.
    if (!*name)
    {
        Warn_1408DDB70("Invalid persistent var name \"\".\n");
        return -1;
    }
    if (!Call<0xad0, bool>(Engine_14D415040, client, name, &key))
    {
        Warn_1408DDB70("Invalid persistent var name \"%s\".\n", name);
        return -1;
    }
    switch (Call<0xad8, int>(Engine_14D415040, client, key))
    {
    case 0:
        Bool_141061CD0(vm, Call<0xae0, bool>(Engine_14D415040, client, key));
        return 1;
    case 1:
        Integer_141061C70(vm, Call<0xae8, int>(Engine_14D415040, client, key));
        return 1;
    case 2:
        Float_141061DA0(vm, Call<0xaf0, float>(Engine_14D415040, client, key));
        return 1;
    case 3:
        Text_141061A50(vm, Call<0xaf8, const char*>(Engine_14D415040, client, key), -1);
        return 1;
    case 4:
    {
        const char* text = Call<0xb00, const char*>(Engine_14D415040, client, key);
        if (*text)
            Text_141061A50(vm, text, -1);
        else
        {
            u32 index = vm->top++;
            u64 ptr;
            _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &ptr);
            Value* output = reinterpret_cast<Value*>(ptr);
            if (Null_142348B20.type & 0x08000000)
                ++Null_142348B20.object->refs;
            ReplaceSlot(*output, Null_142348B20);
        }
        return 1;
    }
    case 5:
        Warn_1408DDB70("Specified var is a struct.");
    }
    return -1;
}

// @decomp va=0x1408ce230 symbol=GetPersistentVarAsInt_1408CE230 status=cleaned name=GetPersistentVarAsInt subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPersistentVarAsInt_1408CE230(VM* vm, Value* slot, int value, int client)
{
    if (Disallowed_142320238->value && Globals_14171F448->mode == 3 && Current_140C44B60()->singlePlayer > 0)
    {
        Warn_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!Call<0xac8, bool>(Engine_14D415040, client))
    {
        Warn_1408DDB70("Persistent data not available for client #%d.\n", client);
        return -1;
    }
    slot = nullptr;
    const char* name = nullptr;
    if (Read_141061510(vm, 2, 0x8000010, &slot))
        name = slot->stringObject + 0x40;
    // The ".s" binding requires a string in slot 2.
    if (!*name)
    {
        Warn_1408DDB70("Blank var name not allowed.\n");
        return -1;
    }
    void* key;
    if (!Call<0xad0, bool>(Engine_14D415040, client, name, &key))
    {
        Warn_1408DDB70("Invalid var name '%s'.\n", name);
        return -1;
    }
    if (!Call<0xb08, bool>(Engine_14D415040, client, key, &value))
    {
        Warn_1408DDB70("Invalid var to retrieve as int: '%s'\n", name);
        return -1;
    }
    Integer_141061C70(vm, value);
    return 1;
}
} // namespace src_m19

// --- Merged from zqsp_releasepanel.cpp ---
namespace src_m20 {
namespace
{
struct Field
{
    u8 type, pad;
    u16 offset;
    int reserved;
};
struct Range { u16 first, count; };
struct Definition
{
    byte pad[0x30];
    Range* root;
    Field* fields;
};
struct Instance
{
    Definition* definition;
    byte pad[0x58];
    byte values[1];
};
struct Panel
{
    u32 handle, pad;
    Instance* instance;
    byte gap[8];
    byte state;
    byte gap19[7];
    u32 group, reserved;
};
struct Group
{
    u32 handle;
    u16 references;
    byte tail[154];
};
struct Record
{
    Instance* instance;
    u32 offset;
    u16 count, index;
};
struct Array { u16 count, type; };
using StringVisitor = void (*)(void*);
using PanelVisitor = void (*)(Instance*, u32);
extern "C"
{
extern Panel Panels_1646E4680[];
extern Group Groups_1646FED00[];
extern byte GroupPool_164713300[], PanelPool_1647132E0[];
extern byte Strings_1647148A8[], Builtin_141721B90[];
extern byte Allocator_14171C180[];
extern void (*Free_14171C188)(void*, void*);
void RemovePanel_14071C580(u32);
void FreeSlot_140436450(void*, u32);
void ReleaseString_1407A1D70(void*, const char*);
void VisitStrings_14071C6D0(Record*, u16, StringVisitor);
void VisitPanels_14071C840(Record*, u16, PanelVisitor);
void ClearString_14071C390(void*);
void ClearPanel_14071C810(Instance*, u32);
}
template<class Visitor>
static FORCEINLINE void Visit(Instance* instance, u32 offset, void (*fn)(Record*, u16, Visitor), Visitor visitor)
{
    auto* array = reinterpret_cast<Array*>(instance->values + offset);
    Record record = {instance, offset + 4, array->count, 0};
    fn(&record, array->type, visitor);
}
}

// @decomp va=0x14071c970 symbol=ReleasePanel_14071C970 status=cleaned name=ReleasePanel subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleasePanel_14071C970(u32 index)
{
    RemovePanel_14071C580(index);
    Panel& panel = Panels_1646E4680[index];
    if (panel.group != ~0u)
    {
        Group& group = Groups_1646FED00[u8(panel.group)];
        if (!--group.references)
        {
            u32 handle = group.handle;
            u8 slot = u8(handle);
            auto* mask = reinterpret_cast<u64*>(reinterpret_cast<byte*>(Panels_1646E4680) + 0x2ec40);
            mask[slot >> 6] &= ~(1ull << (slot & 63));
            FreeSlot_140436450(GroupPool_164713300, handle);
        }
    }
    Instance* instance = panel.instance;
    Definition* def = instance->definition;
    Range* range = def->root;
    for (u32 i = 0; i < range->count; ++i)
    {
        Field& field = def->fields[range->first + i];
        if (field.type == 1 || field.type == 2 || field.type == 12 || field.type == 13)
        {
            const char* text = *reinterpret_cast<const char**>(instance->values + field.offset);
            if (reinterpret_cast<u64>(text) - reinterpret_cast<u64>(Builtin_141721B90) >= 26)
                ReleaseString_1407A1D70(Strings_1647148A8, text);
        }
        else if (field.type == 15)
            Visit(instance, field.offset, VisitStrings_14071C6D0, ClearString_14071C390);
    }
    def = instance->definition;
    range = def->root;
    for (u32 i = 0; i < range->count; ++i)
    {
        Field& field = def->fields[range->first + i];
        if (field.type == 11)
        {
            u32 handle = *reinterpret_cast<u32*>(instance->values + field.offset);
            u32 child = handle & 0xfff;
            if (handle < 0xfffffffe && Panels_1646E4680[child].instance)
                ReleasePanel_14071C970(child);
        }
        else if (field.type == 15)
            Visit(instance, field.offset, VisitPanels_14071C840, ClearPanel_14071C810);
    }
    Free_14171C188(Allocator_14171C180, instance);
    panel.instance = nullptr;
    panel.state = 3;
    FreeSlot_140436450(PanelPool_1647132E0, panel.handle);
}
} // namespace src_m20

// --- Merged from zqsp_subs.cpp ---
namespace src_m21 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[47];
        void (*SetParent)(Panel*, void*);
        void* gap[41];
        void (*SetScheme)(Panel*, int);
    }* methods;
    byte base[0x90];
    int flags;
    byte gap[0x280 - 0x9c];
};
struct CHudSubtitles
{
    struct Methods { void* head; }* methods;
    bool registered;
    int flags;
    int handle;
    const char* name;
    u16 index;
    void* inputs[3];
    int count;
    void* metadata;
    Panel panel;
    byte pad[0x328 - 0x2d0];
    void* data;
    bool visible;
};
struct UI
{
    struct Methods
    {
        void* pad[9];
        Panel* (*GetRoot)(UI*);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[2];
        void (*SetPos)(Manager*, void*, int, int);
        void* unused[8];
        void (*SetSize)(Manager*, void*, int, int);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
extern "C" UI* UI_167F508D8;
extern "C" void PanelInit_14049E5B0(Panel*, void*, const char*);
extern "C" void Enable_1404CDFD0(Panel*, bool);
extern "C" CHudSubtitles::Methods Base_1413FEDD0;
extern "C" Panel::Methods Panel_1413F71D0;
static_assert(offsetof(CHudSubtitles, data)==0x328, "caption panel size");

union ParentOrSize { void* parent; int height; };
struct Surface
{
    struct Methods
    {
        void* pad[53];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
struct Schemes
{
    struct Methods
    {
        void* pad[5];
        int (*Find)(Schemes*, const char*);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
extern "C" Schemes* Schemes_14D40B3A8;

extern "C" CHudSubtitles::Methods Methods_1413FEAE8;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* SubtitlesName_1406FA560();
static bool g_MessagesRegistered_1696DE49C;
static bool g_AnimationsRegistered_1696DE101;
static bool g_VariablesRegistered_1696DDC32;
}

// @decomp va=0x1406fa5d0 symbol=ConstructCHudSubtitles_1406FA5D0 status=cleaned name=CHudSubtitles_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CHudSubtitles* ConstructCHudSubtitles_1406FA5D0(CHudSubtitles* self, ParentOrSize owner)
{
    self->methods = &Base_1413FEDD0;
    self->inputs[0] = nullptr;
    self->inputs[1] = nullptr;
    self->inputs[2] = nullptr;
    self->count = 0;
    self->metadata = nullptr;
    self->registered = false;
    self->flags = 0;
    self->name = "CHudSubtitles";
    self->handle = -1;
    self->index = 0;
    PanelInit_14049E5B0(&self->panel, nullptr, "HudSubtitles");
    self->methods = &Methods_1413FEAE8;
    self->panel.methods = &Panel_1413F71D0;

    if (!g_MessagesRegistered_1696DE49C)
    {
        g_MessagesRegistered_1696DE49C = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudSubtitles");
        entry->className = SubtitlesName_1406FA560;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
    }

    if (!g_AnimationsRegistered_1696DE101)
    {
        g_AnimationsRegistered_1696DE101 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudSubtitles");
        entry->className = SubtitlesName_1406FA560;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
    }

    if (!g_VariablesRegistered_1696DDC32)
    {
        g_VariablesRegistered_1696DDC32 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudSubtitles");
        entry->className = SubtitlesName_1406FA560;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
    }

    union { Manager* manager; Panel* root; };
    root = UI_167F508D8->methods->GetRoot(UI_167F508D8);
    union { Manager::Methods* methods; Panel::Methods* handlers; };
    handlers = self->panel.methods;
    if (root)
        handlers->SetParent(&self->panel, root->methods->Handle(root));
    else
        handlers->SetParent(&self->panel, nullptr);
    if (Schemes_14D40B3A8->methods->Find(Schemes_14D40B3A8, "basemodui_scheme"))
        self->panel.methods->SetScheme(&self->panel, Schemes_14D40B3A8->methods->Find(Schemes_14D40B3A8, "basemodui_scheme"));
    Enable_1404CDFD0(&self->panel, true);
    int width;
    int& height = owner.height;
    Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, width, height);
    manager = Manager_14D40B358;
    manager->methods->SetPos(manager, self->panel.methods->Handle(&self->panel), 0, 0);
    manager = Manager_14D40B358;
    methods = manager->methods;
    int h = height;
    int w = width;
    methods->SetSize(manager, self->panel.methods->Handle(&self->panel), w, h);
    self->data = nullptr;
    self->visible = false;
    return self;
}
} // namespace src_m21

// --- Merged from zqsp_tilegrid.cpp ---
namespace src_m22 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x780 - 0x138];
        int (*GetValue)(Panel*);
        void (*SetRange)(Panel*, int, int);
        byte pad790[0x798 - 0x790];
        void (*SetWindow)(Panel*, int);
    }* methods;
    byte pad[0x2d8 - 8];
    Panel** items;
    byte gap[0x10];
    int count;
    Panel* viewport;
    Panel* scroll;
    byte reserve[0x10];
    int spacing;
    byte other[8];
    int itemWidth, itemHeight, columns;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE int Height() { int w, h; GetSize(w, h); return h; }
    FORCEINLINE void Show(bool visible) { methods->SetVisible(this, visible); }
    FORCEINLINE int Value() { return methods->GetValue(this); }
    FORCEINLINE bool IsVisible(int index)
    {
        int height = viewport->Height();
        int row = index / columns;
        int extent = itemHeight;
        int top = row * extent + (row - 1) * spacing;
        // Keep the row height in a separate temporary across the scrollbar query.
        unsigned saved;
        _addcarry_u32(0, extent, 0, &saved);
        int value = scroll->Value();
        return top < value + height && int(saved) + top > value;
    }
};
}

// @decomp va=0x1409301a0 symbol=LayoutGrid_1409301A0 status=cleaned name=LayoutGrid subsys=client_entities
extern "C" DECOMP_NOINLINE void LayoutGrid_1409301A0(Panel* self)
{
    int count = self->count;
    int rows = (count - 1 + self->columns) / self->columns;
    int offset = self->scroll->Value();
    int total = (self->spacing + self->itemHeight) * rows;
    int window = self->viewport->Height() + self->spacing;
    self->scroll->methods->SetRange(self->scroll, 0, total);
    self->scroll->methods->SetWindow(self->scroll, window);
    self->scroll->Show(total > window);
    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < self->columns; ++col)
        {
            int index = self->columns * row + col;
            if (index >= count)
                continue;
            if (self->IsVisible(index))
            {
                self->items[index]->SetSize(self->itemWidth, self->itemHeight);
                self->items[index]->SetPos((self->itemWidth + self->spacing) * col,
                                           (self->itemHeight + self->spacing) * row - offset);
                self->items[index]->Show(true);
            }
            else
            {
                self->items[index]->SetSize(1, 1);
                self->items[index]->SetPos(-10, -10);
                self->items[index]->Show(false);
            }
        }
    }
}
} // namespace src_m22

// --- Merged from zqsp_visibility.cpp ---
namespace src_m23 {
namespace LeafVisibility
{
struct Config
{
    byte pad[0x6c];
    int enabled;
};
struct View
{
    u32 fields[4];
    byte flags, layer;
};
struct Collection
{
    void* storage;
    u64 used;
    u32 grow;
    bool external;
};
struct Visibility
{
    byte data[0x8014];
    u32 count;
    byte gap[8];
    void* head;
    byte more[0x8000];
    void* extra;
    void* context;
    u32 state;
    byte pad[4];
    View view;
    u32 budgets[3];
    Collection sets[3];
    u32 active;
    byte reserved[0x8014];
    u32 world, entities, leaves, first, last, size;
    bool valid;
    u64 bits[1];
};
static_assert(offsetof(Visibility, view) == 0x10040 && offsetof(Visibility, bits) == 0x180e0, "Visibility layout");
extern "C" Config* Settings_1422C0E98;
extern "C" u32 Count_16434FF50, Entities_1693B4C7C, Leaves_1693B4C80, Size_1693B4C4C, World_1693B4C74;
extern "C" void* (*Alloc_14C1DF350)(u32, byte);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
static FORCEINLINE u32 Capacity()
{
    u32 count = Count_16434FF50;
    if (Settings_1422C0E98->enabled)
        count = 128;
    return count;
}
static FORCEINLINE void InitSet(Collection& c)
{
    c.storage = nullptr;
    c.used = 0;
    c.grow = 4;
    c.external = false;
}
}
using namespace LeafVisibility;

// @decomp va=0x140914b70 symbol=AllocLeafVisibility_140914B70 status=cleaned name=sub_140914b70 subsys=client_entities
extern "C" DECOMP_NOINLINE Visibility* AllocLeafVisibility_140914B70(const View* view, bool extra)
{
    u32 entities = Entities_1693B4C7C >> 6;
    u32 leaves = Leaves_1693B4C80 >> 6;
    u32 first = Capacity();
    first += leaves;
    u32 last = first + ((Size_1693B4C4C + 63) >> 6);
    u32 more = Capacity();
    u32 words = last + more;

    auto* v = static_cast<Visibility*>(Alloc_14C1DF350(u32(offsetof(Visibility, bits)) + words * 8, 20));
    v->extra = extra ? Alloc_14C1DF350(0x40000, 21) : nullptr;

    u32 rounded = Size_1693B4C4C + 63;
    v->world = (World_1693B4C74 + 63) >> 6;
    v->entities = entities;
    v->leaves = leaves;
    v->first = first;
    v->last = last;
    v->size = rounded >> 6;
    v->count = 0;
    v->head = nullptr;
    v->context = nullptr;
    v->state = 0;

    v->view.fields[0] = view->fields[0];
    v->view.fields[1] = view->fields[1];
    v->view.fields[2] = view->fields[2];
    v->view.fields[3] = view->fields[3];
    v->view.flags = view->flags;
    v->view.layer = view->layer;
    v->budgets[0] = 0x3000;
    v->budgets[1] = 0x3000;
    v->budgets[2] = 0x3000;
    InitSet(v->sets[0]);
    InitSet(v->sets[1]);
    InitSet(v->sets[2]);
    v->active = 0;
    v->valid = false;
    Clear_14119FFD0(v->bits + v->first, 0, (size_t(rounded) >> 6) * sizeof(u64));
    return v;
}
} // namespace src_m23

namespace src_m23
{
struct Frame
{
    byte pad[0x1b0];
    View view;
    byte gap[0x1d4 - 0x1b0 - sizeof(View)];
    u32 flags;
    byte reserved[0x38];
    Visibility* visibility;
};
extern "C" void Complete_140914AB0(Visibility*);
extern "C" void FinishFrame_1405CC1E0(Frame*, int);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

// @decomp va=0x14075d0c0 symbol=CopyFrameVisibility_14075D0C0 status=cleaned name=CopyFrameVisibility subsys=client_copyLeaves
extern "C" DECOMP_NOINLINE void CopyFrameVisibility_14075D0C0(void*, Frame* frame, const u64* input)
{
    bool copyLeaves = (frame->flags & 64) == 0;
    bool extra = (frame->flags & 128) == 0;
    Visibility* vis = AllocLeafVisibility_140914B70(&frame->view, copyLeaves || extra);
    if (copyLeaves)
        Copy_14119E100(vis->bits, input, vis->leaves * sizeof(u64));
    else
        Clear_14119FFD0(vis->bits, 0, vis->leaves * sizeof(u64));
    Clear_14119FFD0(vis->bits + vis->leaves, 0, (vis->first - vis->leaves) * sizeof(u64));
    Copy_14119E100(vis->bits + vis->first, input + vis->leaves, ((Size_1693B4C4C + 63) >> 6) * sizeof(u64));
    if (copyLeaves || extra)
        Complete_140914AB0(vis);
    frame->visibility = vis;
    FinishFrame_1405CC1E0(frame, 0);
}
}
