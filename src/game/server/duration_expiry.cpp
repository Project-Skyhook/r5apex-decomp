// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CBaseEnt
{
    u8 pad[0x7224];
    float m_flStartTime;
    float m_flDuration;
};
struct Globals { u8 pad[0x10]; float curtime; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void* g_pTimerCallback_141729508;
extern "C" void* g_pScriptVM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(CBaseEnt*);
}

namespace
{
struct ScriptArg
{
    union
    {
        void* pointer;
        u64 bits;
        float number;
    };
    u32 reserved;
    u32 type;
};

extern "C" void ScriptCall_141055BF0(void*, void*, ScriptArg*, int, void*, void*);
}

static DECOMP_NOINLINE void InvokePointerFloat_140A1B090(
    void* vm, void* callback, ScriptArg*, int, void* result, void* object, float number)
{
    ScriptArg args[2]{};
    args[1].bits = 0;
    args[0].pointer = object;
    args[1].number = number;
    args[0].type = 0x230000;
    args[1].type = 0x10000;
    ScriptCall_141055BF0(vm, callback, args, 2, result, nullptr);
}

// @decomp va=0x140dda000 size=137 symbol=CheckDurationExpiry_140DDA000 status=cleaned name=sub_140dda000 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CheckDurationExpiry_140DDA000(CBaseEnt* self)
{
    if (self->m_flDuration >= 0.0f && self->m_flStartTime >= 0.0f &&
        gpGlobals_14D4EC368->curtime > self->m_flStartTime + self->m_flDuration)
    {
        if (g_pTimerCallback_141729508)
        {
            void* inst = GetScriptInstance_140B5EB70(self);
            void* vm = g_pScriptVM_14D4EA680;
            void* callback = g_pTimerCallback_141729508;
            // Keep the null result slot in the seven-argument LTCG call.
            void* result = reinterpret_cast<void*>(_byteswap_uint64(0));
            InvokePointerFloat_140A1B090(vm, callback, nullptr, 2, result, inst, self->m_flDuration);
        }
        self->m_flDuration = -1.0f;
    }
}
