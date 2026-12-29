// Source Engine filesystem: AttachInputWindow implementation.
#include "tier0/platform.h"

namespace
{
struct Input
{
    void* vtable;
    void* oldProc;
    void* window;
    char pad[0x176c];
    bool rawInput;
};

struct Command
{
    void (*execute)(void*);
    void* window;
};

struct Queue
{
    void* vtable;
    char* data;
    unsigned offset;
};

struct Device
{
    unsigned short page;
    unsigned short usage;
    unsigned flags;
    void* window;
};
}

extern "C" {
void Submit_1402A0370();
void WindowChanged_14039E250(void*);
void InputWndProc_14039EF90();
void ResetInputState_14039F120(Input*, bool);
extern Queue* (*BeginCommand_14C1DF318)(void (*)(), int, int);
extern void (*FinishCommand_14C1DF328)(int);
__declspec(dllimport) void* GetWindowLongPtr_141296C48(void*, int);
__declspec(dllimport) void SetLastError_1412968E8(unsigned);
__declspec(dllimport) void* SetWindowLongPtr_141296C68(void*, int, void (*)());
extern void* g_Window_141878F10;
extern int (*RegisterDevices_14C199F80)(const Device*, unsigned, unsigned);
}

// @decomp va=0x14039efb0 symbol=AttachInputWindow_14039EFB0 status=cleaned name=AttachInputWindow subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AttachInputWindow_14039EFB0(Input* input, void* window)
{
    if (input->window)
        return;

    Queue* queue = BeginCommand_14C1DF318(Submit_1402A0370, sizeof(Command), 7);
    Command* cmd = reinterpret_cast<Command*>(queue->data + queue->offset);
    cmd->execute = WindowChanged_14039E250;
    cmd->window = window;
    FinishCommand_14C1DF328(sizeof(Command));

    input->oldProc = GetWindowLongPtr_141296C48(window, -4);
    SetLastError_1412968E8(0);
    SetWindowLongPtr_141296C68(window, -4, InputWndProc_14039EF90);
    input->window = window;
    if (input->rawInput)
    {
        Device mouse = { 1, 2, 0x100, g_Window_141878F10 };
        RegisterDevices_14C199F80(&mouse, 1, sizeof(mouse));
    }
    ResetInputState_14039F120(input, true);
}
