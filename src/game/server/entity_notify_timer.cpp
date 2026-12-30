// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <float.h>

namespace
{
struct ScriptArg { void* object; u32 reserved; u16 flags, kind; };
struct Time { u8 reserved[16]; float now; };
extern "C" Time* g_Time_14D4EC368;
extern "C" void* g_ServerVM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(void*);
extern "C" int ScriptCall_141055BF0(void*, void*, ScriptArg*, int, void*, void*);
}

// @decomp va=0x140b66ee0 symbol=NotifyEntityScript_140B66EE0 status=cleaned name=NotifyEntityScript subsys=animation
extern "C" DECOMP_NOINLINE void NotifyEntityScript_140B66EE0(u8* self)
{
    void* callback = *reinterpret_cast<void**>(self + 0x23a0);
    if (callback)
    {
        void* instance = GetScriptInstance_140B5EB70(self);
        ScriptArg arg;
        arg.flags = 0;
        arg.kind = 35;
        arg.object = instance;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &arg, 1, nullptr, nullptr);
    }
    float& last = *reinterpret_cast<float*>(self + 0x24a8);
    float& start = *reinterpret_cast<float*>(self + 0x23c8);
    float& delay = *reinterpret_cast<float*>(self + 0x24ac);
    if (last <= FLT_EPSILON || g_Time_14D4EC368->now > last + start + delay)
        last = g_Time_14D4EC368->now - start;
    self[0x24b0] = 1;
}
