#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct TextureList;

struct TextureEditor
{
    struct Methods
    {
        void* (*GetPanel)(TextureEditor*);
        void* pad008[37];
        void (*SetVisible)(TextureEditor*, bool);
        void* pad138[(0x848 - 0x138) / 8];
        void (*SetTitle)(TextureEditor*, const char*, bool);
        void* pad850[(0x880 - 0x850) / 8];
        void (*SetMoveable)(TextureEditor*, bool);
        void* pad888;
        void (*SetSizeable)(TextureEditor*, bool);
        void* pad898[(0x8c0 - 0x898) / 8];
        void (*SetCloseButtonVisible)(TextureEditor*, bool);
        void* pad8c8[(0x8f8 - 0x8c8) / 8];
        void (*SetDeleteOnClose)(TextureEditor*, bool);
    }* methods;
};

struct TextureList
{
    void* methods;
    byte reserved[0x2c0 - 8];
    void* texture;
    TextureEditor* editor;
    bool active;
};

struct PanelService
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(PanelService*, void*, int, int);
    }* methods;
};

using Factory = const char* (*)();

struct MessageMap
{
    byte reserved[0x28];
    MessageMap* base;
    Factory factory;
};

struct AnimationMap
{
    byte reserved[0x20];
    AnimationMap* base;
    Factory factory;
};

struct VariableMap
{
    byte reserved[0x28];
    VariableMap* base;
    byte padding[0x40];
    Factory factory;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        TextureEditor* (*Allocate)(Allocator*, size_t);
    }* methods;
};

static bool g_MessageMapRegistered_1696A9E2B;
static bool g_AnimationMapRegistered_1696A9E28;
static bool g_VariableMapRegistered_1696A9E30;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" byte g_TextureListVTable_141341530[];
extern "C" PanelService* g_PanelService_14D40B358;
extern "C" const char g_EmptyTitle_141324120[];
extern "C" TextureList* TileViewPanelEx_Construct_1402C3580(TextureList*, void*);
extern "C" TextureEditor* TextureEditor_Construct_1402C5910(TextureEditor*, TextureList*);
extern "C" void TextureEditor_Setup_1402C6D00(TextureEditor*);
extern "C" const char* TextureList_GetClass_1402C8F10();
extern "C" void* GetMessages_1404D4770();
extern "C" MessageMap* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" AnimationMap* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" VariableMap* FindVariables_1404D4540(void*, const char*);
extern "C" Allocator* GetAllocator_140462930();
}

// @decomp va=0x1402c8f30 symbol=RenderTexturesListViewPanel_Construct_1402C8F30 status=cleaned name=RenderTexturesListViewPanel_Construct subsys=network
extern "C" DECOMP_NOINLINE TextureList* RenderTexturesListViewPanel_Construct_1402C8F30(TextureList* self, void* parent)
{
    TileViewPanelEx_Construct_1402C3580(self, parent);
    self->methods = g_TextureListVTable_141341530;

    if (!g_MessageMapRegistered_1696A9E2B)
    {
        g_MessageMapRegistered_1696A9E2B = true;
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CRenderTexturesListViewPanel");
        entry->factory = TextureList_GetClass_1402C8F10;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::TileViewPanelEx");
    }
    if (!g_AnimationMapRegistered_1696A9E28)
    {
        g_AnimationMapRegistered_1696A9E28 = true;
        auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CRenderTexturesListViewPanel");
        entry->factory = TextureList_GetClass_1402C8F10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::TileViewPanelEx");
    }
    if (!g_VariableMapRegistered_1696A9E30)
    {
        g_VariableMapRegistered_1696A9E30 = true;
        auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CRenderTexturesListViewPanel");
        entry->factory = TextureList_GetClass_1402C8F10;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::TileViewPanelEx");
    }

    auto* allocator = g_Allocator_14D40B538;
    self->texture = nullptr;
    self->active = false;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* storage = allocator->methods->Allocate(allocator, 0x488);
    auto* editor = storage ? TextureEditor_Construct_1402C5910(storage, self) : nullptr;
    auto* panels = g_PanelService_14D40B358;
    self->editor = editor;
    panels->methods->SetPos(
        reinterpret_cast<PanelService*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(panels)))),
        editor->methods->GetPanel(editor), 10, 10);
    TextureEditor_Setup_1402C6D00(self->editor);
    self->editor->methods->SetMoveable(self->editor, true);
    self->editor->methods->SetSizeable(self->editor, false);
    self->editor->methods->SetDeleteOnClose(self->editor, true);
    self->editor->methods->SetTitle(self->editor, g_EmptyTitle_141324120, true);
    self->editor->methods->SetCloseButtonVisible(self->editor, false);
    self->editor->methods->SetVisible(self->editor, false);
    return self;
}

