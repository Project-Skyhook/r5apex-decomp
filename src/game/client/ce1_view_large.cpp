#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::ViewInput.
// ---------------------------------------------------------------------------

namespace
{
struct ClientMode
{
    byte reserved[40];
    int inputDepth;
};
struct Variant
{
    union
    {
        u64 raw;
        float number;
        bool boolean;
        int integer;
    };
    unsigned data;
    u16 flags;
    u16 type;

    Variant() { type = 0; flags = 0; raw = 0; }
};
struct InputContext
{
    void* key;
    void* view;
    void* move;
    void* reserved;
};
extern "C" InputContext g_Contexts_1647B56A0[];
extern "C" size_t g_Depth_1647B57A0;
extern "C" void* g_VM_14D4D9700;
extern "C" void Call_141055BF0(void*, void*, Variant*, int, Variant*, void*);
extern "C" const char* TypeName_140716240(u16);
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE bool Invoke(void* function, float x, float y)
{
    if (function)
    {
        Variant args[2];
        args[0].number = x;
        args[0].type = 1;
        args[1].number = y;
        args[1].type = 1;
        Variant result;
        Call_141055BF0(g_VM_14D4D9700, function, args, 2, &result, nullptr);
        if (result.type != 6)
            Warning_1408DDB70("HudInputContext: Expected return value type bool. Found %s", TypeName_140716240(result.type));
        else if (result.boolean)
            return true;
    }
    return false;
}
}

// @decomp va=0x1405cd7d0 symbol=ViewInput_1405CD7D0 status=cleaned name=ClientModeShared::ViewInput subsys=client_entities
extern "C" DECOMP_NOINLINE bool ViewInput_1405CD7D0(ClientMode* mode, float x, float y)
{
    if (mode->inputDepth > 0 && g_Depth_1647B57A0)
        return Invoke(g_Contexts_1647B56A0[g_Depth_1647B57A0 - 1].view, x, -y);
    return false;
}
