// Source Engine: Filters incoming keyboard/input events through registered callbacks.
#include "tier0/platform.h"

namespace
{
struct InputEvent
{
    int type;
    int tick;
    int key;
};
struct InputCallbacks
{
    struct Methods
    {
        void* pad[20];
        bool (*handle)(InputCallbacks*, InputEvent*);
        bool (*handle46)(InputCallbacks*, InputEvent*);
        bool (*handle7A)(InputCallbacks*, InputEvent*);
    }* methods;
};
}
extern "C" InputCallbacks g_callbacks_141741310;
extern "C" bool CheckKey_1402420E0(int);

// @decomp va=0x1402423d0 symbol=FilterInputEvent_1402423D0 status=cleaned name=FilterInputEvent subsys=engine_core
extern "C" DECOMP_NOINLINE bool FilterInputEvent_1402423D0(InputEvent* event)
{
    int key = event->key;
    if ((event->type == 0 || event->type == 2) && CheckKey_1402420E0(key))
        return true;
    auto& host = g_callbacks_141741310;
    if (key == 0x7a && host.methods->handle7A(&host, event))
        return true;
    if (host.methods->handle(&host, event))
        return true;
    if (key == 0x46 && host.methods->handle46(&host, event))
        return true;
    return false;
}
