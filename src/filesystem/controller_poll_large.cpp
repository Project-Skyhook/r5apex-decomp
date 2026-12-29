// Source Engine filesystem: PollControllers implementation.
#include "tier0/platform.h"

namespace
{
struct Worker
{
    byte lock[0x55];
    bool stop;
    byte pad[0xaa];
    void* threads[2];
};
struct Controller
{
    int index;
    bool connected;
    byte pad[0x50];
    bool running;
    byte tail[0x2a];
    Worker worker;
    byte pad190[0x30];
};
struct Input
{
    byte pad[0xcdc];
    int tick;
    byte padce0[12];
    int count;
    byte padcf0[0x390];
    Controller controllers[4];
    byte pad1780[0x158];
    bool disabled;
};
extern "C" int (*CloseHandle_141296928)(void*);
extern "C" int (*GetState_14C199FA0)(int, void*);
extern "C" void* OpenDevice_14043A1F0(void*);
extern "C" void Connect_1403A1FD0(Input*, Controller*, int);
extern "C" void QueueInput_14039F470(Input*, int, int, int, int, int);
}

// @decomp va=0x1403a0620 symbol=PollControllers_1403A0620 status=cleaned name=PollControllers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void PollControllers_1403A0620(Input* self)
{
    Controller* device = self->controllers;
    for (int i = 0; i < 4; ++i, ++device)
    {
        if (!device->connected && GetState_14C199FA0 && !self->disabled)
        {
            u8 state[16];
            if (GetState_14C199FA0(i, state))
            {
                u8 info[256];
                void* handle = OpenDevice_14043A1F0(info);
                if (handle == reinterpret_cast<void*>(-1))
                    continue;
                CloseHandle_141296928(handle);
            }
            Connect_1403A1FD0(self, device, i);
            if (device->connected)
                QueueInput_14039F470(self, 101, self->tick, i, 0, 0);
        }
    }
}
