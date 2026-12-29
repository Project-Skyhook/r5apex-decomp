// @decomp-ltcg
#include "tier0/platform.h"
namespace
{
struct KeyValues;
struct Item { byte gap[0x338]; KeyValues* data; };
struct Node { Item* item; u64 links; };
struct Menu
{
    struct Methods
    {
        void* gap[248];
        void (*Activate)(Menu*, int);
        void* gap2[8];
        void (*Highlight)(Menu*, int);
    }* methods;
    byte pad[0x280];
    Node* nodes;
    byte gap[0x30];
    int* order;
    s64 capacity, grow;
    int count;
    byte gap2[0x3c];
    int active;
};
struct Localize
{
    struct Methods
    {
        void* reserved[14];
        int (*Convert)(Localize*, const wchar_t*, char*, int);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" int IsControl_1411BBDEC(wchar_t);
extern "C" void Panel_PostKeyTyped_1404C7820(Menu*, u16);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);

static FORCEINLINE int Upper(int ch)
{
    return unsigned(ch - 'a') <= 25 ? ch - 32 : ch;
}

static FORCEINLINE bool BeginsWith(const char* text, const char* prefix, size_t length)
{
    do
    {
        int x = *text++, y = *prefix++;
        --length;
        if (x != y)
        {
            x = Upper(x);
            y = Upper(y);
            if (x != y)
                return false;
        }
        if (!x)
            break;
    } while (length);
    return true;
}

static FORCEINLINE bool Matches(Menu* menu, int pos, const char* prefix)
{
    Item* item = menu->nodes[menu->order[pos]].item;
    return BeginsWith(GetString_140474AE0(item->data, "text", ""), prefix, 1);
}

static FORCEINLINE void Select(Menu* menu, int pos)
{
    menu->methods->Highlight(menu, menu->order[pos]);
    menu->methods->Activate(menu, menu->order[pos]);
}
}

// @decomp va=0x1404ba1c0 symbol=MenuKeyTyped_1404BA1C0 status=cleaned name=MenuKeyTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuKeyTyped_1404BA1C0(Menu* menu, wchar_t key)
{
    if (!IsControl_1411BBDEC(key))
    {
        wchar_t input[2] = {key, 0};
        char prefix[2];
        g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, input, prefix, 2);
        int active;
        for (active = 0; active < menu->count; ++active)
            if (menu->order[active] == menu->active)
                goto found;
        active = -1;
    found:

        int count;
        if (active >= 0 && active < (count = *static_cast<volatile int*>(&menu->count)))
        {
            ++active;
            for (int i = active; i != count; ++i)
            {
                if (Matches(menu, i, prefix))
                {
                    Select(menu, i);
                    return;
                }
                count = *static_cast<volatile int*>(&menu->count);
            }
        }
        else
            count = *static_cast<volatile int*>(&menu->count);
        for (int i = 0; i < count && i != active; ++i)
        {
            if (Matches(menu, i, prefix))
            {
                Select(menu, i);
                return;
            }

            count = menu->count;
        }
    }
    else
        Panel_PostKeyTyped_1404C7820(menu, key);
}
