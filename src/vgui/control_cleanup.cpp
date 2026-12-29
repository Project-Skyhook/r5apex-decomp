// VGUI TreeItem, URLLabel, and TextTooltip cleanup and hide helpers
#include "tier1/utl_buffer_purge.h"

using namespace BufferCleanup;

namespace ControlCleanup
{
struct PanelVector
{
    Buffer memory;
    int count;
    FORCEINLINE void Clear()
    {
        count = 0;
        // The vector and the underlying memory each release their storage.
        Purge(memory);
        Purge(memory);
    }
};
struct Object
{
    void** methods;
};
struct TreeItem
{
    const char* table;
    byte base[0x280];
    void* data;
    PanelVector children;
    byte state[24];
    Object* image;
    byte tail[32];
};
struct URLLabel
{
    const char* table;
    byte base[0x318];
    char* url;
    int length;
    bool active;
};
struct Tooltip
{
    const char* volatile table;
    void* owner;
    PanelVector text;
    byte state[8];
    byte flags;
    byte pad[7];
};
extern const char vtable_141390908[], vtable_1413939E8[], vtable_14138FDB8[], vtable_14138FE00[];
extern Object pool_141F105C0;
extern Object* handles_14D40B3C0;
extern Object* panels_14D40B358;
extern int tooltipCount_14D410918;
extern s64 handle_1417387A8;
extern const char module_167F4FAF0[];
extern void DestroyPanel_1404C3050(void*);
extern void DestroyLabel_1404AB150(void*);
extern void DestroyData_140473210(void*);
extern void Delete_14117FCF0(void*, size_t);

static FORCEINLINE Object* GetTooltip()
{
    using Resolve = void* (*)(Object*, s64);
    using Find = Object* (*)(Object*, void*, const char*);
    if (handle_1417387A8 != -1)
    {
        auto id = reinterpret_cast<Resolve>(handles_14D40B3C0->methods[19])(handles_14D40B3C0, handle_1417387A8);
        if (id)
            return reinterpret_cast<Find>(panels_14D40B358->methods[78])(panels_14D40B358, id, module_167F4FAF0);
    }
    return nullptr;
}
}
using namespace ControlCleanup;

// @decomp va=0x140504f10 symbol=TreeItem_Delete status=cleaned name=vgui::TreeNode::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeItem* TreeItem_Delete(TreeItem* self, unsigned flags)
{
    self->table = vtable_141390908;
    if (self->image)
    {
        using Release = void (*)(Object*, int);
        reinterpret_cast<Release>(self->image->methods[6])(self->image, 1);
    }
    if (void* data = self->data)
    {
        using Free = void (*)(Object*, void*);
        DestroyData_140473210(data);
        reinterpret_cast<Free>(pool_141F105C0.methods[2])(&pool_141F105C0, data);
    }
    self->children.Clear();
    DestroyPanel_1404C3050(self);
    if (flags & 1)
        Delete_14117FCF0(self, sizeof(TreeItem));
    return self;
}

// @decomp va=0x14050b900 symbol=URLLabel_Delete status=cleaned name=vgui::URLLabel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE URLLabel* URLLabel_Delete(URLLabel* self, unsigned flags)
{
    char* url = self->url;
    self->table = vtable_1413939E8;
    if (url)
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(url);
    }
    DestroyLabel_1404AB150(self);
    if (flags & 1)
        Delete_14117FCF0(self, sizeof(URLLabel));
    return self;
}

// @decomp va=0x140502980 symbol=TextTooltip_Delete status=cleaned name=vgui::TextTooltip::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Tooltip* TextTooltip_Delete(Tooltip* self, unsigned flags)
{
    self->table = vtable_14138FDB8;
    if (--tooltipCount_14D410918 < 1)
    {
        if (GetTooltip())
        {
            Object* tip = GetTooltip();
            using Destroy = void (*)(Object*);
            reinterpret_cast<Destroy>(tip->methods[86])(tip);
        }
        handle_1417387A8 = -1;
    }
    self->table = vtable_14138FE00;
    static_cast<volatile PanelVector*>(&self->text)->count = 0;
    Purge(self->text.memory);
    Purge(self->text.memory);
    if (flags & 1)
        Delete_14117FCF0(self, sizeof(Tooltip));
    return self;
}

// @decomp va=0x140503780 symbol=TextTooltip_Hide status=cleaned name=vgui::TextTooltip::vfunc_4 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextTooltip_Hide(Tooltip* self)
{
    if (GetTooltip())
    {
        Object* tip = GetTooltip();
        using Visible = void (*)(Object*, bool);
        reinterpret_cast<Visible>(tip->methods[38])(tip, false);
    }
    self->flags &= ~1;
    self->flags |= 4;
}
