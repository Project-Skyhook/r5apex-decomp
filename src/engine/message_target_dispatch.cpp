#include "tier0/platform.h"

namespace
{
struct Display
{
    using GetInfo = const u8* (*)(Display*);
    GetInfo* vtable;
};

struct MessageTarget
{
    struct Methods
    {
        void* pad00[2];
        void (*Bind)(MessageTarget*, void*, s32);
        void* pad18[17];
        void (*Select)(MessageTarget*, s32, u8);
    }* vtable;
};

struct Message
{
    u64 pad00;
    s16 index;
};

struct State
{
    u8 pad00[0x178];
    void* binding;
};

extern "C" Display* g_Display_14D40B378;
extern "C" State* g_State_141740D58;
}

// @decomp va=0x14022e520 symbol=MsgTarget_Dispatch status=cleaned name=sub_14022e520 subsys=engine_core
extern "C" DECOMP_NOINLINE void MsgTarget_Dispatch(MessageTarget* self, const Message* msg)
{
    Display* display = g_Display_14D40B378;
    const u8 mode = display->vtable[0xe8 / 8](display)[0x22];
    auto select = self->vtable->Select;
    if (mode == 1)
    {
        select(self, -1, mode);
        self->vtable->Bind(self, nullptr, 0xffff);
    }
    else
    {
        select(self, msg->index, mode);
        self->vtable->Bind(self, g_State_141740D58->binding, 0);
    }
}
