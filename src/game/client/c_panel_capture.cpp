#include "tier0/platform.h"

extern "C" void* g_Input_14D40B3B8;
extern "C" void* g_Surface_14D40B3B0;

// @decomp va=0x140926740 symbol=ReleasePanelCapture_140926740 status=cleaned name=ReleasePanelCapture subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleasePanelCapture_140926740(u8* self, int cursor)
{
    self[0x3a8] = 0;
    using SetCapture = void (*)(void*, void*);
    using Notify = void (*)(void*);
    using SetInt = void (*)(void*, int);
    using Handle = void* (*)(void*);
    using SetPos = void (*)(void*, int, int);
    void* input = g_Input_14D40B3B8;
    (*reinterpret_cast<SetCapture**>(input))[2](input, nullptr);
    (*reinterpret_cast<Notify**>(self))[0x8c8 / 8](self);
    (*reinterpret_cast<SetInt**>(self))[0x78 / 8](self, 0);
    input = g_Input_14D40B3B8;
    auto* methods = *reinterpret_cast<SetCapture**>(input);
    void* handle = (*reinterpret_cast<Handle**>(self))[0](self);
    methods[1](input, handle);
    if (cursor)
    {
        void* panel = *reinterpret_cast<void**>(self + 0x3b8);
        (*reinterpret_cast<SetInt**>(panel))[0x220 / 8](panel, cursor);
        void* surface = g_Surface_14D40B3B0;
        (*reinterpret_cast<SetInt**>(surface))[0x218 / 8](surface, cursor);
        if (cursor != 1)
        {
            input = g_Input_14D40B3B8;
            int* position = reinterpret_cast<int*>(self + 0x3c0);
            (*reinterpret_cast<SetPos**>(input))[7](input, position[0], position[1]);
        }
    }
}

// @decomp va=0x1409261c0 symbol=BeginPanelPress_1409261C0 status=cleaned name=BeginPanelPress subsys=client_entities
extern "C" DECOMP_NOINLINE void BeginPanelPress_1409261C0(u8* self)
{
    using Query = bool (*)(u8*);
    using SetInt = void (*)(u8*, int);
    using SetBool = void (*)(u8*, bool);
    using Action = void (*)(u8*);
    using Handle = void* (*)(u8*);
    using Capture = void (*)(void*, void*);
    if (!(*reinterpret_cast<Query**>(self))[0x1f8 / 8](self))
        return;
    if (*reinterpret_cast<int*>(self + 0x330) == 1)
    {
        if ((*reinterpret_cast<Query**>(self))[0x488 / 8](self))
            (*reinterpret_cast<SetInt**>(self))[0x78 / 8](self, 0);
        (*reinterpret_cast<Action**>(self))[0x910 / 8](self);
    }
    else if ((*reinterpret_cast<Query**>(self))[0x908 / 8](self) && !*reinterpret_cast<int*>(self + 0x330))
    {
        if ((*reinterpret_cast<Query**>(self))[0x488 / 8](self))
            (*reinterpret_cast<SetInt**>(self))[0x78 / 8](self, 0);
        (*reinterpret_cast<SetBool**>(self))[0x8f0 / 8](self, true);
        (*reinterpret_cast<Action**>(self))[0x28 / 8](self);
        void* input = g_Input_14D40B3B8;
        auto* methods = *reinterpret_cast<Capture**>(input);
        void* handle = (*reinterpret_cast<Handle**>(self))[0](self);
        methods[2](input, handle);
    }
}
