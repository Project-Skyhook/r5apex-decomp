// Source Engine filesystem: DisconnectController implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Worker
{
    byte lock[0x55];
    bool stop;
    byte pad[0xaa];
    void* volatile threads[2];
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
extern "C" void (*Acquire_141296960)(void*);
extern "C" void (*Release_141296968)(void*);
extern "C" u32 (*Wait_141296880)(void*, u32);
}

// @decomp va=0x1403a2060 symbol=DisconnectController_1403A2060 status=cleaned name=DisconnectController subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DisconnectController_1403A2060(Input* self, Controller* device)
{
    if (device->running)
    {
        Worker& worker = device->worker;
        Acquire_141296960(worker.lock);
        worker.stop = true;
        Release_141296968(worker.lock);

        Wait_141296880(worker.threads[0], ~0u);
        CloseHandle_141296928(worker.threads[0]);
        worker.threads[0] = nullptr;
        Wait_141296880(worker.threads[1], ~0u);
        CloseHandle_141296928(worker.threads[1]);
        worker.threads[1] = nullptr;
        device->running = false;
    }
    device->index = -1;
    device->connected = false;
    --self->count;
}
