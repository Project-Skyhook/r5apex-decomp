#include "tier0/platform.h"

namespace
{
struct App
{
    struct Methods
    {
        void* pad00[9];
        void (*OnError)(App*);
        void* pad50[21];
        bool (*IsBlocking)(App*);
    }* methods;
};
extern "C" App g_App_1641E5740;
struct Message
{
    void* window;
    u32 type;
    u64 wparam;
    s64 lparam;
    u32 time;
    int x, y;
};
extern "C" __declspec(dllimport) int PeekMessageA(Message*, void*, u32, u32, u32);
extern "C" __declspec(dllimport) int GetMessageA(Message*, void*, u32, u32);
extern "C" __declspec(dllimport) int TranslateMessage(const Message*);
extern "C" __declspec(dllimport) s64 DispatchMessageA(const Message*);
}

// @decomp va=0x1405191b0 symbol=Win32Surface_PumpMessages status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Win32Surface_PumpMessages(void*)
{
    Message msg;
    auto app = &g_App_1641E5740;
    if (app->methods->IsBlocking(app) || PeekMessageA(&msg, nullptr, 0, 0, 0))
    {
        do
        {
            int result = GetMessageA(&msg, nullptr, 0, 0);
            if (!result)
                break;
            if (result == -1)
            {
                app->methods->OnError(app);
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        } while (PeekMessageA(&msg, nullptr, 0, 0, 0));
    }
}
