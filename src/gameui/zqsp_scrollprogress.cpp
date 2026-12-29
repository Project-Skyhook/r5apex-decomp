#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Label
{
    void** methods;
    byte pad[0x204 - 8];
    float alpha;
    byte gap[0x288 - 0x208];
    void* image;
    byte data[0x2f9 - 0x290];
    bool wrap, currentWrap, center, currentCenter;
};
struct List
{
    void** methods;
    byte pad[0x300 - 8];
    int count;
    byte gap[0x3a0 - 0x304];
    Label* down;
    Label* up;
    Label* progress;
};
extern "C" Object* Localize_14D40B388;
extern "C" void SetText_1404FEE10(void*, const char*, bool, bool);
extern "C" void SetWide_1404AB7F0(Label*, const wchar_t*, bool);
extern "C" int First_140943590(List*, int);
extern "C" int Last_140943710(List*, int);
extern "C" int Format_14047CAC0(wchar_t*, int, const wchar_t*, ...);

static FORCEINLINE const wchar_t* Find(const char* name)
{
    return Call<0x58, const wchar_t*>(Localize_14D40B388, name);
}
static FORCEINLINE void SetIcon(Label* label, const char* name)
{
    SetText_1404FEE10(label->image, name, false, false);
    auto** methods = label->methods;
    using FindKey = u16 (*)(Label*, const wchar_t*);
    using SetKey = void (*)(Label*, u16);
    u16 key = reinterpret_cast<FindKey>(methods[0x880 / 8])(label, Find(name));
    reinterpret_cast<SetKey>(methods[0x800 / 8])(label, key);
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    Call<0x240, void>(label, false, false);
    Call<0x28, void>(label);
}
}

// @decomp va=0x1409431c0 symbol=ScrollProgress_1409431C0 status=cleaned name=PanelList::UpdateScrollProgress subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ScrollProgress_1409431C0(List* self)
{
    if (!Call<0x890, bool>(self))
        return;
    SetIcon(self->up, "#GameUI_Icons_UP_ARROW");
    self->up->alpha = 100.f;
    SetIcon(self->down, "#GameUI_Icons_DOWN_ARROW");
    self->down->alpha = 100.f;
    int first = First_140943590(self, 0);
    int last = Last_140943710(self, 0);
    if (first > 0)
        self->up->alpha = 255.f;
    if (last < self->count - 1)
        self->down->alpha = 255.f;

    int total = self->count;
    first = First_140943590(self, 0);
    last = Last_140943710(self, 0);
    struct Text
    {
        wchar_t total[64], last[64], first[64], progress[128];
    } text;
    Format_14047CAC0(text.total, 128, L"%d", u16(total));
    Format_14047CAC0(text.first, 128, L"%d", first + 1);
    Format_14047CAC0(text.last, 128, L"%d", last + 1);
    auto** methods = Localize_14D40B388->methods;
    using Construct = void (*)(Object*, wchar_t*, int, const wchar_t*, int, ...);
    const wchar_t* format = Find("#L4D360UI_Scroll_Progress");
    auto formatPtr = _mm_cvtsi64_si128((s64)format);
    reinterpret_cast<Construct>(methods[0x98 / 8])(Localize_14D40B388, text.progress, 256,
        reinterpret_cast<const wchar_t*>(_mm_cvtsi128_si64(formatPtr)), 3,
        text.first, text.last, text.total);
    SetWide_1404AB7F0(self->progress, text.progress, false);
}
