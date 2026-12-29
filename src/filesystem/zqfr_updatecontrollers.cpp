// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct State
{
    unsigned packet;
    byte gamepad[12];
};
struct Controller
{
    int index;
    bool connected;
    byte pad[3];
    State frames[2];
    int frame;
    byte pad2[0x29];
    bool running;
    byte pad3[0xaa];
    void* lock;
    byte pad4[0x38];
    State state;
    bool disconnected;
    byte tail[0x6f];
};
struct Input
{
    byte pad[0xcd4];
    int startTick;
    int lastTick;
    int tick;
    byte pad2[0x10];
    byte mappings[4][0xe0];
    byte pad3[0x10];
    Controller controllers[4];
};
static_assert(offsetof(Input, controllers) == 0x1080, "Controller array offset");
static_assert(sizeof(Controller) == 0x1c0, "Controller stride");
extern "C" {
int Milliseconds_140466C70();
extern int (*GetState_14C199FA0)(int, State*);
extern bool g_UseCached_1634F169B;
__declspec(dllimport) void AcquireSRWLockExclusive(void**);
__declspec(dllimport) void ReleaseSRWLockExclusive(void**);
void CloseDevice_1403A2060(Input*, Controller*);
void ResetKeys_1403A0260(Input*, int, int);
void ResetAnalog_1403A0350(Input*, int, int);
void QueueInput_14039F470(Input*, int, int, int, int, int);
void ProcessButtons_1403A24A0(Input*, Controller*);
void ProcessAxes_1403A2390(Input*, Controller*);
}
}

// @decomp va=0x14039fce0 symbol=UpdateControllers_14039FCE0 status=cleaned name=UpdateControllers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UpdateControllers_14039FCE0(Input* self)
{
    self->tick = Milliseconds_140466C70() - self->startTick;
    if (!GetState_14C199FA0)
        return;

    Controller* device = self->controllers;
    for (int i = 0; i < 4; ++i, ++device)
    {
        if (!device->connected)
            continue;
        int result = 0x48f;
        if (GetState_14C199FA0)
        {
            State* frame = &device->frames[device->frame];
            if (device->running)
            {
                if (g_UseCached_1634F169B)
                    result = 0;
                else
                {
                    AcquireSRWLockExclusive(&device->lock);
                    bool disconnected = device->disconnected;
                    *frame = device->state;
                    ReleaseSRWLockExclusive(&device->lock);
                    result = disconnected ? 0x48f : 0;
                }
            }
            else
                result = GetState_14C199FA0(i, frame);
        }
        if (result)
        {
            if (result != 0x48f)
                continue;
            int index = device->index;
            CloseDevice_1403A2060(self, device);
            ResetKeys_1403A0260(self, 115 + 32 * index, 146 + 32 * index);
            ResetKeys_1403A0260(self, 259 + 12 * index, 270 + 12 * index);
            ResetAnalog_1403A0350(self, 2 + 6 * index, 7 + 6 * index);
            memset(self->mappings[index], 0, sizeof(self->mappings[index]));
            QueueInput_14039F470(self, 102, self->tick, index, 0, 0);
        }
        else
        {
            ProcessButtons_1403A24A0(self, device);
            ProcessAxes_1403A2390(self, device);
        }
    }
}
