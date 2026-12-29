#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyState
{
    byte pad[16];
    int owner;
    byte reserved[15];
    bool disabled;
    byte tail[4];
};
struct InputEvent { int type, tick, key, value, extra; };
template<unsigned offset, class Result, class... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" KeyState g_keys_160676EE0[];
extern "C" void* g_Client_14B37C3C0;
extern "C" void* g_Input_14D40B360;
extern "C" void* g_GameUi_141741310[];
extern "C" void* g_State_141741BA0[];
extern "C" int g_Mode_16073AE08;
extern "C" int g_Condition_14184500C;
extern "C" int g_Size_141741E78[2];
extern "C" void Execute_14020D370(int, const char*, int);
extern "C" void KeyEvent_140242970(InputEvent*, int);
extern "C" void Activate_140298070(bool);
extern "C" bool DispatchInput_1402426D0(InputEvent*, int, bool (*)(InputEvent*));
extern "C" bool Filter_140242540(InputEvent*);
extern "C" bool Filter_1402423D0(InputEvent*);
extern "C" bool Filter_1402424F0(InputEvent*);

static FORCEINLINE bool Release(InputEvent* event)
{
    int key = event->key;
    if (key == -1)
        return false;
    if ((event->type == 1 || event->type == 202 || event->type == 203) && key < 309)
        if (g_keys_160676EE0[key].owner != 6 && g_keys_160676EE0[key].owner)
            return false;
    if (event->type == 1 && g_keys_160676EE0[key].owner == 6)
    {
        g_keys_160676EE0[key].owner = 0;
        return true;
    }
    return false;
}
}

// @decomp va=0x140298120 symbol=UiEvent_140298120 status=cleaned name=UIEventDispatcher subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool UiEvent_140298120(InputEvent* event)
{
    switch (event->type)
    {
    case 0:
    case 1:
    case 2:
        KeyEvent_140242970(event, 0);
        break;
    case 202:
    case 203:
    {
        if (event->key < 107 && g_keys_160676EE0[event->key].disabled)
            break;
        alignas(16) InputEvent copy = *event;
        if (!Release(&copy) &&
            !DispatchInput_1402426D0(&copy, 5, Filter_140242540) &&
            !DispatchInput_1402426D0(&copy, 2, Filter_1402423D0))
            DispatchInput_1402426D0(&copy, 4, Filter_1402424F0);
        break;
    }
    case 3:
        if (g_Client_14B37C3C0 && Call<0x310, bool>(g_Client_14B37C3C0, event))
            break;
        if (g_Input_14D40B360)
            Call<0x670, bool>(g_Input_14D40B360, event);
        break;
    case 215:
        if (event->key == 1 && !Call<0x18, bool>(g_GameUi_141741310) &&
            g_Mode_16073AE08 >= 2 && g_Condition_14184500C == 3)
            Execute_14020D370(0, "gameui_activate", 0);
        break;
    default:
        if (g_Input_14D40B360 && Call<0x670, bool>(g_Input_14D40B360, event))
            break;
        switch (event->type)
        {
        case 100:
        case 103:
            if (Call<0x20, int>(g_State_141741BA0) == 1)
                Call<0x48, void>(g_State_141741BA0, 1);
            break;
        case 2000:
        {
            int x = event->key;
            int y = event->value;
            g_Size_141741E78[0] = x;
            g_Size_141741E78[1] = y;
            break;
        }
        case 2010:
            Activate_140298070(event->key != 0);
            break;
        }
    }
    return false;
}
