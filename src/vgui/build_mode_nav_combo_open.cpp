// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
#include <intrin.h>
#include <wchar.h>
#ifdef _DEBUG
#include <cassert>
#endif
#include "tier0/platform.h"

namespace {
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}

struct MenuItem;

struct MenuEntry
{
    MenuItem* item;
    int previous, next;
};

struct Menu
{
    void** methods;
    byte reserved[0x290];
    MenuEntry* rows;
    int capacity;
    byte reserved2[0x20];
    int last;
};

struct NavCombo
{
    void** methods;
    byte reserved[0x768];
    Menu* menu;
    void* arrow;
};

FORCEINLINE MenuItem* GetItem(Menu* menu, int index)
{
    if (static_cast<u32>(index) < static_cast<u32>(menu->capacity) && index <= menu->last)
    {
        auto slot = static_cast<ptrdiff_t>(index);
        auto rows = menu->rows;
        if (rows[slot].previous != index || rows[slot].next == index)
            return menu->rows[slot].item;
    }
    return nullptr;
}

extern "C" void Menu_Select_140510DF0(Menu*, int);
extern "C" void PrepareCombo_14049BE60(NavCombo*);
extern "C" void OnMenuOpened_1404FC730(NavCombo*);
}

// @decomp va=0x14049c350 symbol=BuildModeNavCombo_Open_14049C350 status=cleaned name=CBuildModeNavCombo::vfunc_350 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildModeNavCombo_Open_14049C350(NavCombo* combo)
{
    if (Invoke<39, bool>(combo->menu))
    {
        Invoke<348, void>(combo);
        return;
    }
    if (!Invoke<63, bool>(combo->menu))
        return;
    Invoke<139, void>(combo->menu);

    wchar_t itemText[256];
    wchar_t currentText[256];
    Invoke<241, void>(combo, currentText, 255);
    for (int index = 0; index < Invoke<282, int>(combo->menu); ++index)
    {
        int itemIndex = Invoke<283, int>(combo->menu, index);
        auto item = GetItem(combo->menu, itemIndex);
        // The sorted menu lists one live item ID per row.
#ifdef _DEBUG
        assert(item);
#endif
        Invoke<239, void>(item, itemText, 255);
        if (wcscmp(itemText, currentText) == 0)
        {
            if (index >= 0)
            {
                int selected = Invoke<283, int>(combo->menu, index);
                Menu_Select_140510DF0(combo->menu, selected);
            }
            break;
        }
    }
    PrepareCombo_14049BE60(combo);
    Invoke<65, void>(combo);
    Invoke<330, void>(combo, combo->menu);
    Invoke<38, void>(combo->menu, true);
    Invoke<15, void>(combo->menu, false);
    OnMenuOpened_1404FC730(combo);
    Invoke<281, void>(combo->arrow, true);
    Invoke<5, void>(combo);
}
