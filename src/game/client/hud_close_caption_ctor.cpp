#include <new>
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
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

struct AnimatedProperty
{
    const char* key;
    const char* field;
    const char* type;
    const char* initial;
    bool proportional;
    void (*accessor)();
};
extern "C" void AddProperty_1404A8040(Animations*, AnimatedProperty*);

static FORCEINLINE void Register(bool& registered, const char* key, const char* field,
                                 const char* type, const char* initial, void (*accessor)())
{
    if (registered)
        return;
    registered = true;
    auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudCloseCaption");
    AnimatedProperty property;
    property.key = key;
    property.field = field;
    property.type = type;
    property.initial = initial;
    property.proportional = false;
    property.accessor = accessor;
    AddProperty_1404A8040(map, &property);
}

struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        void* reserved[47];
        void (*SetParent)(Panel*, void*);
    } const* methods;
};

struct ClientMode
{
    struct Methods
    {
        void* reserved[9];
        Panel* (*GetViewport)(ClientMode*);
    } const* methods;
};

struct Lookup
{
    void (*less)();
    void* data;
    s64 capacity, grow;
    int root, count;
    s64 freeList;
    void* elements;
};

struct CloseCaption
{
    void** methods;
    bool active;
    byte pad09[3];
    int hideBits;
    int index;
    int pad14;
    const char* name;
    short state;
    byte pad22[6];
    void* storage;
    s64 capacity, grow;
    int count;
    int pad44;
    void* owner;
    Panel panel;

    byte pad58[0xb8-0x58];
    void* vpanel;
    byte padC0[0xe8-0xc0];
    u32 panelFlags;
    byte padEC[0x2cc-0xec];
    int current;
    void* source;
    void* target;
    Lookup tokens;
    void* entries;
    s64 allocated, increment;
    int size;
    byte pad334[0x360-0x334];
    u64 bounds;
    float alpha;
    u32 scale, offset;
    int line;
    u16 fade;
    byte pad37A[0x3f0-0x37a];
    u16 stateFlags, language;
    Lookup files;
    u16 initialized;
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* reserved[260];
        void (*GetLanguage)(Engine*, char*, int);
    }* methods;
};
struct CaptionSlot
{
    int index;
    byte pad[20];
};
struct CaptionTable
{
    void (*alloc)();
    void (*free)();
    int first, last, stride, count;
    CaptionSlot* slots;
    int used;
};
struct alignas(16) CaptionPool
{
    s64 tag;
    const char* name;
    __m128i freeSlots;
    void* owner;
    CaptionTable* table;
    int size, stride, align, growth;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" void SetEnabled_1404CDFD0(Panel*, bool);
extern "C" void CompareTokens_140206820();
extern "C" void CompareFiles_1401B3420();
extern "C" void InitSymbols_14047FDC0();
extern "C" void* g_Symbols_14D40E7D0;
extern "C" const char* LookupSymbol_14033D690(void*, const u16*);
extern "C" int CompareStrings_140466D30(const char*, const char*);
extern "C" void SetSymbol_14047FE40(u16*, const char*);
extern "C" void Allocate_14043C220();
extern "C" void Free_14043C270();
extern "C" CaptionTable g_Table_1681A1030;
extern "C" CaptionSlot g_Slots_1681A1060[16];
extern "C" int g_PoolSize_1672403A0;
extern "C" int g_PoolStride_1672403A4;
extern "C" int g_PoolAlign_1672403A8;
extern "C" int g_PoolGrowth_1672403AC;
extern "C" CaptionPool g_Pool_167240370;
extern "C" bool g_Ready_167ED8491;
extern "C" void LoadCaptions_1406F9CC0(CloseCaption*, const char*, int);
extern "C" void ResetCaptions_1406F9F60(CloseCaption*);
extern "C" void Panel_Init_1404C1920(Panel*, void*, const char*);
extern "C" ClientMode g_Client_141F29880;
extern "C" void* g_HudMethods_1413FEDD0[];
extern "C" void* g_Methods_1413F6F38[];
extern "C" const Panel::Methods g_PanelMethods_1413FFF58;
extern "C" const char* ClassName_1406F4EB0();
extern "C" bool g_MessagesRegistered_1696DDA64;
extern "C" bool g_AnimationsRegistered_1696DDCF0;
extern "C" bool g_VariablesRegistered_1696DDCC5;
extern "C" void Access_BgAlpha_1406F4F30();
extern "C" bool g_BgAlpha_1696DDA50;
extern "C" void Access_GrowTime_1406F4F50();
extern "C" bool g_GrowTime_1696DDCDA;
extern "C" void Access_ItemHiddenTime_1406F4F70();
extern "C" bool g_ItemHiddenTime_1696DDA80;
extern "C" void Access_ItemFadeInTime_1406F4F90();
extern "C" bool g_ItemFadeInTime_1696DDCD8;
extern "C" void Access_ItemFadeOutTime_1406F4FB0();
extern "C" bool g_ItemFadeOutTime_1696DDC34;
extern "C" void Access_topoffset_1406F4FD0();
extern "C" bool g_topoffset_1696DDCD9;
extern "C" void Access_anchoredToTop_1406F4FF0();
extern "C" bool g_anchoredToTop_1696DDC48;
extern "C" void Access_xpos_sp_1406F5010();
extern "C" bool g_xpos_sp_1696DDC31;
extern "C" void Access_ypos_sp_1406F5030();
extern "C" bool g_ypos_sp_1696DE490;
extern "C" void Access_wide_sp_1406F5050();
extern "C" bool g_wide_sp_1696DDA53;
extern "C" void Access_tall_sp_1406F5070();
extern "C" bool g_tall_sp_1696DDC7C;
extern "C" void Access_xpos_mp_1406F5090();
extern "C" bool g_xpos_mp_1696DDC33;
extern "C" void Access_ypos_mp_1406F50B0();
extern "C" bool g_ypos_mp_1696DDA51;
extern "C" void Access_wide_mp_1406F50D0();
extern "C" bool g_wide_mp_1696DDC7D;
extern "C" void Access_tall_mp_1406F50F0();
extern "C" bool g_tall_mp_1696DDCC4;
}

// @decomp va=0x1406f5980 symbol=CHudCloseCaption_Init_1406F5980 status=cleaned name=CHudCloseCaption::CHudCloseCaption subsys=client_entities
extern "C" DECOMP_NOINLINE CloseCaption* CHudCloseCaption_Init_1406F5980(CloseCaption* selfInput, const char* elementName = nullptr)
{
    CloseCaption* self = PointerOps::ThroughSimd(selfInput);
    self->methods = g_HudMethods_1413FEDD0;
    self->storage = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->owner = nullptr;
    self->active = false;
    self->hideBits = 0;
    self->name = "CHudCloseCaption";
    memset(&self->index, 0xff, sizeof(self->index));
    self->state = 0;
    Panel_Init_1404C1920(&self->panel, nullptr, "HudCloseCaption");
    if (!g_MessagesRegistered_1696DDA64)
    {
        self->methods = g_Methods_1413F6F38;
        self->panel.methods = &g_PanelMethods_1413FFF58;
        g_MessagesRegistered_1696DDA64 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudCloseCaption");
        entry->className = ClassName_1406F4EB0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
    }
    else
    {
        self->methods = g_Methods_1413F6F38;
        self->panel.methods = &g_PanelMethods_1413FFF58;
    }

    if (!g_AnimationsRegistered_1696DDCF0)
    {
        g_AnimationsRegistered_1696DDCF0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudCloseCaption");
        entry->className = ClassName_1406F4EB0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
    }

    if (!g_VariablesRegistered_1696DDCC5)
    {
        g_VariablesRegistered_1696DDCC5 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudCloseCaption");
        entry->className = ClassName_1406F4EB0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
    }


    if (!g_BgAlpha_1696DDA50)
    {
        auto lessFn = PointerOps::ThroughSimd(CompareTokens_140206820);
        self->current = -1;
        self->source = nullptr;
        self->target = nullptr;
        _ReadWriteBarrier();
        self->tokens.less = lessFn;
        self->tokens.data = nullptr;
        self->tokens.capacity = 0;
        self->tokens.grow = 0;
        _ReadWriteBarrier();
        self->tokens.elements = self->tokens.data;
        self->tokens.root = -1;
        self->tokens.count = 0;
        self->tokens.freeList = -1;
        self->entries = nullptr;
        self->allocated = 0;
        self->increment = 0;
        self->size = 0;
        g_BgAlpha_1696DDA50 = true;
        auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudCloseCaption");
        AnimatedProperty property;
        property.key = "BgAlpha";
        property.field = "m_flBackgroundAlpha";
        property.type = "float";
        property.initial = "192";
        property.proportional = false;
        property.accessor = Access_BgAlpha_1406F4F30;
        AddProperty_1404A8040(map, &property);
    }
    else
    {
        auto lessFn = PointerOps::ThroughSimd(CompareTokens_140206820);
        self->current = -1;
        self->source = nullptr;
        self->target = nullptr;
        _ReadWriteBarrier();
        self->tokens.less = lessFn;
        self->tokens.data = nullptr;
        self->tokens.capacity = 0;
        self->tokens.grow = 0;
        _ReadWriteBarrier();
        self->tokens.elements = self->tokens.data;
        self->tokens.root = -1;
        self->tokens.count = 0;
        self->tokens.freeList = -1;
        self->entries = nullptr;
        self->allocated = 0;
        self->increment = 0;
        self->size = 0;
    }
    Register(g_GrowTime_1696DDCDA, "GrowTime", "m_flGrowTime", "float", "0.25", Access_GrowTime_1406F4F50);
    Register(g_ItemHiddenTime_1696DDA80, "ItemHiddenTime", "m_flItemHiddenTime", "float", "0.2", Access_ItemHiddenTime_1406F4F70);
    Register(g_ItemFadeInTime_1696DDCD8, "ItemFadeInTime", "m_flItemFadeInTime", "float", "0.15", Access_ItemFadeInTime_1406F4F90);
    Register(g_ItemFadeOutTime_1696DDC34, "ItemFadeOutTime", "m_flItemFadeOutTime", "float", "0.3", Access_ItemFadeOutTime_1406F4FB0);
    Register(g_topoffset_1696DDCD9, "topoffset", "m_nTopOffset", "int", "40", Access_topoffset_1406F4FD0);
    Register(g_anchoredToTop_1696DDC48, "anchoredToTop", "m_nAnchoredToTop", "int", "0", Access_anchoredToTop_1406F4FF0);
    Register(g_xpos_sp_1696DDC31, "xpos_sp", "xpos_sp", "float", "0.0", Access_xpos_sp_1406F5010);
    Register(g_ypos_sp_1696DE490, "ypos_sp", "ypos_sp", "float", "0.0", Access_ypos_sp_1406F5030);
    Register(g_wide_sp_1696DDA53, "wide_sp", "wide_sp", "float", "0.0", Access_wide_sp_1406F5050);
    Register(g_tall_sp_1696DDC7C, "tall_sp", "tall_sp", "float", "0.0", Access_tall_sp_1406F5070);
    Register(g_xpos_mp_1696DDC33, "xpos_mp", "xpos_mp", "float", "0.0", Access_xpos_mp_1406F5090);
    Register(g_ypos_mp_1696DDA51, "ypos_mp", "ypos_mp", "float", "0.0", Access_ypos_mp_1406F50B0);
    Register(g_wide_mp_1696DDC7D, "wide_mp", "wide_mp", "float", "0.0", Access_wide_mp_1406F50D0);
    Register(g_tall_mp_1696DDCC4, "tall_mp", "tall_mp", "float", "0.0", Access_tall_mp_1406F50F0);

    self->language = 0xffff;
    _ReadWriteBarrier();
    self->files.less = nullptr;
    self->files.data = nullptr;
    self->files.capacity = 0;
    self->files.grow = 0;
    _ReadWriteBarrier();
    self->files.elements = self->files.data;
    self->files.root = -1;
    self->files.count = 0;
    self->files.freeList = -1;
    _ReadWriteBarrier();
    if (!self->files.less)
    {
        _ReadWriteBarrier();
        self->files.less = CompareFiles_1401B3420;
    }

    auto* client = &g_Client_141F29880;
    _ReadWriteBarrier();
    auto* parent = client->methods->GetViewport(client);
    if (parent)
    {
        auto* p2 = PointerOps::ThroughSimd(parent);
        auto* p3 = PointerOps::ThroughCarry(parent);
        self->panel.methods->SetParent(&self->panel, p2->methods->GetHandle(p3));
    }
    else
        self->panel.methods->SetParent(&self->panel, nullptr);
    SetEnabled_1404CDFD0(&self->panel, true);
    auto* gui = g_VGui_14D40B3C0;
    self->bounds = 0;
    self->alpha = 1.0f;
    self->scale = 0x3f800000;
    self->offset = 0;
    self->line = 0;
    self->fade = 0;
    self->stateFlags = 0;
    *PointerOps::ThroughSimd(&self->panelFlags) &= ~12u;
    gui->methods->AddTickSignal(gui, self->vpanel, 0);

    char language[64];
    auto* engine = g_Engine_14D415040;
    engine->methods->GetLanguage(engine, language, sizeof(language));
    if (self->language != 0xffff)
    {
        auto* languageSymbol = ::new (&elementName) u16(self->language);
        InitSymbols_14047FDC0();
        const char* symStr = LookupSymbol_14033D690(g_Symbols_14D40E7D0, languageSymbol);
        if (!CompareStrings_140466D30(symStr, language))
            goto ready;
    }
    SetSymbol_14047FE40(&self->language, language);
    auto& table = g_Table_1681A1030;
    auto& pool = g_Pool_167240370;
    table.first = 0;
    table.alloc = Allocate_14043C220;
    table.last = 15;
    table.free = Free_14043C270;
    table.stride = 24;
    table.slots = g_Slots_1681A1060;
    table.count = 16;
    pool.name = "subtitles";
    table.used = 0;
    pool.table = &table;
    for (int i = 0; i < 16; ++i)
        g_Slots_1681A1060[i].index = i + 1;
    pool.tag = 'tbus';
    pool.freeSlots = _mm_setzero_si128();
    pool.owner = nullptr;
    g_PoolSize_1672403A0 = 24;
    g_PoolStride_1672403A4 = 24;
    g_PoolAlign_1672403A8 = 8;
    g_PoolGrowth_1672403AC = 2;
    g_Ready_167ED8491 = false;
    LoadCaptions_1406F9CC0(self, language, 0);
ready:
    ResetCaptions_1406F9F60(self);
    self->initialized = 0;
    return self;
}
