// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <string.h>
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>

// --- Merged from zqsp_openmovie.cpp ---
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
extern "C" Object* Surface_14D40B3B0;
struct Panel
{
    void** methods;
    byte pad[0x204 - 8];
    int alpha;
    byte gap[0x2e8 - 0x208];
    byte caption[0x20];
    char file[260];
    char sound[64];
    byte spare[12];
    float delay, deadline;
    byte data[8];
    int mode, state, option;
    bool looping;
    byte unused[2];
    bool centered;
    byte reserved[2];
    bool skip, background;
    byte tail[12];
};
struct Clock { double realtime; };
extern "C" Object* Manager_14D40B358;
extern "C" Object* Root_14D4EC358;
extern "C" Object* Allocator_14D40B538;
extern "C" Clock* Globals_14171F448;
extern "C" int AudioMode_1655B9644;
extern "C" int AudioFlags_1655B9648;
extern "C" Object* InitMemory_140462930();
extern "C" Panel* Construct_1407508C0(void*, int, int, int, int);
extern "C" void Assign_14047FA30(void*, const char*, size_t);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" bool Load_140750FF0(Panel*, const char*);
extern "C" void Audio_14095B480(const char*);
extern "C" void Start_140956660(int);
}

// @decomp va=0x140751e80 symbol=OpenMovie_140751E80 status=cleaned name=OpenMovie subsys=client_entities
extern "C" DECOMP_NOINLINE bool OpenMovie_140751E80(int x, int y, int height, int width,
    const char* file, const char* caption, const char* sound, int mode, int option,
    float delay, bool looping, bool centered, int, bool skip, bool background)
{
    Object* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = InitMemory_140462930();
    void* memory = Call<8, void*>(allocator, sizeof(Panel));
    Panel* self = memory ? Construct_1407508C0(memory, x, y, width, height) : nullptr;
    if (!self)
        return false;
    self->mode = mode;
    self->centered = centered;
    if (caption && *caption)
    {
        auto* text = self->caption;
        Assign_14047FA30(text, caption, caption ? strlen(caption) + 1 : 0);
    }

    self->looping = looping;
    self->option = option;
    self->background = background;
    if (file)
        Format_14047CBE0(self->file, 260, "%s", file);
    if (sound)
        Format_14047CBE0(self->sound, 64, "%s", sound);
    if (skip)
        self->skip = true;
    if (!Load_140750FF0(self, file))
    {
        Call<0x128, void>(self, 1);
        return false;
    }

    auto* clock = Globals_14171F448;
    self->delay = delay;
    self->deadline = float(delay + clock->realtime);
    self->alpha = 0;
    Call<0x130, void>(self, true);
    Call<0x1f0, void>(self, true);
    Object* surface = Surface_14D40B3B0;
    auto** methods = surface->methods;
    using SetPanel = void (*)(Object*, void*, bool);
    reinterpret_cast<SetPanel>(methods[0x1d8 / 8])(surface, Call<0, void*>(self), false);
    void* root = Call<8, void*>(Root_14D4EC358, 7);
    void* handle = Call<0, void*>(self);
    Object* manager = Manager_14D40B358;
    auto** ops = manager->methods;
    using GetZ = int (*)(Object*, void*);
    using SetZ = void (*)(Object*, void*, int);
    reinterpret_cast<SetZ>(ops[0x88 / 8])(manager, handle,
        reinterpret_cast<GetZ>(ops[0x90 / 8])(manager, root) - 1);
    if (self->sound[0])
    {
        AudioMode_1655B9644 = 2;
        AudioFlags_1655B9648 = 8;
        Audio_14095B480(self->sound);
        Start_140956660(1);
    }
    return true;
}
} // namespace src_m0

// --- Merged from zqui_button_queue.cpp ---
namespace src_m1 {
namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Time {
    byte pad[0x10];
    float current;
};
struct Buttons {
    byte pad[0x40];
    int flags[1];
};
struct Button {
    struct Methods {
        void* slots[101];
        void (*Update)(Button*);
    }* methods;
    byte pad[0x3e4];
    int state;
    byte pad2[0xe8];
    int id;
    byte pad3[0x2d0];
    float timestamp;
};
extern "C" Time* time_14171F448;
extern "C" Buttons* buttons_141720698;
extern "C" Button** data_1655B4A78;
extern "C" s64 capacity_1655B4A80;
extern "C" s64 grow_1655B4A88;
extern "C" int count_1655B4A90;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            unsigned __int64 val;
            _addcarry_u64(0, prior - prior % nGrowSize, nGrowSize, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    static FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow_1655B4A88 < 0)
            return;
        s64 nAllocationRequested = capacity_1655B4A80 + num;
        s64 nNew = CalcNewAlloc(capacity_1655B4A80, grow_1655B4A88, nAllocationRequested);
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
        capacity_1655B4A80 = nNew;
        if (data_1655B4A78)
            data_1655B4A78 = static_cast<Button**>(Memory()->Reallocate(data_1655B4A78, capacity_1655B4A80 * sizeof(Button*)));
        else
        {
            size_t bytes = nNew * sizeof(Button*);
            data_1655B4A78 = static_cast<Button**>(Memory()->Allocate(bytes));
        }
    }
}

// @decomp va=0x1409515f0 symbol=Button_Queue_1409515F0 status=cleaned name=HudButton::QueueUpdate subsys=hud_and_rui
extern "C" void Button_Queue_1409515F0(Button* self)
{
    self->timestamp = time_14171F448->current;
    if (!(buttons_141720698->flags[self->id] & 0x100) && self->state != 0x100)
    {
        self->state = 0x100;
        self->methods->Update(self);
    }
    int index = count_1655B4A90;
    s64 extra = index + 1 - capacity_1655B4A80;
    if (extra > 0)
        EnsureCapacity(extra);
    ++count_1655B4A90;
    data_1655B4A78[index] = self;
}
} // namespace src_m1

// --- Merged from zqui_hud_animate.cpp ---
namespace src_m2 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Panel {
    struct Methods {
        void* slots[193];
        bool (*Enabled)(Panel*);
    }* methods;
};
struct Time {
    byte pad[0x10];
    float current;
};
struct Text {
    u64 data[4];
};
extern "C" Time* globals_14171F448;
extern "C" void Assign_14047FA30(Text*, const char*, size_t);
extern "C" void* methods_141491BC0[];
struct Listener {
    struct Methods {
        void (*Destroy)(Listener*, int);
    }* methods;
    bool active;
    Listener* next;
    Listener* previous;
    Panel* panel;
    int type;
    Text text;
    float start, end;
    float x, y, limit;

    static FORCEINLINE void* operator new(size_t size)
    {
        return Memory()->Allocate(size);
    }

    FORCEINLINE Listener(Panel* target, const char* name, float a, float b, float duration)
    {
        active = true;
        next = nullptr;
        previous = nullptr;
        methods = reinterpret_cast<Methods*>(methods_141491BC0);
        panel = target;
        type = 45;
        Text* storage = &text;
        storage->data[0] = 0;
        storage->data[1] = 0;
        storage->data[2] = 0;
        storage->data[3] = 0;
        Assign_14047FA30(storage, name, name ? strlen(name) + 1 : 0);
        start = end = 0;
        x = a;
        y = b;
        limit = 3.402823466e+38F;
        start = globals_14171F448->current;
        end = duration + globals_14171F448->current;
    }
};
struct Hud {
    byte pad[0x28];
    Panel* panel;
    byte pad2[0x128];
    Listener* listener;
};
extern "C" Listener* head_14D4E6D00;
extern "C" char tag_142337A70;
extern "C" Hud* Cast_141056980(void*, void*, void*);
extern "C" void Error_1408DDB70(const char*);
}

// @decomp va=0x14097e7e0 symbol=Hud_Animate_14097E7E0 status=cleaned name=HudElement::Animate subsys=hud_and_rui
extern "C" void Hud_Animate_14097E7E0(void* object, const char* name, float x, float y, float duration)
{
    Hud* hud = object ? Cast_141056980(object, object, &tag_142337A70) : nullptr;
    if (!hud)
    {
        Error_1408DDB70("First parameter is not a hud element");
        return;
    }
    if (hud->listener)
    {
        hud->listener->methods->Destroy(hud->listener, 1);
        hud->listener = nullptr;
    }
    Panel* panel = hud->panel;
    if (panel && panel->methods->Enabled(panel))
        hud->listener = new Listener(panel, name, x, y, duration);
    auto entry = hud->listener;
    if (entry && !entry->next && !entry->previous && head_14D4E6D00 != entry)
    {
        if (head_14D4E6D00)
        {
            head_14D4E6D00->previous = entry;
            _ReadWriteBarrier();
        }
        entry->next = head_14D4E6D00;
        head_14D4E6D00 = entry;
    }
}
} // namespace src_m2

// --- Merged from zqui_hud_dialoglayout.cpp ---
namespace src_m3 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[23];
        const char* (*Name)(Panel*);
        void* slots25[216];
        void (*Content)(Panel*, int&, int&);
        void* slot242;
        void (*Invalidate)(Panel*, bool, bool);
        void* slots244[7];
        void (*SetFont)(Panel*, u16);
        void (*SetColor)(Panel*, unsigned);
        void* slot253;
        void (*SetText)(Panel*, int);
        int (*Font)(Panel*);
    }* methods;
};
struct Dialog : Panel {
    byte pad008[0x450];
    int style;
    byte pad45c[4];
    wchar_t title[256];
    byte pad660[0x18];
    int unitW, unitH;
    byte pad680[8];
    int width, height;
    byte pad690[0x90];
    Panel* label;
    const char* name;
    byte pad730[0x5d];
    bool ready;
    byte pad78e[2];
    int text;
    u16 font;
    unsigned color;
    int offsetX, offsetY;
};
struct Localize;
struct Engine;
struct LocalizeMethods {
    void* pad00[0x58 / 8];
    const wchar_t* (*Find)(Localize*, const char*);
    void* pad60;
    void (*Convert)(Localize*, const char*, wchar_t*, int);
};
struct EngineMethods {
    void* pad00[0x820 / 8];
    void (*GetLanguage)(Engine*, char*, int);
};
struct Localize { LocalizeMethods* methods; };
struct Engine { EngineMethods* methods; };

extern "C" Localize* g_Localize_14D40B388;
extern "C" Engine* g_Engine_14D415040;
extern "C" void CopyWide_1411BC214(wchar_t*, const wchar_t*, size_t);
extern "C" int IsSpace_1411BBE04(wint_t);
extern "C" int IsAlpha_1411BBDD0(wint_t);
extern "C" wint_t ToUpper_1411C33E8(wint_t);
extern "C" wint_t ToLower_1411C31E8(wint_t);

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareLanguage(const unsigned char* lhs, const unsigned char* rhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

static __declspec(noinline) void Dialog_SetTitle_140929760(Dialog* panel, const char* name, void*, void*, int width, int height, bool) {
    if (name) {
        const wchar_t* translated = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, name);
        wchar_t* title = panel->title;
        if (translated) {
            CopyWide_1411BC214(title, translated, 256);
            title[255] = 0;
        } else {
            g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, name, title, sizeof(panel->title));
        }
        uint64 length = -1;
        do { ++length; } while (title[length]);
        char language[64];
        g_Engine_14D415040->methods->GetLanguage(g_Engine_14D415040, language, sizeof(language));
        if (!language[0] || CompareLanguage(reinterpret_cast<const unsigned char*>(language), reinterpret_cast<const unsigned char*>("english")) == 0) {
            if (panel->style == 2) {
                bool capitalize = true;
                for (int64 remaining = static_cast<int>(length); remaining > 0; --remaining, ++title) {
                    if (IsSpace_1411BBE04(*title)) {
                        capitalize = true;
                    } else if (IsAlpha_1411BBDD0(*title)) {
                        if (capitalize) {
                            *title = ToUpper_1411C33E8(*title);
                            capitalize = false;
                        } else {
                            *title = ToLower_1411C31E8(*title);
                        }
                    }
                }
            } else {
                for (int64 remaining = static_cast<int>(length); remaining > 0; --remaining, ++title) {
                    *title = ToUpper_1411C33E8(*title);
                }
            }
        }
    }
    if (width)
        panel->width = width;
    if (height)
        panel->height = height;
}

namespace {
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[20];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];

extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE void GetSize(Panel* panel, int& wide, int& tall)
{
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), wide, tall);
}
static FORCEINLINE void GetPos(Panel* panel, int& x, int& y)
{
    auto panels = panels_14D40B358;
    panels->methods->GetPos(panels, panel->methods->Handle(panel), x, y);
}
}


namespace {
struct Surface {
    struct Methods {
        void* slots[88];
        int (*FontTall)(Surface*, int);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Panel* root_14D4DCFE8;
extern "C" void Wrap_1404AE1E0(Panel*, bool);
extern "C" void SetWidth_1404C8CD0(Panel*, int);
extern "C" void Arrange_140929960(Dialog*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" Panel* Cast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" byte type_1428825B0;
extern "C" byte type_142886C50;
}

static FORCEINLINE void SetPos(Panel* panel, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->SetPos(panels, panel->methods->Handle(panel), x, y);
}

static FORCEINLINE Panel* FindIcon(Dialog* self)
{
    for (int i = 0; i < Count(self); ++i)
    {
        Panel* child = Child(self, i);
        if (child && !Compare_140466D30(child->methods->Name(child), "InfoIcon"))
            return child;
    }
    return nullptr;
}

// @decomp va=0x140940290 symbol=Dialog_Layout_140940290 status=cleaned name=InfoDialog::PerformLayout subsys=hud_and_rui
extern "C" void Dialog_Layout_140940290(Dialog* self)
{
    if (!self->ready)
        return;
    if (self->label)
    {
        self->label->methods->SetText(self->label, self->text);
        self->label->methods->SetFont(self->label, self->font);
        self->label->methods->SetColor(self->label, self->color);
    }
    int screenW, screenH;
    GetSize(root_14D4DCFE8, screenW, screenH);
    int unitW = self->unitW, unitH = self->unitH;
    int baseW = unitW * 7, baseH = unitH * 2;
    int w = 0, h = 0;
    if (self->label)
    {
        self->label->methods->Content(self->label, w, h);
        if (w > baseW)
        {
            Wrap_1404AE1E0(self->label, true);
            SetWidth_1404C8CD0(self->label, baseW);
            self->label->methods->Invalidate(self->label, false, false);
            self->label->methods->Content(self->label, w, h);
        }
    }
    int desiredW = w + unitW / 2 + unitW;
    int desiredH = h + unitH / 2;
    if (baseW < desiredW) baseW = desiredW;
    if (baseH < desiredH) baseH = desiredH;
    Dialog_SetTitle_140929760(self, self->name, nullptr, nullptr, (unitW - 1 + baseW) / unitW, (unitH - 1 + baseH) / unitH, false);
    Arrange_140929960(self);
    int x, y, width, height;
    GetPos(self, x, y);
    GetSize(self, width, height);
    if (self->label)
    {
        int cw, ch;
        self->label->methods->Content(self->label, cw, ch);
        y = (self->name && *self->name ? height - ch - unitH : height - ch) / 2;
        SetBounds_1404C3930(self->label, self->offsetX + unitW, y, cw, ch);
        Panel* icon = FindIcon(self);
        icon = Cast_14119FA5C(icon, 0, &type_1428825B0, &type_142886C50, 0);
        if (icon)
        {
            int font = self->label->methods->Font(self->label);
            int tall = 0;
            if (font)
                tall = surface_14D40B3B0->methods->FontTall(surface_14D40B3B0, font);
            int ix, iy, iw, ih;
            GetPos(icon, ix, iy);
            GetSize(icon, iw, ih);
            SetPos(icon, ix, y + self->offsetY + (tall - ih) / 2);
        }
    }
}
} // namespace src_m3

// --- Merged from zqui_hud_loadscheme.cpp ---
namespace src_m4 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[23];
        const char* (*Name)(Panel*);
        void* slots25[13];
        void (*Show)(Panel*, bool);
        void* slots39[38];
        void (*Paint)(Panel*, bool);
        void* slot78;
        void (*Background)(Panel*, bool);
    }* methods;
};
struct Loading : Panel {
    byte pad[0x750];
    Panel* working;
    int reserved;
    bool active;
    int texture;
    bool flags[3];
    float progress;
    float next;
    byte pad2[0x3c];
    float start;
    byte pad3[0x18];
    int x, y;
    int dots, gap, dotWidth, dotHeight;
};
struct Scheme {
    struct Methods {
        void* slot;
        const char* (*String)(Scheme*, const char*);
    }* methods;
};
struct Scale {
    struct Methods {
        void* slots[11];
        int (*Proportional)(Scale*, int);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[38];
        int (*Find)(Surface*, const char*);
        void* slot39;
        void (*SetFile)(Surface*, int, const char*, int, bool);
        void* slots41[11];
        int (*Create)(Surface*, bool);
    }* methods;
};
struct Setting {
    byte pad[0x6c];
    int enabled;
};
extern "C" Setting* single_142332B48;
extern "C" Setting* narrow_142332DC8;
extern "C" Surface* surface_14D40B3B0;
extern "C" Scale* scale_14D40B3A8;
extern "C" void BaseScheme_140928A40(Loading*, Scheme*);
extern "C" int Parse_1411ADD80(const char*);
extern "C" void Reset_14094CDA0(Loading*, int, bool);
extern "C" double Time_140466C00();
extern "C" Panel* Cast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" byte type_1428825B0;
extern "C" byte type_142883478;
extern "C" byte type_142886C50;
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*Pos)(PanelSystem*, void*, int&, int&);
        void* slots4[29];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE Panel* Find(Panel* menu, const char* name)
{
    for (int i = 0; i < Count(menu); ++i)
    {
        Panel* child = Child(menu, i);
        if (child && !Compare_140466D30(child->methods->Name(child), name))
            return child;
    }
    return nullptr;
}
}

// @decomp va=0x14094a830 symbol=Loading_Scheme_14094A830 status=cleaned name=LoadingProgress::ApplySchemeSettings subsys=hud_and_rui
extern "C" void Loading_Scheme_14094A830(Loading* self, Scheme* scheme)
{
    BaseScheme_140928A40(self, scheme);
    self->methods->Paint(self, true);
    self->methods->Background(self, true);
    self->active = true;
    int texture = surface_14D40B3B0->methods->Find(surface_14D40B3B0, "vgui/loadbar_dots");
    if (texture == -1)
    {
        texture = surface_14D40B3B0->methods->Create(surface_14D40B3B0, false);
        surface_14D40B3B0->methods->SetFile(surface_14D40B3B0, texture, "vgui/loadbar_dots", 1, false);
    }
    self->texture = texture;
    auto anchor = Cast_14119FA5C(Find(self, "ProgressBarAnchor"), 0, &type_1428825B0, &type_142883478, 0);
    if (anchor)
    {
        auto panels = panels_14D40B358;
        panels->methods->Pos(panels, anchor->methods->Handle(anchor), self->x, self->y);
    }
    self->dots = Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.NumDots"));
    auto scale = scale_14D40B3A8;
    self->gap = scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.DotGap")));
    scale = scale_14D40B3A8;
    self->dotWidth = scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.DotWidth")));
    scale = scale_14D40B3A8;
    self->dotHeight = scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.DotHeight")));
    if (single_142332B48->enabled)
    {
        self->dotWidth *= self->dots;
        self->dots = 1;
    }
    if (narrow_142332DC8->enabled)
    {
        self->dots *= self->dotWidth;
        self->dotWidth = 1;
    }
    self->progress = 0;
    if (self->active)
    {
        self->flags[0] = true;
        self->flags[1] = true;
        self->flags[2] = true;
        Reset_14094CDA0(self, 0, true);
        self->working = Cast_14119FA5C(Find(self, "WorkingAnim"), 0, &type_1428825B0, &type_142886C50, 0);
        if (self->working)
            self->working->methods->Show(self->working, false);
        self->next = static_cast<float>(Time_140466C00() + 0.2f);
        self->start = static_cast<float>(Time_140466C00());
    }
}
} // namespace src_m4

// --- Merged from zqui_hud_versus.cpp ---
namespace src_m5 {
namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    const char* values[] = {args[0], args[1]};
    SetText_1404FEE10(label->text, token, values, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Hud {
    byte pad[32];
    Label* label;
    int last, enemy;
    bool alternate;
};
struct Player {
    byte pad[0x3f0];
    int team;
};
struct Entry {
    Player* player;
    int serial;
    byte pad[20];
};
struct Handle {
    u16 id, serial;
};
struct Team {
    byte pad[0xa00];
    int score, alternate;
    byte unused[12];
    int id;
};
struct Scores {
    int score, alternate;
    byte unused[16];
};
extern "C" Handle local_14172E9CC;
extern "C" Entry entries_141F33F58[];
extern "C" Team** teams_16447CB18;
extern "C" int count_16447CB30;
extern "C" byte __ImageBase;
extern "C" void Warn_140464C60(const char*, ...);
static DECOMP_NOINLINE s32 GetOverrideVal0_1406CE200(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[mode].score;
    return *reinterpret_cast<s32*>(self + 0xa00);
}

static DECOMP_NOINLINE s32 GetOverrideVal1_1406CE230(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[mode].alternate;
    return *reinterpret_cast<s32*>(self + 0xa04);
}

static FORCEINLINE Team* Find(int id)
{
    for (int i = 0; i < count_16447CB30; ++i)
        if (teams_16447CB18[i]->id == id)
            return teams_16447CB18[i];
    return nullptr;
}
}

// @decomp va=0x140970730 symbol=Hud_Friendly_140970730 status=cleaned name=HudAutoText::UpdateFriendlyVsEnemyTeamScore subsys=hud_and_rui
extern "C" void Hud_Friendly_140970730(Hud* self)
{
    unsigned handle = *reinterpret_cast<unsigned*>(&local_14172E9CC);
    if (handle == ~0u)
        return;
    auto& entry = entries_141F33F58[u16(handle)];
    if (entry.serial != static_cast<volatile Handle&>(local_14172E9CC).serial || !entry.player)
        return;
    int localTeam = entry.player->team;
    int enemy = 0x7fffffff;
    int score = 0x7fffffff;

    if (auto team = Find(localTeam))
    {
        int id = team->id;
        int slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(id));
        if (self->alternate)
            score = unsigned(id) <= 3 && (&__ImageBase + 0x28590b18)[slot] ? reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[slot].alternate : team->alternate;
        else
            score = unsigned(id) <= 3 && (&__ImageBase + 0x28590b18)[slot] ? reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[slot].score : team->score;
    }
    int enemyTeam;
    if (localTeam == 2)
        enemyTeam = 3;
    else if (localTeam == 3)
        enemyTeam = 2;
    else
    {
        Warn_140464C60("%s called for team #%d. Can only handle #%d and #%d.\n", "GetBinaryEnemyTeam", localTeam, 2, 3);
        return;
    }
    if (auto team = Find(enemyTeam))
        enemy = self->alternate ? GetOverrideVal1_1406CE230((u8*)team) : GetOverrideVal0_1406CE200((u8*)team);
    if (self->last == score && self->enemy == enemy)
        return;
    self->last = score;
    self->enemy = enemy;
    char text[10], other[10];
    if (score == 0x7fffffff)
        text[0] = 0;
    else
        Format_14047CBE0(text, sizeof(text), "%d", score);
    if (enemy == 0x7fffffff)
        other[0] = 0;
    else
        Format_14047CBE0(other, sizeof(other), "%d", enemy);
    const char* args[] = { text, other };
    Update(self->label, "#HudAutoText_FriendlyVsEnemyTeamScore", args, 2);
}
} // namespace src_m5

// --- Merged from zqui_slider_scheme.cpp ---
namespace src_m6 {
// Client UI: applies scheme colors and styling to BaseModUI::SliderControl.

namespace
{
struct Color
{
    u32 packed;
    Color() {}
    Color& operator=(const Color& value)
    {
        packed = value.packed;
        return *this;
    }
};

struct SliderLabel
{
    struct Methods
    {
        void* slots0[66];
        void (*SetBackgroundColor)(SliderLabel*, u32);
        void (*SetForegroundColor)(SliderLabel*, u32);
        void* slots1[6];
        void (*SetPaintBackground)(SliderLabel*, bool);
    }* methods;
};

struct SliderControl
{
    struct Methods
    {
        void* (*Handle)(SliderControl*);
    }* methods;
    byte reserved[0x2e0];
    SliderLabel* foregroundLabel;
    SliderLabel* markLabel;
    Color mark, markFocus;
    Color foreground, foregroundFocus;
    Color background, backgroundFocus;
    byte reserved2[0x54];
    int insetX;
};

struct Scheme
{
    virtual void Reserved0() = 0;
    virtual const char* GetResource(const char*) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual Color GetColor(const char*, Color) = 0;
};

struct Surface
{
    struct Methods
    {
        void* slots[11];
        int (*Scale)(Surface*, int);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* slots[57];
        void (*SetCursorPriority)(PanelManager*, void*, int);
    }* methods;
};

extern "C" Surface* g_SchemeManager_14D40B3A8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_ApplySchemeSettings_1404C98C0(SliderControl*, Scheme*);
extern "C" int ParseInteger_1411ADD80(const char*);
}

// @decomp va=0x14094ee50 symbol=SliderControl_ApplySchemeSettings_14094EE50 status=cleaned name=BaseModUI::SliderControl::ApplySchemeSettings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_ApplySchemeSettings_14094EE50(SliderControl* slider, Scheme* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(slider, scheme);
    slider->mark = scheme->GetColor("SliderControl.MarkColor", slider->mark);
    slider->markFocus = scheme->GetColor("SliderControl.MarkFocusColor", slider->markFocus);
    slider->foreground = scheme->GetColor("SliderControl.ForegroundColor", slider->foreground);
    slider->foregroundFocus = scheme->GetColor("SliderControl.ForegroundFocusColor", slider->foregroundFocus);
    slider->background = scheme->GetColor("SliderControl.BackgroundColor", slider->background);
    slider->backgroundFocus = scheme->GetColor("SliderControl.BackgroundFocusColor", slider->backgroundFocus);

    auto schemeManager = g_SchemeManager_14D40B3A8;
    auto schemeMethods = schemeManager->methods;
    slider->insetX = schemeMethods->Scale(schemeManager, ParseInteger_1411ADD80(scheme->GetResource("SliderControl.InsetX")));

    if (slider->foregroundLabel)
    {
        slider->foregroundLabel->methods->SetForegroundColor(slider->foregroundLabel, slider->foreground.packed);
        slider->foregroundLabel->methods->SetBackgroundColor(slider->foregroundLabel, slider->background.packed);
        slider->foregroundLabel->methods->SetPaintBackground(slider->foregroundLabel, false);
    }
    if (slider->markLabel)
        slider->markLabel->methods->SetForegroundColor(slider->markLabel, slider->mark.packed);

    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    auto priority = ParseInteger_1411ADD80(scheme->GetResource("SliderControl.CursorPriority"));
    methods->SetCursorPriority(manager, slider->methods->Handle(slider), priority);
}
} // namespace src_m6
