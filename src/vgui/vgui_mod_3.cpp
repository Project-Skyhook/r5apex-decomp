// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqsp_framethink.cpp ---
namespace src_m0 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Input_14D40B3B8;
extern "C" Object* Manager_14D40B358;
struct Frame
{
    void** methods;
    byte pad[0x204 - 8];
    float alpha;
    byte gap[0x378 - 0x208];
    float duration;
    byte rest[0x39c - 0x37c];
    byte unused : 2;
    byte active : 1;
    byte spare : 3;
    byte opening : 1;
    byte closing : 1;
    byte reserved : 1;
    byte noFade : 1;
    byte other : 3;
    byte changed : 1;
};
extern "C" void BaseThink_1404C6A70(Frame*);
extern "C" void Close_1404A7580(Frame*);
extern "C" void* Animations_1404847A0();
extern "C" void Animate_140487790(void*, Frame*, const char*, float, float, float, int, float);
extern "C" void Activate_1404A5640(Frame*, bool);
}

// @decomp va=0x1404a5470 symbol=FrameThink_1404A5470 status=cleaned name=Frame::OnThink subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameThink_1404A5470(Frame* self)
{
    BaseThink_1404C6A70(self);
    if (Call<0x138, bool>(self))
    {
        float duration = self->duration;
        if (duration > 0.f && !self->noFade)
        {
            if (self->closing)
            {
                if (int(self->alpha) < 1)
                    Close_1404A7580(self);
            }
            else if (!self->opening)
            {
                self->opening = true;
                self->alpha = 0.f;
                Animate_140487790(Animations_1404847A0(), self, "alpha", 255.f, 0.f, duration, 0, 0.f);
            }
        }
    }
    bool active = false;
    if (Input_14D40B3B8)
    {
        void* focus = Call<0x20, void*>(Input_14D40B3B8);
        if (focus)
        {
            auto* manager = Manager_14D40B358;
            auto** methods = manager->methods;
            using HasParent = bool (*)(Object*, void*, void*);
            if (reinterpret_cast<HasParent>(methods[0x150 / 8])(manager, focus, Call<0, void*>(self)))
            {
                if (!Call<0xa8, void*>(Input_14D40B3B8) ||
                    Call<0xa8, void*>(Input_14D40B3B8) == Call<0, void*>(self))
                    active = true;
            }
        }
    }
    if (active != self->active)
    {
        if (!self->changed)
            self->changed = true;
        else
        {
            self->active = active;
            self->changed = false;
            Activate_1404A5640(self, self->active);
        }
    }
    else
        self->changed = false;
}
} // namespace src_m0

// --- Merged from zqsp_grid.cpp ---
namespace src_m1 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void* skip[8];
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
    }* methods;
    byte pad[0x3d8 - 8];
    Panel* header;
    Panel* title;
    Panel* divider;
    struct Holder { byte pad[0x28]; Panel* view; }* body;
    Panel* left;
    Panel* right;
    Panel* middle;
    Panel* option;
    Panel* row;
    Panel* group;
    Panel* spare;
    Panel* end;
    byte gap[0x558 - 0x438];
    Panel* first;
    Panel* second;
    Panel* high;
    Panel* low;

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
    // The identity conversions keep neighboring coordinate calculations separate.
    FORCEINLINE void Position(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), _mm_cvtsi128_si32(_mm_cvtsi32_si128(x)), y);
    }
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
extern "C" void Layout_1404A5900(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
}

// @decomp va=0x140493290 symbol=PerformLayout_140493290 status=cleaned name=PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_140493290(Panel* self)
{
    Layout_1404A5900(self);
    int w, h;
    // Width and height queries write two outputs even when only one is used.
    // Keep the scratch storage separate for nested measurements.
    struct Sizes
    {
        int spareW, headerW, groupH, optionH, spareH, rowW;
    } m;
    self->GetSize(w, h);
    int top;
    int y;
    int x;
    int option;

    {
        int a, b;
        SetBounds_1404C3930(self->title, 16, 40, w - 32, self->header->Height(m.headerW, a));
        top = self->header->Height(m.spareW, b) + 44;
    }
    {
        int a, b;
        SetBounds_1404C3930(self->header, 16, top, w - 32, self->header->Height(m.headerW, a));
        top += self->header->Height(m.spareW, b) + 4;
        self->body->view->SetPos(16, top);
        self->body->view->SetSize(w - 32, h - top - 145);
        y = h - 16;
    }
    {
        int a, b;
        int group = self->group->Width(a, m.groupH);
        option = self->option->Width(b, m.optionH);
        x = (self->end->Width(m.spareW, m.spareH) + option) + (group + 28);
        y -= self->right->Height(m.rowW, m.headerW);
    }
    {
        int a, b;
        x -= self->right->Width(a, b);
        self->right->SetPos(x, y);
    }
    {
        int a, b;
        x -= self->middle->Width(a, b) + 6;
        self->middle->SetPos(x, y);
    }
    {
        int a, b;
        self->left->SetPos(x - self->left->Width(a, b) - 6, y);
    }
    {
        int a, b;
        y -= self->divider->Height(b, a) + 8;
        SetBounds_1404C3930(self->divider, 16, y, w - 32, 2);
    }
    {
        int a, b;
        y -= self->group->Height(b, a) + 8;
        self->first->SetPos(16, y);
        self->second->SetPos(166, y);
        y -= 26;
        self->row->SetPos(16, y);
    }
    {
        int a, b;
        x = self->row->Width(a, b) + 22;
        self->low->SetPos(x, y);
    }
    {
        int a, b;
        self->low->SetSize(64, self->row->Height(m.rowW, a));
        self->high->Position(self->low->Width(b, m.spareH) + x + 6, y);
    }
    {
        int a, b;
        self->high->SetSize(64, self->row->Height(m.rowW, a));
        y -= self->group->Height(m.spareH, b) + 8;
        self->group->SetPos(16, y);
    }
    {
        int a, b;
        x = self->group->Width(a, b) + 22;
        self->option->SetPos(x, y);
    }
    {
        int a, b;
        int rightX = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->option->Width(a, b))) + x + 6;
        auto* panel = self->end;
        auto* manager = Manager_14D40B358;
        auto* methods = manager->methods;
        methods->SetPos(manager, panel->methods->GetHandle(panel), rightX, y);
    }
}
} // namespace src_m1

// --- Merged from zqsp_hitcolumn.cpp ---
namespace src_m2 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Manager_14D40B358;
extern "C" Object* Input_14D40B3B8;
struct List
{
    void** methods;
    byte pad[0x27c - 8];
    int spacing;
};
struct Panel
{
    void** methods;
    byte pad[0x320 - 8];
    List* list;
    int index;
    int section;

    FORCEINLINE void ColumnBounds(int target, int& offset, int& size)
    {
        offset = 0;
        size = 0;
        int spacing = list->spacing;
        int count = Call<0x810, int>(list, section);
        for (int j = 0; j < count; ++j)
        {
            int width = Call<0x830, int>(list, section, j);
            Object* image = Call<0x838, Object*>(this, j);
            if (image)
            {
                int w, h;
                Call<0x10, void>(image, &w, &h);
                if (width >= 0)
                    w = width;
                if (j == target)
                {
                    size = w;
                    break;
                }
                offset += w + spacing;
            }
        }
    }
};
struct Rect { int left, top, right, bottom; };
struct Point { int x, y; };
}

// @decomp va=0x1404e7bc0 symbol=HitColumn_1404E7BC0 status=cleaned name=SectionedListItem::GetColumnAtCursor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int HitColumn_1404E7BC0(Panel* self)
{
    int hit = -1;
    Rect rect;
    auto* manager = Manager_14D40B358;
    auto** methods = manager->methods;
    using Bounds = void (*)(Object*, void*, int*, int*, int*, int*);
    reinterpret_cast<Bounds>(methods[0xa8 / 8])(manager, Call<0, void*>(self), &rect.left,
                                                &rect.top, &rect.right, &rect.bottom);
    Point pos;
    Call<0x40, void>(Input_14D40B3B8, &pos.x, &pos.y);
    Call<0x240, void>(Input_14D40B3B8);
    if (pos.y >= rect.top && pos.y <= rect.bottom)
    {
        int count = Call<0x810, int>(self->list, self->section);
        for (int i = 0; i < count; ++i)
        {
            int offset, size;
            self->ColumnBounds(i, offset, size);
            offset += rect.left;
            if (pos.x >= offset && pos.x <= offset + size)
            {
                if (!(Call<0x828, int>(self->list, self->section, i) & 0x40))
                    hit = i;
                break;
            }
        }
    }
    return hit;
}
} // namespace src_m2

// --- Merged from zqsp_imemodes.cpp ---
namespace src_m3 {
namespace
{
struct Language
{
    u16 key;
    int type;
    byte pad[24];
};
struct Mode
{
    wchar_t name[128];
    s64 handle;
    bool active;
};
struct Transform
{
    void** methods;
    u32 excluded;
    u32 required;
};
struct Input
{
    byte pad[0x980];
    void* window;
};
extern "C"
{
extern Language Languages_14171DC30[168];
extern void* (*ImmGetContext_1412962B8)(void*);
extern int (*ImmGetConversionStatus_1412962C8)(void*, u32*, u32*);
extern int (*ImmReleaseContext_1412962C0)(void*, void*);
extern size_t (*GetKeyboardLayout_141296CE8)(u32);
void* Clear_14119FFD0(void*, int, size_t);
wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
extern const wchar_t Name_141397610[];
extern Transform General_141F0AF78;
extern const wchar_t Name_1413975F0[];
extern Transform BiasNames_141F0AAE8;
extern const wchar_t Name_141397658[];
extern Transform BiasSpeech_141F0AC90;
extern const wchar_t Name_141397630[];
extern Transform NoConversion_141F0AAD8;
}

static FORCEINLINE bool Active(Transform& transform, u32 flags)
{
    if (transform.excluded & flags)
        return false;
    return (transform.required & flags) == transform.required;
}

static FORCEINLINE void Fill(Mode& output, const wchar_t* name, Transform& transform, const u32& flags)
{
    Copy_1411BC214(output.name, name, 128);
    output.handle = static_cast<int>(reinterpret_cast<s64>(&transform));
    output.active = Active(transform, flags);
}
}

// @decomp va=0x140520b10 symbol=IMEModes_140520B10 status=cleaned name=Input::GetIMESentenceModeList subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int IMEModes_140520B10(Input* self, Mode* out, int capacity)
{
    if (out)
        Clear_14119FFD0(out, 0, capacity * sizeof(Mode));
    u32 conversion = 0, sentence = 0;
    auto* context = ImmGetContext_1412962B8(self->window);
    if (context)
    {
        ImmGetConversionStatus_1412962C8(context, &conversion, &sentence);
        ImmReleaseContext_1412962C0(self->window, context);
    }
    u16 key = static_cast<u16>(GetKeyboardLayout_141296CE8(0));
    int* language;
    for (u32 i = 0; i < 168; ++i)
    {
        if (Languages_14171DC30[i].key == key)
        {
            u64 offset;
            _addcarry_u64(0, u64(i) * sizeof(Language), offsetof(Language, type), &offset);
            language = reinterpret_cast<int*>(reinterpret_cast<u64>(Languages_14171DC30) + offset);
            goto found;
        }
    }
    // The active keyboard layout must have a language record.
    language = reinterpret_cast<int*>(offsetof(Language, type));
found:
    if (*language != 2)
        return 0;
    // A non-null output array must have space for all four modes.
    if (out)
    {
        Fill(out[0], Name_141397610, General_141F0AF78, sentence);
        Fill(out[1], Name_1413975F0, BiasNames_141F0AAE8, sentence);
        Fill(out[2], Name_141397658, BiasSpeech_141F0AC90, sentence);
        Fill(out[3], Name_141397630, NoConversion_141F0AAD8, sentence);
    }
    return 4;
}
} // namespace src_m3

// --- Merged from zqsp_initpanel.cpp ---
namespace src_m4 {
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
} // namespace src_m4

// --- Merged from zqsp_input.cpp ---
namespace src_m5 {
namespace VGuiStartup
{
struct Buffer
{
    __m128i storage;
    u64 size;
    int count;
};
struct Map
{
    __m128i storage;
    u64 capacity;
    s16 invalid[2], index[2], head[2];
    void* tree;
};
struct CVGui
{
    void* table;
    int state;
    Buffer events, pending;
    byte gap[12];
    byte flags;
    int mode;
    void* owner;
    __m128i handles;
    int count;
    void* data;
    __m128i slots;
    s16 invalid[2], index[2], head[2];
    void* tree;
    s16 last[4];
    Map maps[2];
    __m128i buffer;
    u64 used;
    int cursor;
    void (*callback)();
    void* context;
    __m128i entries;
    s16 free[2], first[2], root[2];
    void* link;
    void* next;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" CVGui System_1641E5740;
extern "C" byte Methods_141398CF8[];
extern "C" void Callback_140527830();
static_assert(offsetof(CVGui, flags) == 0x5c && offsetof(CVGui, buffer) == 0x120, "CVGui layout");

static FORCEINLINE void InitMap(Map& m, __m128i zero)
{
    m.storage = zero;
    m.capacity = 0;
    m.head[0] = 0;
    m.head[1] = -1;
    m.invalid[0] = -1;
    m.invalid[1] = -1;
    m.index[0] = -1;
    m.index[1] = 0;
    m.tree = nullptr;
}
}
using namespace VGuiStartup;

// @decomp va=0x1405278d0 symbol=ConstructVGui_1405278D0 status=cleaned name=ConstructVGui subsys=vgui_and_input
extern "C" DECOMP_NOINLINE CVGui* ConstructVGui_1405278D0()
{
    CVGui& s = System_1641E5740;
    s.state = 0;
    s.table = Methods_141398CF8;
    __m128i zero = _mm_xor_si128(s.events.storage, s.events.storage);
    s.events.storage = zero;
    s.events.size = 0;
    s.events.count = 0;
    s.pending.storage = zero;
    s.pending.size = 0;
    s.pending.count = 0;
    s.owner = nullptr;
    s.handles = zero;
    s.count = 0;
    s.data = nullptr;

    s.slots = zero;
    s.head[0] = 0;
    s.head[1] = -1;
    s.invalid[0] = -1;
    s.invalid[1] = -1;
    s.index[0] = -1;
    s.index[1] = 0;
    s.tree = nullptr;
    InitMap(s.maps[0], zero);
    InitMap(s.maps[1], zero);

    s.buffer = _mm_set_epi32(0, 4, 0, 0);
    s.used = 0;
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    s.buffer.m128i_u64[0] = reinterpret_cast<u64>(Memory_14D40B538->Alloc(128));

    s.cursor = 0;
    s.callback = Callback_140527830;
    s.context = nullptr;
    s.link = nullptr;
    s.mode = 0;
    s.next = nullptr;
    s.entries = _mm_xor_si128(s.entries, s.entries);
    s.root[0] = 0;
    s.root[1] = -1;
    s.free[0] = -1;
    s.free[1] = -1;
    s.first[0] = -1;
    s.first[1] = 0;
    s.flags = (s.flags & 0xf2) | 2;
    s.last[0] = -1;
    s.last[1] = -1;
    s.last[2] = -1;
    s.last[3] = -1;
    return &s;
}
} // namespace src_m5

// --- Merged from zqsp_layout.cpp ---
namespace src_m6 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void* skip[8];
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
        byte pad[0x788 - 8];
        void (*GetContentSize)(Panel*, int&, int&);
        byte gap[0x978 - 0x790];
        void (*GetClientArea)(Panel*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x3b8 - 8];
    Panel* left;
    byte gap[0x400 - 0x3c0];
    Panel* right;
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
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
extern "C" void PerformLayout_1404BE5D0(Panel*);
}

// @decomp va=0x1404d8750 symbol=PerformLayout_1404D8750 status=cleaned name=PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404D8750(Panel* self)
{
    PerformLayout_1404BE5D0(self);
    struct Measurements
    {
        int contentH, y, currentW, currentH, panelH, panelW;
        int leftH, leftW, rightH;
        int leftOtherW, leftOtherH, rightOtherW;
    } m;
    self->GetSize(m.panelW, m.panelH);
    int x, width, height;
    self->methods->GetClientArea(self, x, m.y, width, height);
    width += x;
    height += m.y;

    int contentW;
    self->right->GetSize(m.currentW, m.currentH);
    self->right->methods->GetContentSize(self->right, contentW, m.contentH);
    contentW += 10;
    if (m.currentW > contentW) contentW = m.currentW;
    m.contentH += 10;
    if (m.currentH > m.contentH) m.contentH = m.currentH;
    self->right->SetSize(contentW, m.contentH);
    self->GetSize(m.panelW, m.panelH);
    self->left->SetPos(
        x + (width / 2 - self->left->Width(m.leftW, m.leftOtherH)) - 1,
        height - self->left->Height(m.leftOtherW, m.leftH) - 15);
    self->right->SetPos(
        x + width / 2 + 16,
        height - self->right->Height(m.rightOtherW, m.rightH) - 15);
}
} // namespace src_m6

// --- Merged from zqsp_listgrid.cpp ---
namespace src_m7 {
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
struct Panel;
struct Node
{
    Panel* item;
    int previous, next;
};
struct Order
{
    int* ids;
    s64 capacity, growth;
    int count;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x1f0 - 0x138];
        void (*Focus)(Panel*, bool);
        byte pad1F8[0x240 - 0x1f8];
        void (*Invalidate)(Panel*, bool, bool);
        byte pad248[0x780 - 0x248];
        int (*Value)(Panel*);
        void (*SetRange)(Panel*, int, int);
        byte pad790[0x798 - 0x790];
        void (*SetRangeWindow)(Panel*, int);
        byte pad7A0[0x7d0 - 0x7a0];
        void (*Sort)(Panel*);
        void (*SetStep)(Panel*, int);
        byte pad7E0[0x818 - 0x7e0];
        int (*Rows)(Panel*);
    }* methods;
    byte pad[0x280 - 8];
    Panel* scroll;
    Node* nodes;
    byte pad2[0x2ac - 0x290];
    int count;
    byte extra[16];
    Order order;
    byte reserved[8];
    int rowHeight;
    byte rest[0x318 - 0x2ec];
    int selection;
    int index;
    bool dirty;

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
    FORCEINLINE int Height()
    {
        int w, h;
        GetSize(w, h);
        return h;
    }
    FORCEINLINE Panel* Item(int i)
    {
        return nodes[order.ids[i]].item;
    }
    FORCEINLINE void Show(bool visible)
    {
        methods->SetVisible(this, visible);
    }
};
extern "C" int ColumnWidth_1404B9360(Panel*);
}

// @decomp va=0x1404b93f0 symbol=LayoutList_1404B93F0 status=cleaned name=ListViewPanel::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LayoutList_1404B93F0(Panel* self)
{
    if (self->dirty)
        self->methods->Sort(self);
    if (!self->count)
        return;
    int w, h;
    self->GetSize(w, h);
    int width = ColumnWidth_1404B9360(self);
    if (width < 24)
        width = 24;
    int columns = w / width;
    self->scroll->Show(false);
    int rows = self->methods->Rows(self);
    if (rows < 1)
        rows = 1;
    int first = 0;
    int count = self->methods->Value(self);
    auto* scroll = self->scroll;
    auto* methods = reinterpret_cast<Panel::Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(scroll->methods))));
    int span = (count + rows - 1) / rows;
    if (span > columns)
    {
        methods->SetVisible(scroll, true);
        rows = self->methods->Rows(self);
        int total = (self->methods->Value(self) + rows - 1) / (rows > 0 ? rows : 1);
        self->scroll->methods->Focus(self->scroll, false);
        self->scroll->methods->SetRangeWindow(self->scroll, columns);
        self->scroll->methods->SetRange(self->scroll, 0, total);
        self->scroll->methods->SetStep(self->scroll, 1);
        int w1, h1, w2, h2;
        self->scroll->GetSize(w1, h1);
        self->scroll->SetPos(0, h - h1 - 2);
        self->scroll->GetSize(w2, h2);
        self->scroll->SetSize(w - 4, h2);
        self->scroll->methods->Invalidate(self->scroll, false, false);
        first = self->scroll->methods->Value(self->scroll) * rows;
    }
    else
        methods->SetVisible(scroll, false);

    int row = 0, x = 0, y = 0;
    int last = first + (columns + 1) * rows - 1;
    for (int i = 0; i < self->order.count; ++i)
    {
        if (i >= first && i <= last)
        {
            self->Item(i)->Show(true);
            self->Item(i)->SetPos(x, y);
            int next = row + 1;
            if (next == rows)
            {
                x += width;
                y = 0;
            }
            else
                y += self->rowHeight;
            row = next != rows ? next : 0;
        }
        else
            self->Item(i)->Show(false);
    }
}
} // namespace src_m7

// --- Merged from zqsp_listkeys.cpp ---
namespace src_m8 {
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
struct Panel;
struct Node
{
    Panel* item;
    int previous, next;
};
struct Order
{
    int* ids;
    s64 capacity, growth;
    int count;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x1f0 - 0x138];
        void (*Focus)(Panel*, bool);
        byte pad1F8[0x240 - 0x1f8];
        void (*Invalidate)(Panel*, bool, bool);
        byte pad248[0x780 - 0x248];
        int (*Value)(Panel*);
        void (*SetRange)(Panel*, int, int);
        byte pad790[0x798 - 0x790];
        void (*SetRangeWindow)(Panel*, int);
        byte pad7A0[0x7d0 - 0x7a0];
        void (*Sort)(Panel*);
        void (*SetStep)(Panel*, int);
        byte pad7E0[0x818 - 0x7e0];
        int (*Rows)(Panel*);
    }* methods;
    byte pad[0x280 - 8];
    Panel* scroll;
    Node* nodes;
    byte pad2[0x2ac - 0x290];
    int count;
    byte extra[16];
    Order order;
    byte reserved[8];
    int rowHeight;
    byte rest[0x318 - 0x2ec];
    int selection;
    int w, h;
    int index;
    bool dirty;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
};
extern "C" int ColumnWidth_1404B9360(Panel*);
extern "C" void Select_1404B9E30(Panel*, int);
extern "C" void BaseKey_1404C76A0(Panel*, int);

static DECOMP_NOINLINE int Find_140222930(const Order* list, const int* value)
{
    int count = list->count;
    for (int i = 0; i < count; ++i)
        if (list->ids[i] == *value)
            return i;
    return -1;
}

static FORCEINLINE int Page(Panel* self, int& w, int& h)
{
    self->GetSize(w, h);
    int columnWidth = ColumnWidth_1404B9360(self);
    if (!columnWidth)
        columnWidth = w;
    int columns = w / columnWidth;
    return self->methods->Rows(self) * columns;
}
}

// @decomp va=0x1404b9f00 symbol=ListKey_1404B9F00 status=cleaned name=ListViewPanel::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListKey_1404B9F00(Panel* self, int key)
{
    int count = self->count;
    if (!count)
        return;
    int w, h;
    int index;
    switch (key)
    {
    case 74:
        if (self->order.count > 0)
        {
            Select_1404B9E30(self, self->order.ids[0]);
        }
        return;
    case 75:
        if (count > 0)
        {
            Select_1404B9E30(self, self->order.ids[self->order.count - 1]);
        }
        return;
    case 88:
        index = Find_140222930(&self->order, &self->selection) - 1;
        if (index < 0)
            index = 0;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 90:
        index = Find_140222930(&self->order, &self->selection) + 1;
        if (index >= count)
            index = count - 1;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 89:
        index = Find_140222930(&self->order, &self->selection) - self->methods->Rows(self);
        if (index < 0)
            index = 0;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 91:
        index = Find_140222930(&self->order, &self->selection);
        index = self->methods->Rows(self) + index;
        if (index >= self->order.count)
            index = self->order.count - 1;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 76:
    {
        int page = Page(self, w, h);
        index = Find_140222930(&self->order, &self->selection) - page;
        if (index < 0)
            index = 0;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    }
    case 77:
    {
        int page = Page(self, w, h);
        index = Find_140222930(&self->order, &self->selection) + page;
        if (index >= self->order.count)
            index = self->order.count - 1;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    }
    default:
        BaseKey_1404C76A0(self, key);
        return;
    }
}
} // namespace src_m8

// --- Merged from zqsp_menurows.cpp ---
namespace src_m9 {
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
        bool (*IsVisible)(Panel*);
        byte pad140[0x780 - 0x140];
        int (*Value)(Panel*);
    }* methods;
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
struct Node
{
    Panel* item;
    int prev, next;
};
template<typename T>
struct Vector
{
    T* entries;
    s64 capacity, growth;
    int count;
};
struct Menu
{
    byte panel[0x280];
    int rowHeight;
    byte reserved[12];
    Panel* scroll;
    Node* nodes;
    s64 capacity, growth;
    int head;
    byte gap[0x2d0 - 0x2b4];
    Vector<int> visible;
    Vector<int> order;
    Vector<int> separators;
    Vector<Panel*> lines;
};
extern "C" void Grow_1401E9C50(Vector<int>*, s64);

static FORCEINLINE int Find(Vector<int>& list, int key)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == key)
            return i;
    return -1;
}
static FORCEINLINE void Append(Vector<int>& list, int id)
{
    int index = list.count;
    s64 extra = index + 1 - list.capacity;
    if (extra > 0)
        Grow_1401E9C50(&list, extra);
    ++list.count;
    list.entries[index] = id;
}
}

// @decomp va=0x14050ea60 symbol=SelectMenuRows_14050EA60 status=cleaned name=Menu::SelectMenuRows subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SelectMenuRows_14050EA60(Menu* self, int maxItems, int height)
{
    for (int id = self->head; id != -1; id = self->nodes[id].next)
    {
        auto* item = self->nodes[id].item;
        item->SetPos(0, 0);
        item->SetSize(0, 0);
    }
    for (int i = 0; i < self->lines.count; ++i)
    {
        auto* line = self->lines.entries[i];
        line->methods->SetVisible(line, false);
    }

    self->visible.count = 0;
    int total = 0;
    _ReadWriteBarrier();
    int first = self->scroll->methods->Value(self->scroll);
    if (first >= self->order.count)
        return;
    s64 offset = first;
    for (int i = first; i < self->order.count; ++i, ++offset)
    {
        auto* entries = *static_cast<int* volatile*>(&self->order.entries);
        auto* nodes = self->nodes;

        int id = entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset))];
        u64 node;
        _addcarry_u64(0, static_cast<s64>(id), 0, &node);
        auto* item = nodes[node].item;
        if (!item->methods->IsVisible(item))
            continue;
        int rowHeight = self->rowHeight;
        if (Find(self->separators, id) != -1)
            rowHeight += 3;
        total += rowHeight;
        if (total > height || (maxItems > 0 && self->visible.count >= maxItems))
            break;
        Append(self->visible, id);
    }
}
} // namespace src_m9

// --- Merged from zqsp_paintbar.cpp ---
namespace src_m10 {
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
struct Bar
{
    byte pad[0x280];
    int direction, unused, gap, thickness;
    byte padding[0x14];
    int capColor;
};

static FORCEINLINE void Color(int color)
{
    Call<0x68, void>(Surface_14D40B3B0, color);
}

static FORCEINLINE void Rect(int x0, int y0, int x1, int y1)
{
    Call<0x80, void>(Surface_14D40B3B0, x0, y0, x1, y1);
}

static FORCEINLINE void Vertical(Bar* self, int& x, int& y, int height, int color, bool caps)
{
    if (caps)
    {
        Color(self->capColor);
        Rect(x, y, x + self->thickness, y + 4);
        Rect(x, height - y - 4, x + self->thickness, height - y);
    }
    Color(color);
    Rect(x, y + 6, x + self->thickness, height - y - 6);
}

static FORCEINLINE void Horizontal(Bar* self, int& x, int& y, int width, int color, bool caps)
{
    if (caps)
    {
        Color(self->capColor);
        Rect(x, y, x + 4, y + self->thickness);
        Rect(width - x - 4, y, width - x, y + self->thickness);
    }
    Color(color);
    Rect(x + 6, y, width - x - 6, y + self->thickness);
}
}

// @decomp va=0x140483260 symbol=PaintBar_140483260 status=cleaned name=PaintBarSegment subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintBar_140483260(Bar* self, int& x, int& y, int height, int width, int color, bool caps)
{
    switch (self->direction)
    {
    case 0:
        x += self->gap;
        Vertical(self, x, y, height, color, caps);
        x += self->thickness;
        break;
    case 1:
        x -= self->gap + self->thickness;
        Vertical(self, x, y, height, color, caps);
        break;
    case 2:
        y -= self->gap + self->thickness;
        Horizontal(self, x, y, width, color, caps);
        break;
    case 3:
        y += self->gap;
        Horizontal(self, x, y, width, color, caps);
        y += self->thickness;
        break;
    }
}
} // namespace src_m10

// --- Merged from zqsp_paintborder.cpp ---
namespace src_m11 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D410958;
struct Line
{
    byte r, g, b, a;
    int start, end;
};
struct Side
{
    int count;
    Line* lines;
};
struct Border
{
    byte pad[0x20];
    Side left, top, right, bottom;
};

static FORCEINLINE void Color(Line& line)
{
    Call<0x70, void>(Surface_14D410958, int(line.r), int(line.g), int(line.b), int(line.a));
}

static FORCEINLINE void Rect(int x0, int y0, int x1, int y1)
{
    Call<0x80, void>(Surface_14D410958, x0, y0, x1, y1);
}
}

// @decomp va=0x14051a3d0 symbol=PaintBorder_14051A3D0 status=cleaned name=Border::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintBorder_14051A3D0(Border* border, int x, int y, int right, int bottom, int side, int gapStart, int gapEnd)
{
    for (int i = 0; i < border->left.count; ++i)
    {
        Line& line = border->left.lines[i];
        Color(line);
        if (side == 0)
        {
            if (gapStart > 0)
                Rect(x + i, y + line.start, x + i + 1, y + gapStart);
            if (gapEnd < bottom - line.end)
                Rect(x + i, y + gapEnd + 1, x + i + 1, bottom - line.end);
        }
        else
            Rect(x + i, y + line.start, x + i + 1, bottom - line.end);
    }
    for (int i = 0; i < border->top.count; ++i)
    {
        Line& line = border->top.lines[i];
        Color(line);
        if (side == 1)
        {
            if (gapStart > 0)
                Rect(x + line.start, y + i, x + gapStart, y + i + 1);
            if (gapEnd < right - line.end)
                Rect(x + gapEnd + 1, y + i, right - line.end, y + i + 1);
        }
        else
            Rect(x + line.start, y + i, right - line.end, y + i + 1);
    }
    for (int i = 0; i < border->right.count; ++i)
    {
        Line& line = border->right.lines[i];
        Color(line);
        Rect(right - i - 1, y + line.start, right - i, bottom - line.end);
    }
    for (int i = 0; i < border->bottom.count; ++i)
    {
        Line& line = border->bottom.lines[i];
        Color(line);
        Rect(x + line.start, bottom - i - 1, right - line.end, bottom - i);
    }
}
} // namespace src_m11

// --- Merged from zqsp_paintcols.cpp ---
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

struct Surface
{
    struct Methods
    {
        byte pad[0x70];
        void (*SetColor)(Surface*, int, int, int, int);
        byte pad2[0x20];
        void (*Outline)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
struct Image
{
    struct Methods
    {
        void* pad[2];
        void (*GetSize)(Image*, int&, int&);
    }* methods;
};
struct ImageList
{
    Image** images;
    s64 capacity, growth;
    int count;
};
struct List
{
    struct Methods
    {
        byte pad[0x810];
        int (*Count)(List*, int);
        const char* (*Name)(List*, int, int);
        void* reserved;
        unsigned (*Flags)(List*, int, int);
        int (*Width)(List*, int, int);
    }* methods;
    byte pad[0x368 - 8];
    ImageList* images;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x838 - 0x8];
        Image* (*GetImage)(Panel*, int);
    }* methods;
    byte pad[0x320 - 8];
    List* list;
    int index;
    int section;
    byte reserved[8];
    void* data;
    byte other[0x38a - 0x340];
    bool debug;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
};
extern "C" void BasePaint_1404ABBC0(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" int GetInt_1404748F0(void*, const char*, int);
}

// @decomp va=0x1404e77e0 symbol=PaintColumns_1404E77E0 status=cleaned name=SectionedListItem::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintColumns_1404E77E0(Panel* self)
{
    BasePaint_1404ABBC0(self);
    if (!self->debug)
        return;
    int width, height;
    self->GetSize(width, height);
    Surface_14D40B3B0->methods->SetColor(Surface_14D40B3B0, 255, 255, 255, 255);
    Surface_14D40B3B0->methods->Outline(Surface_14D40B3B0, 0, 0, width, height);
    int x, y;
    self->GetPos(x, y);
    SetBounds_1404C3930(self, x, y, width, height);

    int count = self->list->methods->Count(self->list, self->section);
    if (!self->data || count < 0)
        return;
    int edge = 0;
    for (int i = 0; i < count; ++i)
    {
        auto* key = self->list->methods->Name(self->list, self->section, i);
        unsigned flags = self->list->methods->Flags(self->list, self->section, i);
        int columnWidth = self->list->methods->Width(self->list, self->section, i);
        Image* image = nullptr;
        if (flags & 2)
        {
            if (self->list->images)
            {
                int id = GetInt_1404748F0(self->data, key, 0);
                if (id >= 0 && id < self->list->images->count && id > 0)
                    image = self->list->images->images[id];
            }
        }
        else
            image = self->methods->GetImage(self, i);

        int imageWidth = 0, imageHeight = 0;
        if (image)
            image->methods->GetSize(image, imageWidth, imageHeight);
        edge += columnWidth >= 0 ? columnWidth : imageWidth;

        auto* surface = Surface_14D40B3B0;
        int w, h;
        self->GetSize(w, h);
        surface->methods->Outline(surface, edge, 0, edge, h);
    }
}
} // namespace src_m12

// --- Merged from zqsp_paintrow.cpp ---
namespace src_m13 {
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
        void* gap[6];
        void (*GetAbsPos)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Surface
{
    struct Methods
    {
        void* pad[13];
        void (*SetColor)(Surface*, u32);
        void* gap[2];
        void (*FillRect)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x810 - 0x8];
        int (*Count)(Panel*, int);
        byte pad818[0x828 - 0x818];
        int (*Flags)(Panel*, int, int);
        byte pad830[0x838 - 0x830];
        Panel* (*GetChild)(Panel*, int);
    }* methods;
    byte pad[0x310 - 8];
    int absX, absY;
    int reserved;
    int id;
    u32 color;
    Panel* owner;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetAbsPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetAbsPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE int Width() { int w, h; GetSize(w, h); return w; }
};
extern "C" void BasePaint_1404ABBC0(Panel*);
}

// @decomp va=0x1404e63b0 symbol=PaintRow_1404E63B0 status=cleaned name=PaintRow subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintRow_1404E63B0(Panel* self)
{
    BasePaint_1404ABBC0(self);
    int x, y, w, h;
    self->GetPos(x, y);
    self->GetSize(w, h);
    y = h - 2;
    Surface_14D40B3B0->methods->SetColor(Surface_14D40B3B0, self->color);
    auto* surface = Surface_14D40B3B0;
    surface->methods->FillRect(surface, 1, y, self->Width() - 2, y + 1);

    int count = self->owner->methods->Count(self->owner, self->id);
    for (int i = 0; i < count; ++i)
    {
        auto* child = self->methods->GetChild(self, i);
        if (child && !(self->owner->methods->Flags(self->owner, self->id, i) & 1))
        {
            int ax, ay;
            self->GetAbsPos(ax, ay);
            child->absX = ax;
            child->absY = ay;
        }
    }
}
} // namespace src_m13

// --- Merged from zqsp_panelkeys.cpp ---
namespace src_m14 {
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
extern "C" int Normalize_1402298B0(int);
extern "C" int Navigation_14D410874;
struct Panel
{
    void** methods;
    byte pad[0x16 - 8];
    bool forward;
    byte gap[0x108 - 0x17];
    byte flags;
};
extern "C" Object* Input_14D40B3B8;
extern "C" Object* System_14D40B350;
extern "C" Object Pool_141F105C0;
extern "C" void* Context_14D4108C0;
extern "C" bool Pending_14D410873;
extern "C" bool Released_14D410872;
extern "C" void* NewMessage_140472FB0(void*, const char*, const char*, int);
extern "C" void Forward_1404C4FB0(Panel*, void*);

template<int Method>
static FORCEINLINE bool MoveFocus(Panel* self, int key)
{
    if ((key < 115 || key > 308) && !Context_14D4108C0)
    {
        Context_14D4108C0 = Call<0x40, void*>(System_14D40B350);
        Call<0x58, void>(System_14D40B350, Context_14D4108C0, nullptr);
        Call<0x228, void>(Surface_14D40B3B0, true);
    }
    Pending_14D410873 = true;
    if (!Navigation_14D410874 && Call<Method, Panel*>(self))
    {
        Navigation_14D410874 = 1;
        Call<0x338, void>(Surface_14D40B3B0, "Menu.Focus");
        return true;
    }
    return false;
}

}

// @decomp va=0x1404c72b0 symbol=PanelKey_1404C72B0 status=cleaned name=Panel::OnKeyCodePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PanelKey_1404C72B0(Panel* self, int key)
{
    bool ctrl = Call<0x90, bool>(Input_14D40B3B8, 83) || Call<0x90, bool>(Input_14D40B3B8, 84);
    if ((self->flags & 8) && !ctrl)
    {
        switch (Normalize_1402298B0(key))
        {
        case 88: case 243:
            if (MoveFocus<0x5b8>(self, key))
                goto forward;
            break;
        case 90: case 245:
            if (MoveFocus<0x5c0>(self, key))
                goto forward;
            break;
        case 89: case 246:
            if (MoveFocus<0x5c8>(self, key))
                goto forward;
            break;
        case 91: case 244:
            if (MoveFocus<0x5d0>(self, key))
                goto forward;
            break;
        case 259: case 260: case 261: case 262:
            if (Pending_14D410873)
            {
                if (Call<0x230, bool>(self) && Call<0x610, bool>(self) && !Call<0x920, bool>(self))
                    Call<0x900, void>(self);
                Released_14D410872 = true;
                Pending_14D410873 = false;
            }
            break;
        }
        if (!self->forward)
            return;
    }
forward:
    void* memory = Call<8, void*>(&Pool_141F105C0, 80);
    auto* message = memory ? NewMessage_140472FB0(memory, "KeyCodePressed", "code", key) : nullptr;
    Forward_1404C4FB0(self, message);
}
} // namespace src_m14

// --- Merged from zqsp_polygon.cpp ---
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
struct Vertex { float x, y, u, v; };
struct Point { int x, y; };
struct Window { void* hwnd; void* dc; };
struct Surface { void** methods; byte pad[0x50]; Object* window; };
extern "C"
{
extern Object* Allocator_14D40B538;
Object* InitMemory_140462930();
extern u32 (*GetTextColor_1412961B0)(void*);
extern u32 (*GetBkColor_141296168)(void*);
extern void* (*CreateSolidBrush_141296268)(u32);
extern void* (*SelectObject_141296230)(void*, void*);
extern int (*Polygon_1412961A8)(void*, Point*, int);
extern int (*DeleteObject_141296260)(void*);
}

static FORCEINLINE Object* Memory()
{
    Object* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = InitMemory_140462930();
    return allocator;
}
static FORCEINLINE void SetColor(Surface* self, u32 color)
{
    Call<0xc8, void>(self, int(byte(color)), int(u16(color) >> 8), int(byte(color >> 16)), 255);
}
}

// @decomp va=0x140514390 symbol=Polygon_140514390 status=cleaned name=Surface::DrawTexturedPolygon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Polygon_140514390(Surface* self, int count, const Vertex* vertices)
{
    void* dc = Call<0x10, Window*>(self->window)->dc;
    Point* points = Call<8, Point*>(Memory(), sizeof(Point) * count);
    if (points)
    {
        for (int i = 0; i < count; ++i)
        {
            points[i].x = int(vertices[i].x);
            points[i].y = int(vertices[i].y);
        }
        u32 text = GetTextColor_1412961B0(dc);
        u32 background = GetBkColor_141296168(dc);
        SetColor(self, background);
        void* brush = CreateSolidBrush_141296268(background);
        void* previous = SelectObject_141296230(dc, brush);
        Polygon_1412961A8(dc, points, count);
        SelectObject_141296230(dc, previous);
        DeleteObject_141296260(brush);
        Call<0x28, void>(Memory(), points);
        SetColor(self, text);
    }
}
} // namespace src_m15

// --- Merged from zqsp_postmessage.cpp ---
namespace src_m16 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Message
{
    void* data;
    u64 target, sender;
    float time;
    int serial;
};
struct List
{
    struct Node
    {
        Message message;
        u16 prev, next;
    };
    Node* nodes;
    u16 capacity;
    byte pad[14];
    u16 head, tail, firstFree, count, allocated, last;
    Node* elements;

};
struct Queue
{
    Message* data;
    byte pad[16];
    int count;
};
struct CVGui
{
    byte pad[0x58];
    int serial;
    u32 flags;
    int blocked;
    byte pad64[0x5c];
    List primary, secondary;
    Queue delayed;
    byte pad2[0x40];
    void* lock;
};
extern "C"
{
extern void (*Enter_1412969C0)(void*);
extern void (*Leave_1412969B0)(void*);
extern Object Pool_141F105C0;
void Destroy_140473210(void*);
extern Object Panels_1641E5740;
extern Object Time_141F0AD10;
void Queue_14052D950(Queue*, const Message*);
u16 Alloc_14052F030(List*);
void Warning_140464C60(const char*, ...);
}
static FORCEINLINE void Delete(void* data)
{
    if (data)
    {
        Destroy_140473210(data);
        Call<0x10, void>(&Pool_141F105C0, data);
    }
}

static DECOMP_NOINLINE void Unlink_14052EF90(List* list, u16 index)
{
    if (index >= list->capacity || index > list->last)
        return;
    auto& node = list->nodes[index];
    if (node.prev == index)
        return;
    if (node.prev != 0xffff)
        list->nodes[node.prev].next = node.next;
    else
        list->head = node.next;
    if (node.next != 0xffff)
        list->nodes[node.next].prev = node.prev;
    else
        list->tail = node.prev;
    node.next = node.prev = index;
    --list->count;
}

static FORCEINLINE void Append(List& list, const Message& message)
{
    u16 index = Alloc_14052F030(&list);
    if (index == 0xffff)
        return;
    Unlink_14052EF90(&list, index);
    auto& node = list.nodes[index];
    node.next = 0xffff;
    u16 tail = list.tail;
    node.prev = tail;
    list.tail = index;
    if (tail == 0xffff)
        list.head = index;
    else
        list.nodes[tail].next = index;
    ++list.count;
    Message copy = message;
    list.nodes[index].message = copy;
}
}

// @decomp va=0x140529310 symbol=PostMessage_140529310 status=cleaned name=CVGui::PostMessage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PostMessage_140529310(CVGui* self, void* panel, void* data, void* sender, float delay)
{
    if (self->blocked > 0)
    {
        Delete(data);
        return;
    }
    if (!panel)
    {
        Delete(data);
        return;
    }
    if (self->lock)
        Enter_1412969C0(self->lock);

    Message item;
    item.target = panel != reinterpret_cast<void*>(-1) ? Call<0x90, u64>(&Panels_1641E5740, panel) : 0xffffffffu;
    item.data = data;
    item.sender = Call<0x90, u64>(&Panels_1641E5740, sender);
    item.time = 0;
    item.serial = self->serial++;
    if (delay > 0)
    {
        item.time = float(Call<0x30, int>(&Time_141F0AD10)) + delay * 1000.0f;
        Queue_14052D950(&self->delayed, &item);
    }
    else if (self->flags & 4)
        Append(self->secondary, item);
    else
    {
        if (self->primary.count == 0xffff)
            Warning_140464C60("vgui message queue overflowed. This is frequently caused script errors coming from an infinite loop in script.\n");
        Append(self->primary, item);
    }
    if (self->lock)
        Leave_1412969B0(self->lock);
}
} // namespace src_m16

// --- Merged from zqsp_roundframe.cpp ---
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
extern "C" Object* Surface_14D40B3B0;
struct Frame
{
    void** methods;
    byte pad[0x214 - 8];
    int topLeft, gap1, topRight, gap2, bottomRight, gap3, bottomLeft;
    byte mask;
};
struct Color { byte r, g, b, a; };

static FORCEINLINE void Rect(int x0, int y0, int x1, int y1)
{
    Call<0x80, void>(Surface_14D40B3B0, x0, y0, x1, y1);
}
static FORCEINLINE void Texture(int index)
{
    Call<0x158, void>(Surface_14D40B3B0, index);
}
static FORCEINLINE void Textured(int x0, int y0, int x1, int y1)
{
    Call<0x168, void>(Surface_14D40B3B0, x0, y0, x1, y1);
}
}

// @decomp va=0x1404cf6a0 symbol=RoundFrame_1404CF6A0 status=cleaned name=Panel::DrawRoundedBox subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RoundFrame_1404CF6A0(Frame* self, int x, int y, int w, int h,
    Color color, float alpha, bool hollow, bool rounded)
{
    if (rounded && (self->topLeft == -1 || self->topRight == -1 ||
        self->bottomRight == -1 || self->bottomLeft == -1))
        return;
    color.a = byte(int(color.a * alpha));
    int dx, dy;
    if (rounded)
        Call<0x5a8, void>(self, &dx, &dy);
    else
        dy = dx = 0;
    Call<0x68, void>(Surface_14D40B3B0, color);
    Rect(x + dx, y, x + w - dx, y + dy);
    if (!hollow)
        Rect(x, y + dy, x + w, y + h - dy);
    else
    {
        Rect(x, y + dy, x + dx, y + h - dy);
        Rect(x + w - dx, y + dy, x + w, y + h - dy);
    }
    Rect(x + dx, y + h - dy, x + w - dx, y + h);

    if (rounded && (self->mask & 1))
    {
        Texture(self->topLeft);
        Textured(x, y, x + dx, y + dy);
    }
    else
        Rect(x, y, x + dx, y + dy);

    if (rounded && (self->mask & 2))
    {
        Texture(self->topRight);
        Textured(x + w - dx, y, x + w, y + dy);
    }
    else
        Rect(x + w - dx, y, x + w, y + dy);

    if (rounded && (self->mask & 4))
    {
        Texture(self->bottomLeft);
        Textured(x, y + h - dy, x + dx, y + h);
    }
    else
        Rect(x, y + h - dy, x + dx, y + h);

    if (rounded && (self->mask & 8))
    {
        Texture(self->bottomRight);
        Textured(x + w - dx, y + h - dy, x + w, y + h);
    }
    else
        Rect(x + w - dx, y + h - dy, x + w, y + h);
}
} // namespace src_m17

// --- Merged from zqsp_scrollbar.cpp ---
namespace src_m18 {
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
        byte pad138[0x240 - 0x138];
        void (*InvalidateLayout)(Panel*, bool, bool);
        byte pad248[0x288 - 0x248];
        void (*GetSize)(Panel*, int&, int&);
        byte pad290[0x788 - 0x290];
        bool (*IsVertical)(Panel*);
        byte pad790[0x7d0 - 0x790];
        bool (*IsScrollBarVisible)(Panel*);
        byte pad7D8[0x7f0 - 0x7d8];
        void (*SetButtonsVisible)(Panel*, bool);
        byte pad7F8[0x828 - 0x7f8];
        void (*Update)(Panel*);
    }* methods;
    byte pad[0x280 - 8];
    Panel* first;
    Panel* second;
    Panel* slider;
    byte gap[0x2a2 - 0x298];
    bool autoButtons;
    byte reserved;
    bool autoVisible;
    byte padding[3];
    Panel* firstImage;
    Panel* sliderImage;
    Panel* secondImage;
    Panel* thumb;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetBounds(int& x, int& y, int& w, int& h)
    {
        GetPos(x, y);
        GetSize(w, h);
    }
};
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" void Layout_1404C91E0(Panel*);
}

// @decomp va=0x1404e4380 symbol=PerformLayout_1404E4380 status=cleaned name=ScrollBar_PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404E4380(Panel* self)
{
    if (self->slider)
    {
        int w, h;
        self->methods->GetSize(self, w, h);
        if (self->slider->methods->IsVertical(self->slider))
        {
            SetBounds_1404C3930(self->slider, 0, w, w, h - 2 * w + 1);
            SetBounds_1404C3930(self->first, 0, 0, w, w);
            SetBounds_1404C3930(self->second, 0, h - w, w, w);
        }
        else
        {
            SetBounds_1404C3930(self->slider, h, 0, w - 2 * h + 1, h);
            SetBounds_1404C3930(self->first, 0, 0, h, h);
            SetBounds_1404C3930(self->second, w - h, 0, h, h);
        }

        int x, y;
        if (self->firstImage)
        {
            self->first->GetBounds(x, y, w, h);
            SetBounds_1404C3930(self->firstImage, x, y, w, h);
        }
        if (self->secondImage)
        {
            self->second->GetBounds(x, y, w, h);
            SetBounds_1404C3930(self->secondImage, x, y, w, h);
        }
        if (self->sliderImage)
        {
            self->slider->GetBounds(x, y, w, h);
            SetBounds_1404C3930(self->sliderImage, x, y, w, h);
        }
        if (self->thumb)
            SetBounds_1404C3930(self->thumb, 0, w, w, w);
        self->slider->methods->InvalidateLayout(self->slider, false, false);
        self->methods->Update(self);
    }
    if (self->autoButtons)
        self->methods->SetButtonsVisible(self, self->slider->methods->IsScrollBarVisible(self->slider));
    if (self->autoVisible)
        self->methods->SetVisible(self, self->slider->methods->IsScrollBarVisible(self->slider));
    Layout_1404C91E0(self);
}
} // namespace src_m18

// --- Merged from zqsp_sliderkeys.cpp ---
namespace src_m19 {
namespace
{
struct Panel
{
    struct Methods
    {
        byte pad0[0x778 - 0x0];
        void (*SetValue)(Panel*, int, bool);
        int (*Value)(Panel*);
        byte pad788[0x790 - 0x788];
        void (*Range)(Panel*, int&, int&);
    }* methods;
    byte pad[0x2e8 - 8];
    int steps;
};
extern "C" void BaseKey_1404C76A0(Panel*, int);
}

// @decomp va=0x1404ede10 symbol=SliderKey_1404EDE10 status=cleaned name=Slider::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SliderKey_1404EDE10(Panel* self, int key)
{
    int value;
    switch (key)
    {
    case 89:
    case 90:
        value = self->methods->Value(self);
        self->methods->SetValue(self, value - 1, true);
        return;
    case 88:
    case 91:
        value = self->methods->Value(self);
        self->methods->SetValue(self, value + 1, true);
        return;
    case 77:
    {
        int low, high;
        self->methods->Range(self, low, high);
        float page = (float(high) - float(low)) / float(self->steps);
        value = self->methods->Value(self);
        self->methods->SetValue(self, value - int(page), true);
        return;
    }
    case 76:
    {
        int low, high;
        self->methods->Range(self, low, high);
        float page = (float(high) - float(low)) / float(self->steps);
        value = self->methods->Value(self);
        self->methods->SetValue(self, value + int(page), true);
        return;
    }
    case 74:
    {
        int low, high;
        self->methods->Range(self, low, high);
        self->methods->SetValue(self, low, true);
        return;
    }
    case 75:
    {
        int low, high;
        self->methods->Range(self, low, high);
        self->methods->SetValue(self, high, true);
        return;
    }
    default:
        BaseKey_1404C76A0(self, key);
        return;
    }
}
} // namespace src_m19

// --- Merged from zqsp_trayicon.cpp ---
namespace src_m20 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Window
{
    void* hwnd;
    byte pad[0x68];
    void* icon;
};
struct Surface
{
    byte pad[0x50];
    void* listener;
    Object* panel;
    int image;
};
struct Entry
{
    byte pad[8];
    void* bitmap;
    byte pad10[16];
    void* icon;
    int width, height;
    byte pad30[16];
    const char* path;
};
struct Info
{
    int icon, x, y;
    void* mask;
    void* color;
};
struct Notification
{
    u32 size;
    void* hwnd;
    u32 id, flags, callback;
    void* icon;
    char tip[128];
    byte tail[0x210 - 0x28 - 128];
};
extern "C"
{
Entry* Find_140513550(Surface*, int);
int Format_14047CBE0(char*, size_t, const char*, ...);
char* Copy_1411BD6D0(char*, const char*, size_t);
void* Clear_14119FFD0(void*, int, size_t);
extern int (*ShellNotify_141296A58)(u32, Notification*);
extern void* (*LoadImage_141296CA0)(void*, const char*, u32, int, int, u32);
extern void* (*CreateBitmap_1412961D0)(int, int, u32, u32, const void*);
extern void* (*CreateIconIndirect_141296BA8)(Info*);
extern int (*DeleteObject_141296260)(void*);
}
}

// @decomp va=0x1405151f0 symbol=TrayIcon_1405151F0 status=cleaned name=Surface::SetNotifyIcon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TrayIcon_1405151F0(Surface* self, Object* panel, int image, void* listener, const char* text)
{
    while (panel && !Call<0x10, Window*>(panel))
        panel = Call<0x168, Object*>(panel);
    if (!panel)
        return;
    const char* tooltip = text ? text : "";
    if (self->image == image && self->listener == listener && Call<0x10, Window*>(panel)->icon)
    {
        Notification update;
        update.size = sizeof(update);
        update.hwnd = Call<0x10, Window*>(panel)->hwnd;
        update.id = 1;
        update.flags = 4;
        update.callback = 0x401;
        update.icon = Call<0x10, Window*>(panel)->icon;
        Clear_14119FFD0(update.tip, 0, sizeof(update) - offsetof(Notification, tip));
        Copy_1411BD6D0(update.tip, tooltip, 63);
        update.tip[63] = 0;
        ShellNotify_141296A58(1, &update);
        return;
    }
    self->image = image;
    self->listener = listener;
    u32 action;
    if (!image)
    {
        action = 2;
        Call<0x10, Window*>(panel)->icon = nullptr;
    }
    else
    {
        action = Call<0x10, Window*>(panel)->icon != nullptr;
        auto* entry = Find_140513550(self, image);
        if (!entry->icon)
        {
            Call<0x10, Window*>(self->panel);
            char path[256];
            Format_14047CBE0(path, sizeof(path), "%s.ico", entry->path);
            entry->icon = LoadImage_141296CA0(nullptr, path, 1, 16, 16, 0x50);
            int width, height;
            if (!entry->icon && (width = entry->width) <= 32 && (height = entry->height) <= 32)
            {
                byte bits[128];
                Clear_14119FFD0(bits, 0, sizeof(bits));
                auto* mask = CreateBitmap_1412961D0(width, height, 1, 1, bits);
                Info info = {1, 8, 8, mask, entry->bitmap};
                entry->icon = CreateIconIndirect_141296BA8(&info);
                DeleteObject_141296260(mask);
            }
        }
        Call<0x10, Window*>(panel)->icon = entry->icon;
    }

    Notification data;
    data.size = sizeof(data);
    data.hwnd = Call<0x10, Window*>(panel)->hwnd;
    data.id = 1;
    data.flags = 7;
    data.callback = 0x401;
    data.icon = Call<0x10, Window*>(panel)->icon;
    Clear_14119FFD0(data.tip, 0, sizeof(data) - offsetof(Notification, tip));
    Copy_1411BD6D0(data.tip, tooltip, 63);
    data.tip[63] = 0;
    ShellNotify_141296A58(action, &data);
}
} // namespace src_m20

// --- Merged from zqsp_treeheaders.cpp ---
namespace src_m21 {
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

struct Surface
{
    struct Methods
    {
        byte pad[0x70];
        void (*Color)(Surface*, int, int, int, int);
        void* slot;
        void (*Fill)(Surface*, int, int, int, int);
        byte gap[0xb0 - 0x88];
        void (*SetFont)(Surface*, int);
        byte gap2[0x10];
        void (*TextColor)(Surface*, int, int, int, int);
        void (*TextPos)(Surface*, int, int);
        byte gap3[0xf0 - 0xd8];
        void (*Print)(Surface*, const wchar_t*, s64);
        byte gap4[0x2e8 - 0xf8];
        void (*Measure)(Surface*, int, const wchar_t*, int&, int&);
    }* methods;
};
struct Localize
{
    struct Methods
    {
        byte pad[0x68];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Column
{
    u16 name;
    byte pad[14];
    int flags;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x7b8 - 0x8];
        void (*CellBounds)(Panel*, int, int, int&, int&, int&, int&);
    }* methods;
    byte pad[0x288 - 8];
    Column* columns;
    s64 capacity, growth;
    int count;
    int spacing;
    int font;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
};
extern "C" Localize* Localize_14D40B388;
extern "C" Surface* Surface_14D40B3B0;
extern "C" void InitSymbols_14047FDC0();
extern "C" void* Symbols_14D40E7D0;
extern "C" const char* Lookup_14033D690(void*, const u16*);
}

// @decomp va=0x14050b230 symbol=PaintTreeHeaders_14050B230 status=cleaned name=TreeList::PaintHeaders subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintTreeHeaders_14050B230(Panel* self)
{
    int width;
    {
        int w, h;
        self->GetSize(w, h);
        width = w;
    }
    for (int i = 0; i < self->count; ++i)
    {
        int left, top, right, bottom;
        self->methods->CellBounds(self, i, -1, left, top, right, bottom);
        if (left >= width)
            continue;

        Surface_14D40B3B0->methods->Color(Surface_14D40B3B0, 0, 0, 0, 255);
        Surface_14D40B3B0->methods->Fill(Surface_14D40B3B0, left, top, right, bottom);
        Surface_14D40B3B0->methods->TextColor(Surface_14D40B3B0, 255, 255, 255, 255);
        u16 id = self->columns[i].name;
        InitSymbols_14047FDC0();
        const char* name = Lookup_14033D690(Symbols_14D40E7D0, &id);
        wchar_t text[1024];
        Localize_14D40B388->methods->Convert(Localize_14D40B388, name, text, sizeof(text));
        int textWidth, textHeight;
        Surface_14D40B3B0->methods->Measure(Surface_14D40B3B0, self->font, text, textWidth, textHeight);
        Surface_14D40B3B0->methods->SetFont(Surface_14D40B3B0, self->font);
        if (self->columns[i].flags & 1)
            Surface_14D40B3B0->methods->TextPos(Surface_14D40B3B0, left, (top + bottom) / 2);
        else
        {
            int clipped = right < width ? right : width;
            Surface_14D40B3B0->methods->TextPos(Surface_14D40B3B0,
                (left + clipped) / 2 - textWidth / 2, (top + bottom) / 2 - textHeight / 2);
        }
        Surface_14D40B3B0->methods->Print(Surface_14D40B3B0, text, int(strlen(name)));
    }
}
} // namespace src_m21

// --- Merged from zqsp_treekeys.cpp ---
namespace src_m22 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Node;
struct Slot
{
    Node* node;
    int prev, next;
};
struct Tree
{
    void** methods;
    byte pad[0x280 - 8];
    Slot* slots;
    unsigned capacity;
    byte gap[0x2ac - 0x28c];
    int last;
};
struct Node
{
    void** methods;
    byte pad[0x27c - 8];
    int id;
    int parent;
    byte spare[12];
    Node** children;
    byte gap[16];
    int count;
    int reserved;
    bool expanded;
    byte padding[0x2c8 - 0x2b1];
    void* marker;
    byte rest[16];
    Tree* tree;
    int item;
    byte flags;
};
extern "C" Object* Input_14D40B3B8;
extern "C" void BaseKey_1404C76A0(Node*, int);
extern "C" void SetExpanded_140505A20(Node*, bool);
extern "C" void SetMarker_1404FEE10(void*, const char*, int, int);
extern "C" void Update_140505C90(Node*);
extern "C" void Next_140506180(Node*, Node*);

static DECOMP_NOINLINE Node* Parent_1405058A0(Node* self)
{
    Tree* tree = self->tree;
    int id = self->parent;
    if (unsigned(id) >= tree->capacity || id > tree->last)
        return nullptr;
    Slot& slot = tree->slots[id];
    if (slot.prev == id && slot.next != id)
        return nullptr;
    return tree->slots[id].node;
}

static FORCEINLINE bool Down(int code)
{
    return Call<0x90, bool>(Input_14D40B3B8, code);
}
}

// @decomp va=0x140506890 symbol=TreeKey_140506890 status=cleaned name=TreeViewItem::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeKey_140506890(Node* self, int key)
{
    switch (key)
    {
    case 89:
        if (self->expanded && self->count > 0)
            SetExpanded_140505A20(self, false);
        else if (Parent_1405058A0(self))
        {
            Tree* tree = self->tree;
            auto** methods = tree->methods;
            using Select = void (*)(Tree*, int, bool, bool, bool);
            reinterpret_cast<Select>(methods[0x7e0/8])(tree, Parent_1405058A0(self)->id, true, true, true);
        }
        break;
    case 91:
        if (!self->expanded)
        {
            self->expanded = true;
            if (self->count < 1)
            {
                Call<0x938, void>(self->tree, self->id);
                if (self->count < 1)
                {
                    self->flags &= ~1;
                    self->expanded = false;
                    Call<0x240, void>(self->tree, false, false);
                    return;
                }
            }
            SetMarker_1404FEE10(self->marker, "-", 0, 0);
            Update_140505C90(self);
            Call<0x240, void>(self->tree, false, false);
        }
        else if (self->count > 0)
            Call<0x7e0, void>(self->tree, self->children[0]->id, true, true, true);
        break;
    case 88:
        if (Parent_1405058A0(self))
        {
            Node* parent = Parent_1405058A0(self);
            int i = 0;
            while (i < parent->count && parent->children[i] != self)
                ++i;
            if (i == parent->count)
                return;
            if (!i)
                Call<0x7e0, void>(parent->tree, parent->id, true, true, true);
            else
            {
                Node* previous = parent->children[i - 1];
                while (previous->expanded && previous->count > 0)
                    previous = previous->children[previous->count - 1];
                Call<0x7e0, void>(parent->tree, previous->id, true, true, true);
            }
        }
        break;
    case 90:
        if (self->count > 0 && self->expanded)
            Call<0x7e0, void>(self->tree, self->children[0]->id, true, true, true);
        else if (Parent_1405058A0(self))
            Next_140506180(Parent_1405058A0(self), self);
        break;
    case 65:
    {
        bool shift = Down(79) || Down(80);
        bool ctrl = Down(83) || Down(84);
        bool alt = Down(81) || Down(82);
        if (shift)
            Call<0x788, void>(self, !ctrl);
        else if (alt)
            Call<0x790, void>(self, !ctrl);
        else
            Call<0x780, void>(self, !ctrl);
        break;
    }
    case 19:
        Call<0x780, void>(self, true);
        break;
    case 31:
        Call<0x788, void>(self, true);
        break;
    case 25:
        Call<0x790, void>(self, true);
        break;
    case 70:
        if (Call<0x810, int>(self->tree) > 0)
            Call<0x7d8, void>(self->tree);
        else
            BaseKey_1404C76A0(self, key);
        break;
    case 11:
        if (Down(83) || Down(84))
            Call<0x7f0, void>(self->tree);
        else
            BaseKey_1404C76A0(self, key);
        break;
    default:
        BaseKey_1404C76A0(self, key);
        break;
    }
}
} // namespace src_m22

// --- Merged from zqsp_treelist.cpp ---
namespace src_m23 {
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

struct Allocator
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Column
{
    int id, width, left, right, flags;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x780 - 0x8];
        int (*GetRoot)(Panel*);
        byte pad788[0x7b8 - 0x788];
        void (*CellBounds)(Panel*, int, int, int&, int&, int&, int&);
        byte pad7C0[0x7d0 - 0x7c0];
        int (*ScrollWidth)(Panel*);
    }* methods;
    byte pad[0x280 - 8];
    Panel* tree;
    Column* columns;
    s64 capacity;
    s64 growth;
    int count;
    byte reserved[8];
    int header;
    int* rows;
    s64 rowCapacity;
    s64 rowGrowth;
    int rowCount;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
};
extern "C" void AddVisibleRows_14050B010(Panel*, int);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" void BaseLayout_1404C91E0(Panel*);
}

// @decomp va=0x14050ae00 symbol=TreeListLayout_14050AE00 status=cleaned name=TreeList::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeListLayout_14050AE00(Panel* self)
{
    self->rowCount = 0;
    if (self->rowGrowth >= 0)
    {
        if (self->rows)
        {
            auto* allocator = Memory_14D40B538;
            auto* rows = self->rows;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                rows = self->rows;
                Memory_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, rows);
            self->rows = nullptr;
        }
        self->rowCapacity = 0;
    }

    if (self->tree && self->tree->methods->GetRoot(self->tree) != -1)
        AddVisibleRows_14050B010(self, self->tree->methods->GetRoot(self->tree));
    int width;
    {
        int w, h;
        self->GetSize(w, h);
        unsigned saved;
        _addcarry_u32(0, w, 0, &saved);
        width = saved;
    }
    width -= self->methods->ScrollWidth(self);
    int x = 0;
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        self->columns[i].left = x + 1;
        int columnWidth = self->columns[i].width;
        if (i == count - 1)
        {
            unsigned result;
            _subborrow_u32(0, _mm_cvtsi128_si32(_mm_cvtsi32_si128(width - 1)) - x, 2, &result);
            columnWidth = int(result);
        }
        self->columns[i].right = x + columnWidth - 2;
        x += columnWidth;
    }

    if (self->tree && self->count > 0)
    {
        int left, top, right, bottom;
        self->methods->CellBounds(self, 0, -1, left, top, right, bottom);
        top = self->header;
        int width2, height2;
        self->GetSize(width2, height2);
        SetBounds_1404C3930(self->tree, left, top, right - left, height2 - top);
    }
    BaseLayout_1404C91E0(self);
}
} // namespace src_m23
