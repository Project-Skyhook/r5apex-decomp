#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Client {
    struct Methods {
        void* slots[18];
        void (*CursorEntered)(Client*);
        void (*CursorExited)(Client*);
    }* methods;
};
struct Panel {
    struct Methods {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
};
struct InputContext {
    byte pad[8];
    bool mousePressed[7];
    bool mouseDouble[7];
    bool mouseDown[7];
    bool mouseReleased[7];
    bool pressed[310];
    bool typed[310];
    bool down[310];
    bool released[310];
    byte reserved[4];
    Panel* keyFocus;
    Panel* previous;
    Panel* focus;
    Panel* over;
    Panel* capture;
    int captureCode;
    int unused;
    Panel* modal;
    int mouseX, mouseY;
    byte pad3[0x50];
    bool held[4][12];
    float nextRepeat[4];
    bool repeat;
    byte reserved2[7];
    int current;
    int pad4;
};
struct Input {
    byte pad[0x368];
    InputContext fallback;
    InputContext* contexts;
    byte pad2[0x40];
    int debug;

    FORCEINLINE InputContext* Current()
    {
        int index = fallback.current;
        return index == -1 ? &fallback : &contexts[index];
    }
};
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
extern "C"
{
    __declspec(dllimport) int QueryPerformanceCounter(s64*);
    __declspec(dllimport) int QueryPerformanceFrequency(s64*);
    extern bool g_TimeReady_16721506D;
    extern s64 g_Frequency_167EDD938;
    extern s64 g_TicksPerMs_167EDD930;
    extern s64 g_BaseCounter_167F4F4C0;
    extern bool g_FixedStep_14D40BAD6;
    extern double g_Time_14D40BAE8;
}

struct CommandLine {
    struct Methods {
        void* slots[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[67];
        void (*SetCursor)(Surface*, int);
    }* methods;
};
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" Surface* surface_14D410958;
extern "C" bool IsAllowed_14051D8A0(Input*, Panel*);
extern "C" bool CanSend_14051D930(Input*, Panel*, bool);
extern "C" void UpdateFocus_14051C2C0(Input*);
extern "C" int MapButton_140229970(int, int);
extern "C" int g_RepeatCodes_141314A68[12];
extern "C" void KeyTyped_14051F750(Input*, int);

static FORCEINLINE bool CanReceive(Input* self, Panel* focus)
{
    Panel* modal = self->Current()->modal;
    return !modal || focus->methods->HasParent(focus, modal);
}

FORCEINLINE double Seconds()
{
    if (!g_TimeReady_16721506D)
    {
        g_TimeReady_16721506D = true;
        QueryPerformanceFrequency(&g_Frequency_167EDD938);
        g_TicksPerMs_167EDD930 = g_Frequency_167EDD938 / 1000;
        QueryPerformanceCounter(&g_BaseCounter_167F4F4C0);
    }
    if (g_FixedStep_14D40BAD6)
    {
        g_Time_14D40BAE8 += 1.0 / 66.0;
        return g_Time_14D40BAE8;
    }
    s64 counter;
    QueryPerformanceCounter(&counter);
    return (counter - g_BaseCounter_167F4F4C0) / double(g_Frequency_167EDD938);
}
}

// @decomp va=0x14051be70 symbol=Input_RunFrame_14051BE70 status=cleaned name=vgui::Input::RunFrame subsys=vgui_and_input
extern "C" void Input_RunFrame_14051BE70(Input* self)
{
    if (self->debug == -1)
    {
        auto command = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        self->debug = command->methods->FindParm(command, "-vguifocus") != 0;
    }
    auto context = self->Current();
    Panel* focus = context->keyFocus;
    if (focus && CanReceive(self, focus) && IsAllowed_14051D8A0(self, focus))
    {
        auto message = new KeyValues("KeyFocusTicked");
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->keyFocus, message, nullptr, 0.0f);
        vgui_1641E5740.methods->Update(&vgui_1641E5740);
    }
    if (context->focus)
    {
        if (CanSend_14051D930(self, context->focus, true))
        {
            auto message = new KeyValues("MouseFocusTicked");
            vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, context->focus, message, nullptr, 0.0f);
            vgui_1641E5740.methods->Update(&vgui_1641E5740);
        }
    }
    else if (context->modal)
        surface_14D410958->methods->SetCursor(surface_14D410958, 2);

    for (int i = 0; i < 7; ++i)
    {
        context->mousePressed[i] = false;
        context->mouseDouble[i] = false;
        context->mouseReleased[i] = false;
    }
    for (int i = 0; i < 310; ++i)
    {
        context->pressed[i] = false;
        context->typed[i] = false;
        context->released[i] = false;
    }
    UpdateFocus_14051C2C0(self);
    if (context->repeat)
    {
        float now = static_cast<float>(Seconds());
        for (int pad = 0; pad < 4; ++pad)
        {
            if (now > context->nextRepeat[pad])
            {
                for (int key = 0; key < 12; ++key)
                {
                    if (context->held[pad][key])
                    {
                        context->nextRepeat[pad] = now + 0.1f;
                        int code = MapButton_140229970(g_RepeatCodes_141314A68[key], pad);
                        if (code)
                            KeyTyped_14051F750(self, code);
                        return;
                    }
                }
            }
        }
    }
}
