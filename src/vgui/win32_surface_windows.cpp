#include "tier0/platform.h"

namespace
{
struct Window
{
    void* handle;
};
struct Client
{
    struct Methods
    {
        void* pad00[15];
        void (*SetActive)(Client*, bool);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* pad00[2];
        Window* (*GetWindow)(Panel*);
        void* pad18[42];
        Panel* (*GetParent)(Panel*);
        void (*BringToFront)(Panel*);
        void* pad178[1];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
    byte pad08[0x38];
    Client* client;
};
struct Surface
{
    struct Methods
    {
        void* pad00[57];
        void (*Flash)(Surface*, Panel*);
    }* methods;
    byte pad08[0x11c];
    bool unicode;
};
struct Input
{
    struct Methods
    {
        void* pad00[21];
        Panel* (*GetModal)(Input*);
    }* methods;
};

extern "C" Input g_Input_1641E58D0;
extern "C" Surface g_Surface_1641E5540;
extern "C" __declspec(dllimport) int WideCharToMultiByte(u32, u32, const wchar_t*, int, char*, int, const char*, int*);
extern "C" __declspec(dllimport) int SetWindowTextW(void*, const wchar_t*);
extern "C" __declspec(dllimport) int SetWindowTextA(void*, const char*);
extern "C" __declspec(dllimport) int GetWindowLongA(void*, int);
extern "C" __declspec(dllimport) int SetWindowLongA(void*, int, int);

static FORCEINLINE Panel* WindowOwner(Panel* panel)
{
    while (panel && !panel->methods->GetWindow(panel))
        panel = panel->methods->GetParent(panel);
    return panel;
}
}

// @decomp va=0x140517250 symbol=Win32Surface_SetTitle status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Win32Surface_SetTitle(Surface* self, Panel* panel, const wchar_t* title)
{
    panel = WindowOwner(panel);
    if (!panel)
        return;
    if (self->unicode)
    {
        SetWindowTextW(panel->methods->GetWindow(panel)->handle, title);
    }
    else
    {
        char buffer[512];
        WideCharToMultiByte(0, 0, title, -1, buffer, sizeof(buffer), nullptr, nullptr);
        SetWindowTextA(panel->methods->GetWindow(panel)->handle, buffer);
    }
}

// @decomp va=0x140517320 symbol=Win32Surface_SetToolWindow status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Win32Surface_SetToolWindow(Surface*, Panel* panel, bool state)
{
    panel = WindowOwner(panel);
    if (!panel || !panel->methods->GetWindow(panel))
        return;
    if (state)
    {

        void* handle = panel->methods->GetWindow(panel)->handle;
        Window* window = panel->methods->GetWindow(panel);
        int style = GetWindowLongA(handle, -20) | 0x80;
        SetWindowLongA(window->handle, -20, style);
    }
    else
    {
        void* handle = panel->methods->GetWindow(panel)->handle;
        Window* window = panel->methods->GetWindow(panel);
        int style = GetWindowLongA(handle, -20) & ~0x80;
        SetWindowLongA(window->handle, -20, style);
    }
}

// @decomp va=0x140518470 symbol=Win32Surface_ActivatePanel status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Win32Surface_ActivatePanel(Surface*, Panel* panel)
{
    panel = WindowOwner(panel);
    if (!panel)
        return;
    if (panel->methods->GetWindow(panel) && panel->methods->HasParent(panel, panel))
    {
        if (g_Input_1641E58D0.methods->GetModal(&g_Input_1641E58D0) &&
            !panel->methods->HasParent(panel, g_Input_1641E58D0.methods->GetModal(&g_Input_1641E58D0)))
        {
            g_Surface_1641E5540.methods->Flash(&g_Surface_1641E5540, g_Input_1641E58D0.methods->GetModal(&g_Input_1641E58D0));
        }
        else
        {
            panel->methods->BringToFront(panel);
            return;
        }
    }
    panel->client->methods->SetActive(panel->client, false);
}
