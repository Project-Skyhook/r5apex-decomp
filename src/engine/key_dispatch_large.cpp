// Source Engine: Key_Event routing and filtered input event dispatch keyed by owner slot.

#include "tier0/platform.h"

namespace
{
struct KeyState
{
    u8 pad[16];
    int owner;
    u8 reserved[20];
};
struct KeyEvent
{
    const char* binding;
    int key;
    bool down;
};
struct InputEvent
{
    int type;
    int tick;
    int key;
};
struct InputClient
{
    struct Methods
    {
        void* pad[24];
        int (*event)(InputClient*, bool, int, const char*);
    }* methods;
};
}
extern "C" KeyState g_keys_160676EE0[];
extern "C" InputClient* g_client_14B37C3C0;
extern "C" bool HandleKey_140242570(KeyEvent*);
extern "C" bool FilterKey_140242470(KeyEvent*, int, bool (*)(KeyEvent*));

// @decomp va=0x1402427a0 symbol=Key_Event_1402427A0 status=cleaned name=Key_Event subsys=engine_core
extern "C" DECOMP_NOINLINE void Key_Event_1402427A0(KeyEvent* event)
{
    int key = event->key;
    int current = g_keys_160676EE0[key].owner;
    bool handled = false;
    if (event->down || !current || current == 4)
    {
        auto* client = g_client_14B37C3C0;
        handled = client && client->methods->event(client, event->down, event->key, event->binding) == 0;
        if (event->down)
        {
            if (handled)
                g_keys_160676EE0[key].owner = 4;
        }
        else if (g_keys_160676EE0[key].owner == 4)
        {
            g_keys_160676EE0[key].owner = 0;
            return;
        }
    }
    if (!handled && event->key != 0x46 && event->key != 0x7a)
        FilterKey_140242470(event, 1, HandleKey_140242570);
}


// @decomp va=0x1402426d0 symbol=DispatchInput_1402426D0 status=cleaned name=DispatchInput_1402426D0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool DispatchInput_1402426D0(InputEvent* event, int owner, bool (*callback)(InputEvent*))
{
    int key = event->key;
    if (key == -1)
        return false;
    if ((event->type == 1 || event->type == 202 || event->type == 203) && key < 309)
    {
        if (g_keys_160676EE0[key].owner != owner && g_keys_160676EE0[key].owner)
            return false;
    }
    bool handled = callback(event);
    if (event->type == 0 || event->type == 2)
    {
        if (handled)
            g_keys_160676EE0[key].owner = owner;
    }
    else if (event->type == 1 && g_keys_160676EE0[key].owner == owner)
    {
        g_keys_160676EE0[key].owner = 0;
        handled = true;
    }
    return handled;
}
