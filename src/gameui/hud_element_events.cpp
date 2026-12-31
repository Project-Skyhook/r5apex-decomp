#include "vscript/script_variant.h"

namespace
{
struct ScriptContext { u8 padding[0xfa20]; void* vm; };
struct HudScriptElement
{
    u8 padding[0x30];
    void* object;
    ScriptContext* context;
    u8 padding40[0x128];
    void* events[8][4];
    void* commandHandler;
};
extern "C" void MaybeResetIdleTimer_7a1700();
}

// @decomp va=0x140987290 status=cleaned symbol=HudElement_HandleEvent_140987290 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_HandleEvent_140987290(HudScriptElement* self, s32 event)
{
    if (((static_cast<u32>(event) - 2) & ~3u) == 0 && event != 3)
        MaybeResetIdleTimer_7a1700();
    void* vm = self->context->vm;
    u64 remaining = 4;
    auto** handlers = self->events[event];
    do
    {
        void* handler = *handlers;
        if (handler)
        {
            ScriptCallback::Variant arg;
            arg.object = self->object;
            arg.flags = 0;
            arg.kind = 35;
            ScriptCallback::ScriptCall_141055BF0(vm, handler, &arg, 1, nullptr, nullptr);
        }
        ++handlers;
    } while (--remaining != 0);
}
