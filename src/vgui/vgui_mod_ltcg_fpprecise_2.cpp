// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zq2e_item_scheme.cpp ---
namespace src_m0 {
namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* slot2;
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};
struct Panels
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void SetCursorPriority(void*, int) = 0;
};
struct ListPanel
{
    byte reserved[0x37c];
    int font;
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
struct Item
{
    struct Methods
    {
        void* (*GetVPanel)(Item*);
        void* slots1[26];
        bool (*IsProportional)(Item*);
        void* slots28[64];
        Color* (*GetColorOrDefault)(Item*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Item*, Color*, const char*, Scheme*);
        void* slots94[160];
        void (*SetFont)(Item*, int);
        void* slots255[10];
        void (*Update)(Item*);
    }* methods;
    byte pad[0xe4 - 8];
    Color bg;
    byte pad2[0x320 - 0xe8];
    ListPanel* owner;
    byte pad3[24];
    Color text, background, bright, selected, inactive;
    Color selectionBg, inactiveBg, hoverBg, columnBg;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" void ApplyLabelScheme_1404ACC20(Item*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1404e7270 symbol=ItemButton_ApplyScheme_1404E7270 status=cleaned name=vgui::CItemButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ItemButton_ApplyScheme_1404E7270(Item* self, Scheme* scheme)
{
    ApplyLabelScheme_1404ACC20(self, scheme);
    Panels* panels;
    {
        Color color;
        self->bright = *self->methods->GetColor(self, &color, "SectionedListPanel.BrightTextColor", scheme);
        self->selected = *self->methods->GetColor(self, &color, "SectionedListPanel.SelectedTextColor", scheme);
        self->inactive = *self->methods->GetColor(self, &color, "SectionedListPanel.OutOfFocusSelectedTextColor", scheme);
        self->selectionBg = *self->methods->GetColor(self, &color, "SectionedListPanel.SelectedBgColor", scheme);
        self->text = *self->methods->GetColor(self, &color, "SectionedListPanel.TextColor", scheme);
        self->background = *self->methods->GetColorOrDefault(self, &color, "SectionedListPanel.BgColor", self->bg, scheme);
        self->inactiveBg = *self->methods->GetColor(self, &color, "SectionedListPanel.OutOfFocusSelectedBgColor", scheme);
        self->hoverBg = *self->methods->GetColor(self, &color, "SectionedListPanel.MouseOverBgColor", scheme);
        Color* column = self->methods->GetColor(self, &color, "SectionedListPanel.ColumnBgColor", scheme);
        panels = g_Panels_14D40B358;
        self->columnBg = *reinterpret_cast<Color*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(column))));
    }

    reinterpret_cast<Panels*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(panels))))->SetCursorPriority(
        self->methods->GetVPanel(self),
        ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "SectionedListPanel.ButtonCursorPriority")));
    if (self->owner->font)
        self->methods->SetFont(self, self->owner->font);
    else
    {
        const char* name = scheme->methods->GetResourceString(scheme, "SectionedListPanel.Font");
        int font = scheme->methods->GetFont(scheme, name, self->methods->IsProportional(self));
        if (font)
            self->methods->SetFont(self, font);
    }
    self->methods->Update(self);
}
} // namespace src_m0

// --- Merged from zqsl_cliprect.cpp ---
namespace src_m1 {
namespace
{
struct Vertex {
    float x, y;
    float u, v;
};
extern "C" int g_Left_167F50700;
extern "C" int g_Top_167F50704;
extern "C" int g_Right_167F50708;
extern "C" int g_Bottom_167F5070C;
extern "C" bool g_ClippingEnabled_14D4108BE;
extern "C" bool g_KeepTexcoords_14D4108BF;

static __declspec(noinline) float ClipRemap_14053B8B0(float pos, float lo, float hi, float from, float to)
{
    if (lo == hi)
        return from + (to - from) * 0.5f;
    return from + (to - from) * ((pos - lo) / (hi - lo));
}

__forceinline float Maximum(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
__forceinline float Minimum(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
}

// @decomp va=0x14053b900 symbol=ClipTextureRect_14053B900 status=cleaned name=ClipTextureRect subsys=vgui_and_input
extern "C" bool ClipTextureRect_14053B900(const Vertex& first, const Vertex& second, Vertex& clippedFirst, Vertex& clippedSecond)
{
    const auto x = first.x;
    if (g_ClippingEnabled_14D4108BE) {
        const auto y = first.y;
        const auto right = second.x;
        const auto bottom = second.y;
        const auto x0 = Maximum(x, float(g_Left_167F50700));
        const auto y0 = Maximum(y, float(g_Top_167F50704));
        const auto x1 = Minimum(right, float(g_Right_167F50708));
        const auto y1 = Minimum(bottom, float(g_Bottom_167F5070C));
        if (x0 >= x1 || y0 >= y1)
            return false;
        clippedFirst.x = x0;
        clippedFirst.y = y0;
        clippedSecond.x = x1;
        clippedSecond.y = y1;
        if (!g_KeepTexcoords_14D4108BF) {
            const auto endU = second.u;
            const auto u = static_cast<const volatile Vertex&>(first).u;
            const auto v = first.v;
            const auto endV = second.v;
            clippedFirst.u = ClipRemap_14053B8B0(x0, x, right, u, endU);
            clippedSecond.u = ClipRemap_14053B8B0(x1, x, right, u, endU);
            clippedFirst.v = ClipRemap_14053B8B0(y0, y, bottom, v, endV);
            clippedSecond.v = ClipRemap_14053B8B0(y1, y, bottom, v, endV);
            return true;
        } else {
            clippedFirst.u = first.u;
            clippedFirst.v = first.v;
        }
    } else {
        clippedFirst.x = x;
        clippedFirst.y = first.y;
        clippedFirst.u = first.u;
        clippedFirst.v = first.v;
        clippedSecond.x = second.x;
        clippedSecond.y = second.y;
    }
    clippedSecond.u = second.u;
    clippedSecond.v = second.v;
    return true;
}
} // namespace src_m1

// --- Merged from zqsl_solidrects.cpp ---
namespace src_m2 {
namespace
{
struct Vertex {
    float x, y;
    float u, v;
};
extern "C" int g_Left_167F50700;
extern "C" int g_Top_167F50704;
extern "C" int g_Right_167F50708;
extern "C" int g_Bottom_167F5070C;
extern "C" bool g_ClippingEnabled_14D4108BE;
extern "C" bool g_KeepTexcoords_14D4108BF;

static __declspec(noinline) float ClipRemap_14053B8B0(float pos, float lo, float hi, float from, float to)
{
    if (lo == hi)
        return from + (to - from) * 0.5f;
    return from + (to - from) * ((pos - lo) / (hi - lo));
}

__forceinline float Maximum(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
__forceinline float Minimum(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
}

static __declspec(noinline) bool ClipTextureRect_14053B900(const Vertex& first, const Vertex& second, Vertex& clippedFirst, Vertex& clippedSecond)
{
    const auto x = first.x;
    if (g_ClippingEnabled_14D4108BE) {
        const auto y = first.y;
        const auto right = second.x;
        const auto bottom = second.y;
        const auto x0 = Maximum(x, float(g_Left_167F50700));
        const auto y0 = Maximum(y, float(g_Top_167F50704));
        const auto x1 = Minimum(right, float(g_Right_167F50708));
        const auto y1 = Minimum(bottom, float(g_Bottom_167F5070C));
        if (x0 >= x1 || y0 >= y1)
            return false;
        clippedFirst.x = x0;
        clippedFirst.y = y0;
        clippedSecond.x = x1;
        clippedSecond.y = y1;
        if (!g_KeepTexcoords_14D4108BF) {
            const auto endU = second.u;
            const auto u = static_cast<const volatile Vertex&>(first).u;
            const auto v = first.v;
            const auto endV = second.v;
            clippedFirst.u = ClipRemap_14053B8B0(x0, x, right, u, endU);
            clippedSecond.u = ClipRemap_14053B8B0(x1, x, right, u, endU);
            clippedFirst.v = ClipRemap_14053B8B0(y0, y, bottom, v, endV);
            clippedSecond.v = ClipRemap_14053B8B0(y1, y, bottom, v, endV);
            return true;
        } else {
            clippedFirst.u = first.u;
            clippedFirst.v = first.v;
        }
    } else {
        clippedFirst.x = x;
        clippedFirst.y = first.y;
        clippedFirst.u = first.u;
        clippedFirst.v = first.v;
        clippedSecond.x = second.x;
        clippedSecond.y = second.y;
    }
    clippedSecond.u = second.u;
    clippedSecond.v = second.v;
    return true;
}

namespace
{
struct Surface
{
    byte pad[0x18];
    int x, y;
    byte pad2[0x18];
    u32 color;
    byte pad3[0x14];
    void* material;
    byte pad4[0x10248 - 0x58];
    float z;
};
struct Rect { int x0, y0, x1, y1; };
struct Output
{
    float x, y, z;
    u32 color;
    FORCEINLINE void Set(float a, float b, float depth)
    {
        x = a;
        y = b;
        z = depth;
    }
};
struct Layout { u64 format; u32 stride, reserved, first, count; };
struct Context
{
    struct Methods
    {
        void* slot;
        void (*Release)(Context*);
        void* pad[17];
        void (*Bind)(Context*, void*, void*);
        void* pad2[63];
        Output* (*Begin)(Context*, int, Layout*, int);
        void* slot2;
        void (*End)(Context*, int);
        void* pad3[10];
        void (*Draw)(Context*, Layout*, int);
    }* table;
};
struct Materials
{
    struct Methods
    {
        void* pad[126];
        Context* (*GetContext)(Materials*);
    }* table;
};
extern "C" Materials* g_Materials_14D40B320;
static FORCEINLINE Context* Acquire()
{
    return g_Materials_14D40B320->table->GetContext(g_Materials_14D40B320);
}
}

// @decomp va=0x140540f40 symbol=DrawSolidRects_140540F40 status=cleaned name=CMatSystemSurface__DrawFilledRectArray subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawSolidRects_140540F40(Surface* s, Rect* rects, int count)
{
    if (!reinterpret_cast<byte*>(&s->color)[3])
        return;
    void* material = s->material;
    Context* context = Acquire();
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)context)));
    context->table->Bind(context, material, nullptr);
    context->table->Release(context);
    Context* next = Acquire();
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)next)));
    Layout layout = { 0x11, 16, 0, 0, 0 };
    Output* out = context->table->Begin(context, count * 4, &layout, 9);
    if (out)
    {
        for (int i = 0; i < count; ++i)
        {
            Rect& rect = rects[i];
            Vertex input[2] = {
                {float(s->x + rect.x0), float(s->y + rect.y0), 0, 0},
                {float(s->x + rect.x1), float(s->y + rect.y1), 0, 0}
            };
            Vertex result[2];
            // This path expects each rectangle to intersect the active clip region.
            ClipTextureRect_14053B900(input[0], input[1], result[0], result[1]);
            out->Set(result[0].x, result[0].y, s->z);
            out->color = s->color;
            ++out;
            out->Set(result[1].x, result[0].y, s->z);
            out->color = s->color;
            ++out;
            out->Set(result[1].x, result[1].y, s->z);
            out->color = s->color;
            ++out;
            out->Set(result[0].x, result[1].y, s->z);
            out->color = s->color;
            ++out;
        }
        context->table->End(context, layout.count);
        context->table->Draw(context, &layout, 0);
    }
    context->table->Release(context);
}
} // namespace src_m2
