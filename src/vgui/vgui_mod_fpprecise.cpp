// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqsl_clippoly.cpp ---
namespace src_m0 {
namespace {
struct Vertex {
    float x, y, z;
    union { u32 rgba; byte channels[4]; };
    float u, v;
    FORCEINLINE Vertex& operator=(const Vertex& src) {
        x = src.x;
        y = src.y;
        z = src.z;
        rgba = src.rgba;
        _ReadWriteBarrier();
        u = src.u;
        v = src.v;
        return *this;
    }
};
struct Batch {
    byte pad[0x14];
    u32 size;
    byte spare[0x2d0 - 0x18];
    Vertex* data;
    u64 reserved;
    u32 capacity;
    FORCEINLINE bool append(const Vertex& src) {
        if (size == capacity)
            return false;
        data[size] = src;
        ++size;
        return true;
    }
};
struct Range { u32 start, count; };
}

// @decomp va=0x140540030 symbol=ClipPolygon_140540030 status=cleaned name=ClipPolygon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClipPolygon_140540030(Batch* batch, float nx, float ny, float plane,
    const Vertex* input, u32 count, Range* out)
{
    // The polygon is nonempty. Start with its closing edge.
    u32 first = batch->size;
    const Vertex* prev = &input[count - 1];
    float d0 = nx * prev->x + ny * prev->y - plane;
    bool in0 = d0 > 0;
    for (u32 i = 0; i != count; ++i) {
        const Vertex* cur = &input[i];
        float d1 = nx * cur->x + ny * cur->y - plane;
        bool in1 = d1 > 0;
        if (in1 != in0) {
            float t = -(d0 / (d1 - d0));
            Vertex v;
            v.x = prev->x + (cur->x - prev->x) * t;
            v.rgba = 0;
            v.y = prev->y + (cur->y - prev->y) * t;
            v.z = prev->z + (cur->z - prev->z) * t;
            v.u = prev->u + (cur->u - prev->u) * t;
            v.v = prev->v + (cur->v - prev->v) * t;
            int a = int(t * 256.0f);
            int b = 256 - a;
            for (int k = 0; k < 4; ++k)
                v.channels[k] = (cur->channels[k] * a + prev->channels[k] * b) >> 8;
            if (!batch->append(v))
                goto overflow;
        }
        if (in1 && !batch->append(*cur))
            goto overflow;
        prev = cur;
        d0 = d1;
        in0 = in1;
    }
    out->start = first;
    out->count = batch->size - first;
    return;
overflow:
    batch->size = first;
    out->start = first;
    out->count = 0;
}
} // namespace src_m0

// --- Merged from zqsp_drawpanel.cpp ---
namespace src_m1 {
namespace
{
struct Object { void** methods; };
struct Ref
{
    Object* self;
    FORCEINLINE Ref(Object* obj) : self(obj) {}
    FORCEINLINE void Release() { reinterpret_cast<void(*)(Object*)>(self->methods[1])(self); }
};
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Matrix
{
    float m[4][4];
};
struct Panel
{
    byte pad[0x40];
    Object* context;
};
struct Surface
{
    byte pad[0x18];
    int x, y;
    float scale;
    byte spare[4];
    int left, top, right, bottom;
    byte gap[0x124 - 0x38];
    int texture;
    byte rest[0x10140 - 0x128];
    byte flags;
};
extern "C" Object* Materials_14D40B320;
extern "C" bool Active_16721506F;
extern "C" bool Dirty_14D4108BE;
extern "C" void Prepare_140546650(Surface*, Panel*, int);
extern "C" void Multiply_1404329B0(const Matrix*, const Matrix*, Matrix*);
extern "C" void Flush_14053F1B0();
}

// @decomp va=0x14053e700 symbol=DrawPanel_14053E700 status=cleaned name=DrawPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawPanel_14053E700(Surface* self, Panel* panel, const Matrix* world,
                                                    int width, int height, float wide, float tall)
{
    Prepare_140546650(self, panel, 0);
    Ref render = Call<0x3f0, Object*>(Materials_14D40B320);
    Call<0x378, void>(render.self, true, false);
    self->flags |= 2;
    self->texture = -1;
    Active_16721506F = true;
    self->left = self->top = 0;
    self->right = width;
    self->bottom = height;

    {
        Matrix scale = {{
            {wide / width, 0, 0, 0},
            {0, -(tall / height), 0, 0},
            {0, 0, 1, 0},
            {0, 0, 0, 1}
        }};
        Matrix model;
        Multiply_1404329B0(world, &scale, &model);

        Ref context = Call<0x3f0, Object*>(Materials_14D40B320);
        Call<0x1b8, void>(context.self, 0, &model);
        Call<0x1a8, void>(context.self, 2);
        Call<0x1a8, void>(context.self, 1);
        self->x = self->y = 0;
        self->scale = 1.f;
        auto** methods = context.self->methods;
        Dirty_14D4108BE = true;
        reinterpret_cast<void(*)(Object*)>(methods[1])(context.self);
    }
    Call<0x28, void>(panel->context);
    Call<0x20, void>(panel->context, true, true, false);
    Flush_14053F1B0();
    Call<0x378, void>(render.self, false, true);
    self->flags &= ~2;
    render.Release();
}
} // namespace src_m1

// --- Merged from zqsp_linecenter.cpp ---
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
extern "C" Object* Surface_14D40B3B0;
template<class T> struct Vector
{
    T* items;
    s64 capacity, growth;
    int count, spare;
};
struct Text
{
    void** methods;
    byte pad[0x20 - 8];
    const wchar_t* text;
    byte data[12];
    int width;
    byte spare[0x50 - 0x38];
    byte flags;
    byte gap[7];
    Vector<const wchar_t*> breaks;
    Vector<int> offsets;
};
extern "C" wchar_t Upper_1411C33E8(wchar_t);
extern "C" int Append_140490020(Vector<int>*);
extern "C" void Grow_1401E9C50(Vector<int>*, s64);
}

// @decomp va=0x1405015c0 symbol=CenterLines_1405015C0 status=cleaned name=TextImage::RecalculateCenterWrapIndents subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CenterLines_1405015C0(Text* self)
{
    self->offsets.count = 0;
    _ReadWriteBarrier();
    if (!(self->flags & 4) || !self->text || !Call<0x138, int>(self))
        return;
    int font = Call<0x138, int>(self);
    int width, height;
    Call<0x60, void>(self, &width, &height);
    float line = 0.f;
    int next = 0;
    for (const wchar_t* p = self->text; *p; ++p)
    {
        wchar_t ch = *p;
        if (self->flags & 0x20)
            ch = Upper_1411C33E8(ch);
        if (ch == L'\r')
            continue;
        if (ch == L'\n')
        {
            int i = Append_140490020(&self->offsets);
            self->offsets.items[i] = int((self->width - line) * 0.5);
            line = 0.f;
            continue;
        }
        if (ch == L'&' && !(self->flags & 0x40))
        {
            if (p[1] != ch)
                continue;
            ++p;
        }
        if (next != self->breaks.count && p == self->breaks.items[next])
        {
            int i = Append_140490020(&self->offsets);
            self->offsets.items[i] = int((self->width - line) * 0.5);
            line = 0.f;
            ++next;
        }
        line += Call<0x2e0, int>(Surface_14D40B3B0, font, int(ch));
    }

    Vector<int>& offsets = self->offsets;
    int i = offsets.count;
    s64 grow = s64(i + 1) - offsets.capacity;
    if (grow > 0)
        Grow_1401E9C50(&offsets, grow);
    ++offsets.count;
    offsets.items[i] = int((self->width - line) * 0.5);
}
} // namespace src_m2

// --- Merged from zqsp_ninegrid.cpp ---
namespace src_m3 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Vertex
{
    float x, y, u, v;
};
struct Color { byte r, g, b, a; };
struct Border
{
    byte pad[0x2c];
    int edgeHeight, edgeWidth;
    int texture;
    float u, v;
    const char* name;
    bool reserved;
    Color color;
};
extern "C" Object* Surface_14D410958;
}

// @decomp va=0x1405224c0 symbol=DrawNineGrid_1405224C0 status=cleaned name=DrawNineGrid subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawNineGrid_1405224C0(Border* self, int, int y, int width, int height)
{
    if (!self->name || !self->name[0])
        return;
    Call<0x68, void>(Surface_14D410958, self->color);
    Call<0x158, void>(Surface_14D410958, self->texture);
    float v = 0.f;
    for (int row = 0; row < 3; ++row)
    {
        int x = 0;
        float u = 0.f;
        int h = self->edgeHeight;
        float dv;
        if (row == 0 || row == 2)
            dv = self->v;
        else
        {
            h = height - 2 * h;
            h = h >= 0 ? h : 0;
            double middle = 1.0 - 2.f * self->v;
            dv = float(middle > 0 ? middle : 0);
        }
        int col = 0;
        float bottom = float(y) + float(h);
        float v1 = v + dv;
        do
        {
            int w = self->edgeWidth;
            float du;
            if (col == 0 || col == 2)
                du = self->u;
            else
            {
                w = width - 2 * w;
                w = w >= 0 ? w : 0;
                double middle = 1.0 - 2.f * self->u;
                du = float(middle > 0 ? middle : 0);
            }
            float right = float(x) + float(w);
            float u1 = u + du;
            Vertex rect[4] = {
                {float(x), float(y), u, v},
                {right, float(y), u1, v},
                {right, bottom, u1, v1},
                {float(x), bottom, u, v1}
            };
            Call<0x408, void>(Surface_14D410958, 4, rect);
            x = int(right);
            u = u1;
        } while (++col < 3);
        y = int(bottom);
        v = v1;
    }
    Call<0x158, void>(Surface_14D410958, 0);
}
} // namespace src_m3

// --- Merged from zqui_animation_update.cpp ---
namespace src_m4 {
namespace
{
struct Panel;
struct Panels
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, id);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
struct Value { float x, y, z, w; };
struct Animation
{
    s64 target;
    u16 event, variable;
    bool started;
    Value from, to;
    int curve;
    float parameter, start, end;
    byte pad[8];
};
struct Controller
{
    byte pad[0x27c];
    float time;
    byte gap[32];
    Animation* data;
    s64 capacity, grow;
    int count;
};
struct Random
{
    struct Methods
    {
        void* gap[2];
        float (*Uniform)(Random*, float, float);
    }* methods;
};
extern "C" Random random_141739BF8;
extern "C" float Sqrt_141203A58(float);
extern "C" double Cos_141200A70(double);
extern "C" double Sin_141202DF0(double);
extern "C" Value* Read_1404887C0(Controller*, Value*, Animation*, Panel*, u16);
extern "C" void Write_140489000(Controller*, Animation*, Panel*, u16, const Value*);

static FORCEINLINE float Curve(float t, int curve, float parameter)
{
    const double pi = 3.141592653589793;
    switch (curve)
    {
    case 1:
        t *= t;
        break;
    case 2:
        t = Sqrt_141203A58(t);
        break;
    case 5:
        t = (3.f - 2.f * t) * (t * t);
        break;
    case 3:
        t = float(Cos_141200A70(2.f * t * pi * parameter) * 0.5 + 0.5);
        break;
    case 4:
        t = parameter > random_141739BF8.methods->Uniform(&random_141739BF8, 0.f, 1.f) ? 1.f : 0.f;
        break;
    case 6:
        if (t < .33f)
            t = float(1.0 - Sin_141202DF0(t * pi / .33f));
        else if (t < .67f)
            t = float((1.0 - Sin_141202DF0((t - .33f) * pi / .34f)) * 0.5 + 0.5);
        else
            t = float((1.0 - Sin_141202DF0((t - .67f) * pi / (1.f - .67f))) * .2f + .8f);
        break;
    }
    return t;
}
}

// @decomp va=0x140487110 symbol=Animation_Update_140487110 status=cleaned name=vgui::AnimationController::UpdateActiveAnimations subsys=vgui_and_input
extern "C" void Animation_Update_140487110(Controller* self, bool force)
{
    for (int i = 0; i < self->count; ++i)
    {
        Animation& anim = self->data[i];
        if (anim.start > self->time && !force)
            continue;
        if (Resolve(anim.target))
        {
            if (!anim.started && !force)
            {
                Value initial;
                anim.from = *Read_1404887C0(self, &initial, &anim, Resolve(anim.target), anim.variable);
                anim.started = true;
            }
            Value value;
            if (self->time >= anim.end || force)
            {
                value = anim.to;
            }
            else
            {
                float t = Curve((self->time - anim.start) / (anim.end - anim.start), anim.curve, anim.parameter);
                value = {
                    anim.from.x + (anim.to.x - anim.from.x) * t,
                    anim.from.y + (anim.to.y - anim.from.y) * t,
                    anim.from.z + (anim.to.z - anim.from.z) * t,
                    anim.from.w + (anim.to.w - anim.from.w) * t
                };
            }
            Write_140489000(self, &anim, Resolve(anim.target), anim.variable, &value);
            if (!(self->time >= anim.end || force))
                continue;
        }
        int n = self->count;
        s64 move = n - i - 1;
        if (move > 0)
        {
            memmove(&self->data[i], &self->data[i + 1], move * sizeof(Animation));
            n = self->count;
        }
        --i;
        self->count = n - 1;
    }
}
} // namespace src_m4

// --- Merged from zqui_drag_update.cpp ---
namespace src_m5 {
namespace {

struct Picks;
struct State
{
    bool enabled, pad, dragging, started;
    byte reserved[0x14];
    byte items[0x44];
    float delay;
    s64 target;
    int start;
    bool shown;
    s64 menu;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[36];
        void (*Delete)(Panel*, int);
        void (*Visible)(Panel*, bool);
        void* slots39[122];
        bool (*SetupMenu)(Panel*, Panel*, Picks*);
        void (*Hover)(Panel*, Picks*);
        void* slot163;
        State* (*Drag)(Panel*);
        void* slots165[11];
        int (*Cursor)(Panel*, void*);
        void* slots177[30];
        void (*Release)(Panel*);
        void (*Finish)(Panel*, bool, int, bool);
        void* slot209;
        void (*GetItems)(Panel*, Picks*);
        void* slots211[70];
        void (*Armed)(Panel*, bool);
        int (*Count)(Panel*);
        int (*Item)(Panel*, int);
    }* methods;
    byte padding[0x28];
    State* drag;
};
struct Surface
{
    struct Methods
    {
        void* slots[67];
        void (*SetCursor)(Surface*, int);
        void* slots68[42];
        void (*Popup)(Surface*, void*);
    }* methods;
};
struct Clock
{
    struct Methods
    {
        void* slots[6];
        int (*Millis)(Clock*);
    }* methods;
};
extern "C" Clock* clock_14D40B370;
struct Input {
    struct Methods {
        void* slots[8];
        void (*Cursor)(Input*, int&, int&);
        void* slots9[4];
        bool (*MouseDown)(Input*, int);
        void* slots14[4];
        bool (*KeyDown)(Input*, int);
    }* methods;
};
struct Picks {
    BufferCleanup::Buffer storage;
    int count;
    FORCEINLINE ~Picks()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[45];
        bool (*Visible)(PanelSystem*, void*);
        void* slots46[32];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" VGui* vgui_14D40B3C0;
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}


namespace
{
extern "C" Panel* Get_1404CDEA0(s64*);
extern "C" Panel* InitMenu_14050C1B0(void*, Panel*, const char*);
extern "C" void Assign_1404CDEF0(s64*, Panel*);
extern "C" void Position_1404C37E0(Panel*, int, int);
extern "C" void Mouse_1404C82D0(Panel*, bool, bool);
extern "C" void Select_140510DF0(Panel*, int);
extern "C" Panel* Item_14050EE60(Panel*, int);

static FORCEINLINE void* Allocate(size_t size)
{
    using namespace BufferCleanup;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    using Alloc = void* (*)(IMemAlloc*, size_t);
    return (*reinterpret_cast<Alloc**>(g_pMemAlloc))[1](g_pMemAlloc, size);
}
}

// @decomp va=0x1404C6A70 symbol=Drag_Update_1404C6A70 status=cleaned name=vgui::Panel::UpdateDrag subsys=vgui_and_input
extern "C" void Drag_Update_1404C6A70(Panel* self)
{
    if (!self->drag->enabled || !self->drag->dragging || !self->drag->started)
        return;
    if (input_14D40B3B8->methods->KeyDown(input_14D40B3B8, 70))
    {
        self->methods->Release(self);
        self->methods->Finish(self, true, -1, true);
        return;
    }
    if (!Resolve(self->drag->target))
        return;
    if (!input_14D40B3B8->methods->MouseDown(input_14D40B3B8, 108))
    {
        self->methods->Release(self);
        self->methods->Finish(self, true, -1, false);
        return;
    }

    auto target = Resolve(self->drag->target);
    auto surface = surface_14D40B3B0;
    surface->methods->SetCursor(surface, target->methods->Cursor(target, self->drag->items));
    if (self->drag->shown)
        return;
    auto state = reinterpret_cast<State*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self->drag)));
    float elapsed = (clock_14D40B370->methods->Millis(clock_14D40B370) - state->start) * 0.001f;
    target = Resolve(state->target);
    float delay = target->methods->Drag(target)->delay;
    if (delay != 0.0f && elapsed >= delay)
    {
        self->drag->shown = true;
        Picks picks;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage), _mm_setzero_si128());
        picks.storage.growSize = 0;
        picks.count = 0;
        self->methods->GetItems(self, &picks);
        int x, y;
        input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
        if (Resolve(self->drag->menu))
        {
            if (auto old = Resolve(self->drag->menu))
                old->methods->Delete(old, 1);
        }
        void* storage = Allocate(0x598);
        auto menu = storage ? InitMenu_14050C1B0(storage, Get_1404CDEA0(&self->drag->target), "DropContext") : nullptr;
        target = Resolve(self->drag->target);
        if (target->methods->SetupMenu(target, menu, &picks))
        {
            Assign_1404CDEF0(&self->drag->menu, menu);
            Position_1404C37E0(menu, x, y);
            menu->methods->Visible(menu, true);
            Mouse_1404C82D0(menu, true, false);
            surface = surface_14D40B3B0;
            surface->methods->Popup(surface, menu->methods->Handle(menu));
            if (menu->methods->Count(menu) > 0)
            {
                int id = menu->methods->Item(menu, 0);
                Select_140510DF0(menu, id);
                auto item = Item_14050EE60(menu, id);
                item->methods->Armed(item, true);
            }
        }
        else if (menu)
            menu->methods->Delete(menu, 1);
        target = Resolve(self->drag->target);
        target->methods->Hover(target, &picks);
    }
}
} // namespace src_m5

// --- Merged from zqui_frame_active.cpp ---
namespace src_m6 {
namespace {
struct Control
{
    struct Methods {
        void* pad[72];
        void (*Layout)(Control*, bool, bool);
        void* pad2[248];
        void (*Enable)(Control*, bool);
    }* methods;
};
struct Image
{
    struct Methods {
        void* pad[5];
        void (*SetColor)(Image*, unsigned);
    }* methods;
};
#pragma pack(push, 2)
struct Frame
{
    struct Methods {
        void* pad[66];
        void (*SetBackground)(Frame*, unsigned);
        void* pad2[216];
        void (*Activate)(Frame*);
    }* methods;
    byte pad[0x2da];
    unsigned active, inactive, activeBg, inactiveBg;
    byte pad2[6];
    Image* title;
    byte pad3[0x48];
    Control* buttons[4];
    Control* system;
    byte gap[8];
    float duration, transition;
    byte pad4[0x1c];
    byte flags, options;
};
#pragma pack(pop)
struct Controller;
extern "C" Controller* Controller_1404847A0();
extern "C" void Animate_140487870(Controller*, Frame*, const char*, unsigned, float, float, int, float);
extern "C" void SetActive_1404A37A0(Control*, bool);
static FORCEINLINE void Background(Frame* self, const unsigned& color)
{
    if (self->transition != 0 && !(self->options & 2)) {
        float duration = self->duration;
        Animate_140487870(Controller_1404847A0(), self, "BgColor", color, 0, duration, 0, 0);
    } else {
        self->methods->SetBackground(self, color);
    }
}
}

// @decomp va=0x1404a5640 symbol=Frame_Active_1404A5640 status=cleaned name=vgui::Frame::SetTitleBarActive subsys=vgui_and_input
extern "C" void Frame_Active_1404A5640(Frame* self, bool active)
{
    self->buttons[0]->methods->Enable(self->buttons[0], !active);
    self->buttons[1]->methods->Enable(self->buttons[1], !active);
    self->buttons[3]->methods->Enable(self->buttons[3], !active);
    self->buttons[2]->methods->Enable(self->buttons[2], !active);
    SetActive_1404A37A0(self->system, active);

    self->buttons[0]->methods->Layout(self->buttons[0], false, false);
    self->buttons[1]->methods->Layout(self->buttons[1], false, false);
    self->buttons[2]->methods->Layout(self->buttons[2], false, false);
    self->buttons[3]->methods->Layout(self->buttons[3], false, false);
    self->system->methods->Layout(self->system, false, false);
    auto title = self->title;
    auto methods = title->methods;
    if (active)
        methods->SetColor(title, self->active);
    else
        methods->SetColor(title, self->inactive);

    if (active) {
        Background(self, self->activeBg);
        if (self->flags & 8)
            self->methods->Activate(self);
    } else {
        Background(self, self->inactiveBg);
    }
}
} // namespace src_m6

// --- Merged from zqui_scroll_slider.cpp ---
namespace src_m7 {
// VGUI: constructs a vgui::ScrollBarSlider control and registers its default handlers.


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

union ParentOrSize { void* parent; int height; };
struct ScrollBarSlider;
struct Methods
{
    void* slots[5];
    void (*Repaint)(ScrollBarSlider*);
    void* slots2[75];
    void (*Size)(ScrollBarSlider*, int&, int&);
};
struct Color
{
    byte r, g, b, a;
    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Drag
{
    byte pad[0x78];
    bool enabled;
};
struct ScrollBarSlider
{
    Methods* methods;
    byte pad[0x28];
    Drag* drag;
    byte pad2[0x243];
    bool vertical, dragging, active;
    int thumb[2];
    byte pad3[0x10];
    int range[2];
    int value, window, offset, step;
    void* track;
    void* knob;
    void* border;
    Color colors[2];
};
extern "C" void Panel_Init_1404C1920(ScrollBarSlider*, void*, const char*);
extern "C" Methods g_Methods_14138B118;
extern "C" const char* ClassName_1404E50D0();
static bool g_MessagesRegistered_1696CCB44;
static bool g_AnimationsRegistered_1696CCB29;
static bool g_VariablesRegistered_1696CCB30;
}

// @decomp va=0x1404e50e0 symbol=ScrollBarSlider_Init_1404E50E0 status=cleaned name=ScrollBarSlider::ScrollBarSlider subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ScrollBarSlider* ScrollBarSlider_Init_1404E50E0(ScrollBarSlider* self, ParentOrSize owner, const char* name, bool vertical)
{
    Panel_Init_1404C1920(self, nullptr, name);
    self->methods = &g_Methods_14138B118;
    if (!g_MessagesRegistered_1696CCB44)
    {
        g_MessagesRegistered_1696CCB44 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB29)
    {
        g_AnimationsRegistered_1696CCB29 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB30)
    {
        g_VariablesRegistered_1696CCB30 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    *reinterpret_cast<unsigned*>(&self->colors[0]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[1]) = 0;
    self->dragging = false;
    self->active = false;
    self->vertical = vertical;
    self->range[1] = 0;
    self->value = 0;
    self->range[0] = 0;
    self->window = 0;
    self->offset = 0;
    self->track = nullptr;
    self->knob = nullptr;
    self->border = nullptr;
    union { int wide; Color white; };
    int& tall = owner.height;
    self->methods->Size(self, wide, tall);
    int width = wide - 1;
    int height = tall - 1;
    float span = float(self->range[1] - self->range[0]);
    float window = float(self->window);
    float fraction = span == window ? 0.f : (self->value - self->range[0]) / (span - window);
    if (window > 0.f)
    {
        if (span <= 0.f)
            span = 1.f;
        float length = float(!self->vertical ? width : height);
        float minimum = float(!self->vertical ? height : width);
        float size = window / span * length;
        if (size < minimum)
            size = minimum;
        float maximum = length - size;
        float start = maximum * fraction;
        self->thumb[0] = int(start);
        self->thumb[1] = int(start + size);
        if (self->thumb[1] > length)
        {
            self->thumb[0] = int(maximum);
            self->thumb[1] = int(length);
        }
    }
    self->methods->Repaint(self);
    auto drag = self->drag;
    white.r = 255; white.g = 255; white.b = 255; white.a = 255;
    drag->enabled = true;
    self->colors[0] = white;
    self->colors[1] = Color{255, 255, 255, 255};
    self->step = 1;
    return self;
}
} // namespace src_m7

// --- Merged from zqui_tooltip_layout.cpp ---
namespace src_m8 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* gap[289];
        void (*Multiline)(Panel*, bool);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(Panels*, void*, int, int);
        void (*GetSize)(Panels*, void*, int*, int*);
        void* gap[65];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, id);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
struct Tooltip
{
    byte pad[0x38];
    byte flags;
};
extern "C" s64 tip_1417387A8;
extern "C" void SizeToContents_1404FC770(Panel*);
extern "C" void SetSize_1404C3890(Panel*, int, int);
extern "C" void SetToFullHeight_1404FC5D0(Panel*);
extern "C" int LineCount_1404FC5A0(Panel*);
extern "C" double Sqrt_1411CE2F8(double);

static FORCEINLINE Panel* Text()
{
    return Resolve(tip_1417387A8);
}
static FORCEINLINE void Wrap(Panel* panel, bool value)
{
    panel->methods->Multiline(panel, value);
}
static FORCEINLINE void Dimensions(Panel* panel, int& w, int& h)
{
    auto panels = g_Panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), &w, &h);
}
static FORCEINLINE void Resize(Panel* panel, int w, int h)
{
    auto panels = g_Panels_14D40B358;
    panels->methods->SetSize(panels, panel->methods->Handle(panel), w, h);
}
}

// @decomp va=0x1405030E0 symbol=Tooltip_Layout_1405030E0 status=cleaned name=vgui::TextTooltip::SizeTextWindow subsys=vgui_and_input
extern "C" void Tooltip_Layout_1405030E0(Tooltip* self)
{
    if (!Text())
        return;
    if (self->flags & 2)
    {
        Wrap(Text(), false);
        SizeToContents_1404FC770(Text());
    }
    else
    {
        Wrap(Text(), false);
        SizeToContents_1404FC770(Text());
        int width, height;
        Dimensions(Text(), width, height);
        auto h = _mm_cvtsi32_si128(height);
        _ReadBarrier();
        auto w = _mm_cvtsi32_si128(width);
        double wide = _mm_cvtsi128_si32(w);
        double tall = _mm_cvtsd_f64(_mm_cvtepi32_pd(h));
        double desired = Sqrt_1411CE2F8(2.0 * wide * tall);
        double initialHeight = desired * 0.0;
        Wrap(Text(), true);
        SetSize_1404C3890(Text(), int(desired), int(initialHeight));
        SetToFullHeight_1404FC5D0(Text());
        Dimensions(Text(), width, height);
        if (width < 100 && LineCount_1404FC5A0(Text()) == 2)
        {
            Wrap(Text(), false);
            SizeToContents_1404FC770(Text());
        }
        else
        {
            while (float(width) / height < 2.0f)
            {
                Resize(Text(), width + 1, height);
                SetToFullHeight_1404FC5D0(Text());
                Dimensions(Text(), width, height);
            }
        }
        Dimensions(Text(), width, height);
    }
}
} // namespace src_m8
