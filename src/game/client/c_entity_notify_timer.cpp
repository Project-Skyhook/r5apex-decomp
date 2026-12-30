// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <float.h>

namespace
{
struct ScriptArg { void* object; u32 reserved; u16 flags, kind; };
struct Time { u8 reserved[16]; float now; };
extern "C" Time* g_Time_14171F448;
extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* GetScriptInstance_1407D9330(void*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArg*, int, void*, void*);
}

// @decomp va=0x1407e0300 symbol=NotifyEntityScript_1407E0300 status=cleaned name=NotifyEntityScript subsys=animation
extern "C" DECOMP_NOINLINE void NotifyEntityScript_1407E0300(u8* self)
{
    void* callback = *reinterpret_cast<void**>(self + 0x24a8);
    if (callback)
    {
        void* instance = GetScriptInstance_1407D9330(self);
        ScriptArg arg;
        arg.flags = 0;
        arg.kind = 35;
        arg.object = instance;
        CallScript_141055BF0(g_ClientVM_14D4D9700, callback, &arg, 1, nullptr, nullptr);
    }
    float& last = *reinterpret_cast<float*>(self + 0x2808);
    float& start = *reinterpret_cast<float*>(self + 0x24d0);
    float& delay = *reinterpret_cast<float*>(self + 0x280c);
    if (last <= FLT_EPSILON || g_Time_14171F448->now > last + start + delay)
        last = g_Time_14171F448->now - start;
    self[0x2810] = 1;
}
