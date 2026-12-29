#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Input_14D40B3B8;

extern "C"
{
    extern void* g_Surface_14D40B3B0;
    extern void* g_Panels_14D40B358;
    extern void* g_Window_14D40B350;
    extern void* g_System_14D40B380;
    extern bool g_Visible_14171BC8F, g_Locked_14D4109D9;
    extern void* g_Cursor_14D4109E0;
    extern void* g_Default_167F50730;
}

struct Surface
{
    byte reserved[0x114];
    int cursor;
    void* window;
    byte reserved2[0x10140-0x120];
    byte reserved3 : 4;
    byte keyboard : 1;
    byte mouse : 1;

    FORCEINLINE bool Inspect(void* popup)
    {
        bool visible = Call<0x130, bool>(popup);
        void* parent = Call<0x168, void*>(popup);
        while (parent && visible)
        {
            if (!Call<0x130, bool>(parent))
                return false;
            parent = Call<0x168, void*>(parent);
        }
        if (!visible)
            return false;
        mouse = mouse || Call<0x1C0, bool>(popup);
        keyboard = keyboard || Call<0x1B8, bool>(popup);
        return mouse && keyboard;
    }

    FORCEINLINE void Update(void* target)
    {
        if (g_Visible_14171BC8F)
            Call<0x60>(g_Window_14D40B350, target, g_Cursor_14D4109E0);
        else
            Call<0x60>(g_Window_14D40B350, target, nullptr);
    }
    FORCEINLINE void SetCursor(int id)
    {
        if (!g_Locked_14D4109D9 && cursor != id)
        {
            void* target = window;
            void* system = g_Window_14D40B350;
            void* shape = id == 2 ? g_Default_167F50730 : nullptr;
            cursor = id;
            void** table = id != 1 ? *reinterpret_cast<void***>(system) : nullptr;
            g_Visible_14171BC8F = id != 1;
            if (id == 2)
                g_Cursor_14D4109E0 = shape;
            if (g_Visible_14171BC8F)
                reinterpret_cast<void (*)(void*, void*, void*)>(table[12])(system, target, g_Cursor_14D4109E0);
            else
                Call<0x60>(system, target, nullptr);
            Call<0x138>(g_System_14D40B380, g_Visible_14171BC8F);
        }
    }
};
}

// @decomp va=0x140548a40 symbol=CalculateInputNeeds_140548A40 status=cleaned name=CMatSystemSurface__CalculateInputNeeds subsys=physics
extern "C" DECOMP_NOINLINE void CalculateInputNeeds_140548A40(Surface* self)
{
    self->mouse = self->keyboard = false;
    if (Call<0x218, void*>(g_Input_14D40B3B8))
        return;
    int count = Call<0x340, int>(g_Surface_14D40B3B0);
    if (Call<0x200, void*>(g_Input_14D40B3B8))
    {
        self->mouse = Call<0x230, bool>(g_Input_14D40B3B8);
        for (int i = 0; i < count; ++i)
        {
            void* popup = Call<0x348, void*>(g_Surface_14D40B3B0, i);
            if (popup)
            {
                void* modal = Call<0x200, void*>(g_Input_14D40B3B8);
                if (modal)
                {
                    bool include = Call<0x210, bool>(g_Input_14D40B3B8);
                    if (!Call<0x150, bool>(g_Panels_14D40B358, popup, modal))
                        include = !include;
                    if (!include)
                        continue;
                }
            }
            if (self->Inspect(popup))
                break;
        }
    }
    else
    {
        for (int i = 0; i < count; ++i)
        {
            void* popup = Call<0x348, void*>(g_Surface_14D40B3B0, i);
            if (self->Inspect(popup))
                break;
        }
    }
    if (self->mouse)
    {
        Call<0x50>(g_Window_14D40B350, self->window, true);
        void* target = self->window;
        g_Locked_14D4109D9 = false;
        self->Update(target);
        if (self->cursor == 1)
            self->SetCursor(2);
    }
    else
    {
        Call<0x50>(g_Window_14D40B350, self->window, false);
        self->SetCursor(1);
        void* target = self->window;
        g_Locked_14D4109D9 = true;
        self->Update(target);
    }
}
