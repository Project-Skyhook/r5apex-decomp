#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel;
struct Manager
{
    struct Methods
    {
        void* slot;
        void (*Init)(Manager*, void*, Panel*);
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Factory
{
    struct Methods
    {
        void* pad[13];
        void* (*Create)(Factory*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
struct State
{
    int capacity, step, flags;
    int inset[3];
    struct List { void* data; u64 size, grow; int count; } lists[2];
    bool active;
    s64 start;
    int index;
    bool waiting;
    s64 end;
    bool enabled;
};
struct Binding
{
    byte name[32];
    s64 id;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte pad[0x16 - 8];
    bool enabled;
    byte reserved;
    int mode;
    byte gap[0x30 - 0x1c];
    State* state;
    byte pad1[8];
    void* listener;
    bool listening;
    byte pad2[0x58 - 0x49];
    int index;
    int reserved2;
    int invalid;
    void* handle;
    byte name[32];
    void* data;
    u32 flags;
    byte pad3[0xe0 - 0x9c];
    u32 foreground, background;
    int cursor;
    int posX, posY;
    int align;
    u16 style;
    byte options;
    byte spare;
    int threshold;
    byte bits;
    byte offsets[2];
    byte spare2;
    int scheme;
    byte status;
    byte pad4[0x110 - 0x109];
    void* message;
    u16 token;
    byte pad5[0x128 - 0x11a];
    void* action;
    byte pad6[0x13c - 0x130];
    int margins[4];
    void* resources[2];
    Binding bindings[4];
    int reserved3;
    float alpha;
    int reserved4;
    int animation;
    struct Edge { int a, b; } edges[4];
    byte mask;
    void* parent;
    void* children;
    u64 reserved5;
    int count;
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
};
static_assert(sizeof(State) == 0x80 && offsetof(Panel, count) == 0x250, "Panel layout");
extern "C" void SetString_14047FA30(void*, const char*, size_t);
extern "C" void RegisterColor_140496CA0(Panel*, u32*, const char*);
extern "C" Factory* Factory_14D40B3C0;
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x1404c2d50 symbol=InitPanel_1404C2D50 status=cleaned name=Panel_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InitPanel_1404C2D50(Panel* __restrict self)
{
    SetString_14047FA30(self->name, "", 1);
    self->action = nullptr;
    self->message = nullptr;
    self->token = 0;
    auto* handle = Factory_14D40B3C0->methods->Create(Factory_14D40B3C0);
    auto* manager = Manager_14D40B358;
    // Keep the handle store independent of the initialization arguments.
    reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))->handle = handle;
    manager->methods->Init(manager, handle, self);
    self->SetPos(0, 0);
    self->SetSize(64, 24);

    // Apply the initial panel flags in two distinct updates.
    self->flags |= 0x103dc;
    _ReadWriteBarrier();
    self->flags |= 0x400;
    _ReadWriteBarrier();
    self->options &= 0xfa;
    self->options |= 0xa;
    self->bits &= 0xf0;
    self->posX = self->posY = 0;
    self->offsets[0] = self->offsets[1] = 0;
    self->threshold = 10;
    self->align = 2;
    self->data = nullptr;
    self->cursor = -1;

    auto* memory = Memory_14D40B538;
    _WriteBarrier();
    self->status &= 0xeb;
    self->scheme = 0;
    self->resources[0] = nullptr;
    self->resources[1] = nullptr;
    self->style = 0;
    self->listener = nullptr;
    self->listening = false;
    self->alpha = 255.0f;
    self->animation = 0;
    self->margins[0] = self->margins[1] = 0;
    self->margins[2] = self->margins[3] = 0;
    self->mask = 15;
    for (int i = 0; i < 4; ++i)
        self->edges[i].b = -1;

    if (!memory)
        Memory_14D40B538 = CreateAllocator_140462930();
    auto* state = static_cast<State*>(Memory_14D40B538->Allocate(sizeof(State)));
    if (state)
    {
        state->capacity = 256;
        state->step = 8;
        state->flags = 0;
        for (int i = 0; i < 2; ++i)
        {
            state->lists[i].data = nullptr;
            state->lists[i].size = 0;
            state->lists[i].grow = 0;
            state->lists[i].count = 0;
        }
        state->active = false;
        state->start = -1;
        state->index = 0;
        state->waiting = false;
        state->end = -1;
        state->enabled = false;
        state->inset[0] = 0;
        state->inset[1] = 0;
        state->inset[2] = 0;
    }
    else
        state = nullptr;
    self->state = state;
    self->status = (*static_cast<volatile byte*>(&self->status) & 0xfe) | 2;
    self->index = 0;
    self->invalid = -1;

    RegisterColor_140496CA0(self, &self->foreground, "fgcolor_override");
    RegisterColor_140496CA0(self, &self->background, "bgcolor_override");
    self->status &= 0xf7;
    for (int i = 0; i < 4; ++i)
        self->bindings[i].id = -1;
    SetString_14047FA30(self->bindings[0].name, nullptr, 0);
    SetString_14047FA30(self->bindings[1].name, nullptr, 0);
    SetString_14047FA30(self->bindings[2].name, nullptr, 0);
    SetString_14047FA30(self->bindings[3].name, nullptr, 0);
    self->children = nullptr;
    self->count = 0;
    self->parent = nullptr;
    self->enabled = true;
    self->mode = 5;
}
