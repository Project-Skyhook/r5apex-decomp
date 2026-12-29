// @decomp-ltcg
// CHudMessage constructor registering message, animation, and variable maps.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[47];
        void (*SetParent)(Panel*, void*);
    } const* methods;
};

struct HudMessage
{
    const void* methods;           // +0x00
    byte enabled;                  // +0x08
    byte reserved[3];              // +0x09
    int flags;                     // +0x0C
    int handle;                    // +0x10
    int pad14;                     // +0x14
    const char* name;              // +0x18
    u16 state;                     // +0x20
    byte pad22[6];                 // +0x22
    void* data[3];                 // +0x28
    int count;                     // +0x40
    int pad44;                     // +0x44
    void* owner;                   // +0x48
    Panel panel;                   // +0x50
    byte pad58[0x270];             // +0x58
    const void* iface;             // +0x2C8
    byte pad2D0[0x210];            // +0x2D0
    void* mem;                     // +0x4E0
    s64 allocCount;                // +0x4E8
    s64 growSize;                  // +0x4F0
    s32 vecSize;                   // +0x4F8
};

using Factory = void* (*)();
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
    byte reserved2[0x40];
    Factory factory;
};
struct ClientMode
{
    struct Methods
    {
        void* slots[9];
        Panel* (*GetViewport)(ClientMode*);
    }* methods;
};

extern "C" Allocator* g_Global_14D40B538;
extern "C" Allocator* sub_140462930();
extern "C" char g_Global_1413FEDD0[];
extern "C" char g_Global_141429540[];
extern "C" char g_Global_1414280A0[];
extern "C" char g_Global_141426000[];
extern "C" void* g_Global_14D474DF8;
extern "C" ClientMode* g_Global_167F508D8;
extern "C" byte g_Global_1696E26EF;
extern "C" byte g_Global_1696DE4A4;
extern "C" byte g_Global_1696DE4B8;
extern "C" void g_Global_1407257E0();
extern "C" void sub_1404C1920(Panel*, void*, const char*);
extern "C" void* sub_1404D4770();
extern "C" MessageMap* sub_1404D4190(void*, const char*);
extern "C" void* sub_140489E10();
extern "C" AnimationMap* sub_140489AF0(void*, const char*);
extern "C" void* sub_1404D4800();
extern "C" VariableMap* sub_1404D4540(void*, const char*);
extern "C" void sub_140728530(HudMessage*);

static FORCEINLINE Allocator* GetAlloc()
{
    if (!g_Global_14D40B538)
        g_Global_14D40B538 = sub_140462930();
    return g_Global_14D40B538;
}
}

// @decomp va=0x140725900 symbol=CHudMessage_Ctor_140725900 status=cleaned name=CHudMessage::CHudMessage subsys=client_entities
extern "C" DECOMP_NOINLINE HudMessage* CHudMessage_Ctor_140725900(HudMessage* self)
{
    const char* name = "CHudMessage";
    self->methods = g_Global_1413FEDD0;
    self->data[0] = nullptr;
    self->data[1] = nullptr;
    self->data[2] = nullptr;
    self->count = 0;
    self->owner = nullptr;
    self->enabled = false;
    self->flags = 0;
    self->name = name;
    self->handle = -1;
    self->state = 0;
    sub_1404C1920(&self->panel, nullptr, "HudMessage");
    self->methods = g_Global_141429540;
    self->panel.methods = reinterpret_cast<const Panel::Methods*>(g_Global_1414280A0);
    self->iface = g_Global_141426000;
    if (!g_Global_1696E26EF)
    {
        g_Global_1696E26EF = 1;
        MessageMap* entry = sub_1404D4190(sub_1404D4770(), name);
        entry->factory = reinterpret_cast<Factory>(g_Global_1407257E0);
        entry->base = sub_1404D4190(sub_1404D4770(), "vgui::Panel");
    }
    if (!g_Global_1696DE4A4)
    {
        g_Global_1696DE4A4 = 1;
        AnimationMap* entry = sub_140489AF0(sub_140489E10(), name);
        entry->factory = reinterpret_cast<Factory>(g_Global_1407257E0);
        entry->base = sub_140489AF0(sub_140489E10(), "vgui::Panel");
    }
    if (!g_Global_1696DE4B8)
    {
        g_Global_1696DE4B8 = 1;
        VariableMap* entry = sub_1404D4540(sub_1404D4800(), name);
        entry->factory = reinterpret_cast<Factory>(g_Global_1407257E0);
        entry->base = sub_1404D4540(sub_1404D4800(), "vgui::Panel");
    }
    self->mem = nullptr;
    self->allocCount = 0;
    self->growSize = 0;
    self->vecSize = 0;
    ClientMode* mode = g_Global_167F508D8;
    Panel* viewport = mode->methods->GetViewport(mode);
    const Panel::Methods* methods = self->panel.methods;
    if (viewport)
        methods->SetParent(&self->panel, viewport->methods->Handle(viewport));
    else
        methods->SetParent(&self->panel, nullptr);
    if (!g_Global_14D474DF8)
        g_Global_14D474DF8 = &self->iface;
    sub_140728530(self);
    self->vecSize = 0;
    if (self->growSize >= 0)
    {
        if (self->mem)
        {
            GetAlloc()->Free(self->mem);
            self->mem = nullptr;
        }
        self->allocCount = 0;
    }
    return self;
}
