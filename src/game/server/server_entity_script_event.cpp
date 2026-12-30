#include "tier0/platform.h"

namespace
{
struct ScriptEvent
{
    int id;
    u32 reserved;
    const char* data;
    u8 reserved10[8];
    u32 flags;
};
union InputValue
{
    int integer;
    float vector[3];
};
struct InputData
{
    InputValue value;
    u32 reserved;
    u32 handle;
    int type;
};
}

extern "C" float DispatchByPhase_14103EAB0(u8*, const char*);
extern "C" void EventDefault_140CC5EC0(u8*, ScriptEvent*, int);

// @decomp va=0x140df97a0 size=190 symbol=Entity_HandleScriptEvent_140DF97A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_HandleScriptEvent_140DF97A0(u8* self, ScriptEvent* ev, int param)
{
    int id = ev->flags & 0x400 ? u32(ev->id) >> 16 : ev->id;
    switch (id)
    {
    case 0x3ec:
        DispatchByPhase_14103EAB0(self, ev->data);
        break;
    case 0x44c:
    {
        // An empty event carries the integer member of the variant.
        InputData data;
        auto& value = data.value;
        value.integer = 0;
        InputData input;
        input.value = value;
        input.value.integer = 0;
        input.handle = ~0u;
        input.type = 0;
        using AcceptInput = void (*)(u8*, const char*, u8*, u8*, InputData*, int);
        reinterpret_cast<AcceptInput>((*reinterpret_cast<void***>(self))[0x108 / 8])(
            self, ev->data, self, self, &input, 0);
        return;
    }
    }
    EventDefault_140CC5EC0(self, ev, param);
}
