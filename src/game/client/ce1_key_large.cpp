#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::HudElementKeyInput.
// ---------------------------------------------------------------------------

namespace
{
struct ClientMode
{
    struct Methods
    {
        void* slots[28];
        int (*KeyInput)(ClientMode*, bool, int, const char*);
    }* methods;
    byte reserved[32];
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

static FORCEINLINE bool Invoke(void* function, int key)
{
    if (function)
    {
        Variant args[1];
        Variant result;
        args[0].integer = key;
        args[0].type = 5;
        Call_141055BF0(g_VM_14D4D9700, function, args, 1, &result, nullptr);
        if (result.type != 6)
            Warning_1408DDB70("HudInputContext: Expected return value type bool. Found %s", TypeName_140716240(result.type));
        else if (result.boolean)
            return true;
    }
    return false;
}
}

extern "C" ClientMode g_Fullscreen_141F29880;
extern "C" byte __ImageBase;

// @decomp va=0x1405cd6b0 symbol=HudElementKeyInput_1405CD6B0 status=cleaned name=ClientModeShared::HudElementKeyInput subsys=client_entities
extern "C" DECOMP_NOINLINE int HudElementKeyInput_1405CD6B0(ClientMode* mode, bool down, int code, const char* binding)
{
    if (&g_Fullscreen_141F29880 != mode &&
        !g_Fullscreen_141F29880.methods->KeyInput(&g_Fullscreen_141F29880, down, code, binding))
        return 0;
    if (mode->inputDepth <= 0)
        return 1;
    if (down && g_Depth_1647B57A0)
    {
        const int* keys = reinterpret_cast<const int*>(&__ImageBase + 0x28590E90);
        const InputContext* contexts = reinterpret_cast<const InputContext*>(&__ImageBase + 0x247B56A0);
        int key = keys[code];
        if (key >= 0 && Invoke(contexts[g_Depth_1647B57A0 - 1].key, key))
            return 0;
    }
    return 1;
}
