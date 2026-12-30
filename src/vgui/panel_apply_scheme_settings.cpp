#include <intrin.h>
#include "tier0/platform.h"

namespace {
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct Color
{
    u32 value;
    Color() {}
    Color(u32 rgba) : value(rgba) {}
    Color& operator=(const Color& other)
    {
        value = other.value;
        return *this;
    }
};
struct Scheme
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void* FindBorder(const char*) = 0;
    virtual u32 FindFont(const char*, bool) = 0;
    virtual void Reserved4() = 0;
    virtual Color FindColor(const char*, Color) = 0;
};

struct Panel
{
    void** methods;
    byte reserved[0x30];
    Color dragFrame, dropFrame;
    byte reserved2[0x1c];
    u32 smallFont;
    byte reserved3[0x38];
    u32 flags;
    byte reserved4[0x4c];
    u32 parent;
    byte reserved5[0x1c];
    byte colorFlags;
    byte reserved6[0x2f];
    u16 border;
};
static_assert(offsetof(Panel, border) == 0x138, "border offset");
struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
    }* methods;
};
struct HandleEntry
{
    u32 serial;
    u32 reserved;
    Panel* panel;
};
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void* g_SymbolTable_14D40E7D0;
extern "C" void EnsureSymbols_14047FDC0();
extern "C" const char* String_14033D690(void*, const u16*);
extern "C" HandleEntry* g_GroupEntries_1641E4F28;
extern "C" u32 g_GroupCapacity_1641E4F40;

static FORCEINLINE Panel* ResolvePanel(u32 handle)
{
    if (handle != 0xffffffff)
    {
        const auto index = handle & 0xfffff;
        if (index < g_GroupCapacity_1641E4F40)
        {
            const auto& entry = g_GroupEntries_1641E4F28[index];
            const u32 serial = entry.serial;
            if ((serial & 0x7fffffff) == handle >> 20 && static_cast<int>(serial) >= 0)
                return entry.panel;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1404c98c0 symbol=Panel_ApplySchemeSettings_1404C98C0 status=cleaned name=vgui::Panel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ApplySchemeSettings_1404C98C0(Panel* panel, Scheme* scheme)
{
    union Scratch
    {
        Scratch() : color() {}
        Color color;
        u16 symbol;
    } scratch;
    auto& value = scratch.color;
    if (panel->colorFlags & 2)
    {
        auto methods = panel->methods;
        using ColorReader = Color* (*)(Panel*, Color*, const char*, Scheme*);
        using ColorSetter = void (*)(Panel*, u32);

        const auto fore = reinterpret_cast<ColorReader>(methods[93])(panel, &value, "Panel.FgColor", scheme);
        reinterpret_cast<ColorSetter>(methods[67])(panel, fore->value);
        methods = panel->methods;
        const auto back = reinterpret_cast<ColorReader>(methods[93])(panel, &value, "Panel.BgColor", scheme);
        reinterpret_cast<ColorSetter>(methods[66])(panel, back->value);
    }
    auto storage = static_cast<volatile u32*>(&value.value);
    using Lookup = Color* (*)(Scheme*, Color*, const char*, u32);
    auto table = *reinterpret_cast<void***>(scheme);

    *storage = 0xc0ffffffu;
    panel->dragFrame = *reinterpret_cast<Lookup>(table[5])(scheme, &value, "DragDrop.DragFrame", *storage);
    table = *reinterpret_cast<void***>(scheme);

    *storage = 0xff96ff96u;
    panel->dropFrame = *reinterpret_cast<Lookup>(table[5])(scheme, &value, "DragDrop.DropFrame", *storage);
    panel->smallFont = scheme->FindFont("DefaultVerySmall", false);

    if (panel->border != 0xffff)
    {
        const auto manager = g_SchemeManager_14D40B3A8;
        const auto methods = manager->methods;
        auto effectiveScheme = methods->GetScheme(manager, Invoke<26, int>(panel));
        scratch.symbol = panel->border;
        EnsureSymbols_14047FDC0();
        auto name = String_14033D690(g_SymbolTable_14D40E7D0, &scratch.symbol);
        auto panelMethods = panel->methods;
        auto border = effectiveScheme->FindBorder(name);
        reinterpret_cast<void (*)(Panel*, void*)>(panelMethods[74])(panel, border);
    }

    panel->flags &= ~0x100u;
    // Keep the receiver independent of the virtual table reload.
    auto receiver = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(panel))));
    _ReadBarrier();
    if (reinterpret_cast<bool (*)(void*)>(static_cast<volatile Panel*>(panel)->methods[83])(receiver))
        Invoke<23, void>(ResolvePanel(panel->parent), scheme);
}
