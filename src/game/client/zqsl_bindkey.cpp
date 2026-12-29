// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Panel
{
    byte pad[0x3e8];
    Object* overlay;
    Object* list;
    int column;
};
struct KeyValues
{
    byte pad[0x18];
    int value;
    byte reserved[0xc];
    byte type;
    byte gap[0xf];
    KeyValues* child;
};
struct Slot { void* panel; byte gap[32]; };
struct View { void* panel; u64 state; };
extern "C" Slot g_Rui_1646E4688[];
extern "C" byte* (*GetField_14D4109F0)(View*, const char*, unsigned, byte);
extern "C" bool EnsureRui_140937EF0(unsigned*, Object*);
extern "C" Object* g_Input_14D40B380;
extern "C" Object* g_Surface_14D40B3B0;
extern "C" const char* g_Columns_14131AB00[2];
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" void ApplyBinding_1409A0AA0(Panel*, KeyValues*, const char*, int, bool);
extern "C" void* g_BindingEvent_1417204E8;
extern "C" void* g_ClientMgr_14D4151F0;
extern "C" void ScriptFireEvent_141055BF0(void*, void*, void*, int, void*, void*);

struct Argument { const char* text; unsigned reserved, type; };
static DECOMP_NOINLINE void Dispatch_1407A7EB0(void*, void* event, void*, void*, void*, const char* name, const char* command)
{
    Argument args[2];
    args[0].text = name;
    args[0].type = 0x220000;
    args[1].text = command;
    args[1].type = 0x220000;
    ScriptFireEvent_141055BF0(g_ClientMgr_14D4151F0, event, args, 2, nullptr, nullptr);
}

}

// @decomp va=0x1409a22c0 symbol=BindPressedKey_1409A22C0 status=cleaned name=KeyboardBindingsPanel::BindPressedKey subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool BindPressedKey_1409A22C0(Panel* self, int key)
{
    if (unsigned(key) - 115 <= 193)
        return false;
    int id = Call<0x928, int>(self->list);
    Call<0x910, void>(self->list, 2);
    auto item = Call<0x868, KeyValues*>(self->list, id);
    if (item)
    {
        const char* sound;
        if (key != -1 && key != 0 && key != 70)
        {
            const char* name = Call<0xc8, const char*>(g_Input_14D40B380, key);
            if (void* event = g_BindingEvent_1417204E8)
            {
                auto command = GetString_140474AE0(item->child, nullptr, "");
                Dispatch_1407A7EB0(nullptr, event, nullptr, nullptr, nullptr, name, command);
            }
            auto primary = GetString_140474AE0(item, g_Columns_14131AB00[0], "");
            if (self->column == 1 && (!*primary || !Compare_140466D30(primary, name)))
                self->column = 0;
            ApplyBinding_1409A0AA0(self, item, name, self->column, true);
            int column = self->column;
            if (auto* field = FindKey_1404744E0(item, "LastBoundColumn", true))
            {
                field->value = column;
                field->type = 2;
            }
            sound = "UI_Menu_Accept";
        }
        else
            sound = "UI_Menu_Back";
        Call<0x338, void>(g_Surface_14D40B3B0, sound);
        Call<0x878, void>(self->list, id);
    }
    Call<0x130, void>(self->overlay, false);
    auto* handle = reinterpret_cast<unsigned*>(reinterpret_cast<byte*>(self->overlay) + 0x280);
    if (EnsureRui_140937EF0(handle, self->overlay) && *handle != ~0u)
    {
        if (void* panel = g_Rui_1646E4688[*handle & 0xfff].panel)
        {
            View view{panel, u64(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)))};
            if (byte* visible = GetField_14D4109F0(&view, "isVisible", 0, 3))
                *visible = 0;
        }
    }
    return true;
}
