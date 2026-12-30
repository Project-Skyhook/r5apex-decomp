#include "tier0/platform.h"

namespace
{
struct Message
{
    void* window;
    u32 message;
    byte payload[36];
};
extern "C" __declspec(dllimport) int PeekMessageW(Message*, void*, u32, u32, u32);
extern "C" __declspec(dllimport) int TranslateMessage(const Message*);
extern "C" __declspec(dllimport) s64 DispatchMessageW(const Message*);
extern "C" __declspec(dllimport) void* GetForegroundWindow();
extern "C" __declspec(dllimport) int TranslateAcceleratorA(void*, void*, Message*);
extern "C" int g_Quit_1635A7508;
extern "C" void* g_Accelerators_1635A7510;
extern "C" bool g_PumpRunning_167171C4A;
}

// @decomp va=0x1403de820 symbol=PumpRenderMessages_1403DE820 status=cleaned name=PumpRenderMessages subsys=rendering
extern "C" DECOMP_NOINLINE void PumpRenderMessages_1403DE820()
{
    Message msg;
again:
    do
    {
        while (PeekMessageW(&msg, nullptr, 0, 0, 1))
        {
            if (static_cast<u16>(msg.message) == 0x12)
                g_Quit_1635A7508 = 1;
            else if (!g_Accelerators_1635A7510)
            {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
                goto again;
            }
            else if (!TranslateAcceleratorA(GetForegroundWindow(), g_Accelerators_1635A7510, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
                goto again;
            }
            else
                goto again;
        }
    } while (g_PumpRunning_167171C4A);
}
