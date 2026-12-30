#include <intrin.h>
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace QueuedPlayback
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;
};
}

namespace
{
using QueuedPlayback::CommandBuffer;
struct WindowCommand
{
    void (*execute)(int, int, bool, bool);
    int width;
    int height;
    bool windowed;
    bool borderless;
};

struct CommandLine
{
    void** vtable;
    int GetInt(const char* name, int fallback)
    {
        using Fn = int (*)(CommandLine*, const char*, int);
        return reinterpret_cast<Fn>(vtable[8])(this, name, fallback);
    }
};

extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" HWND g_GameWindow_141741E60;
extern "C" void IssueQueuedCall_1402A1120(CommandBuffer*);
extern "C" int (*g_IsQueued_14C1DF2F8)();
extern "C" CommandBuffer* (*g_Reserve_14C1DF318)(void (*)(CommandBuffer*), int, int);
extern "C" void (*g_Commit_14C1DF328)(int);
extern "C" void (*g_Flush_14C1DF330)();

FORCEINLINE CommandLine* Commands()
{
    CommandLine* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    return cmd;
}
}

// @decomp va=0x140299fb0 symbol=SetGameWindowBounds_140299FB0 status=cleaned name=SetGameWindowBounds subsys=engine_core
extern "C" DECOMP_NOINLINE void SetGameWindowBounds_140299FB0(int width, int height, bool windowed, bool borderless)
{
    if (g_IsQueued_14C1DF2F8())
    {
        auto* bufferInput = g_Reserve_14C1DF318(IssueQueuedCall_1402A1120, sizeof(WindowCommand), 7);
        const u64 bufferBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(bufferInput)));
        CommandBuffer* buffer = reinterpret_cast<CommandBuffer*>(bufferBits);
        auto* command = reinterpret_cast<WindowCommand*>(buffer->data + buffer->writeOffset);
        memset(&command->width, 0, sizeof(WindowCommand) - sizeof(command->execute));
        command->execute = SetGameWindowBounds_140299FB0;
        command->width = width;
        command->height = height;
        command->windowed = windowed;
        command->borderless = borderless;
        g_Commit_14C1DF328(sizeof(WindowCommand));
        g_Flush_14C1DF330();
        return;
    }

    height = static_cast<int>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(height))));
    DWORD style = borderless ? WS_POPUP | WS_CLIPSIBLINGS :
        WS_POPUP | WS_CLIPSIBLINGS | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    DWORD exStyle = borderless ? WS_EX_APPWINDOW :
        WS_EX_APPWINDOW | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE;
    int x, y;
    if (windowed)
    {
        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);
        RECT rect;
        rect.left = (screenWidth - width) / 2;
        rect.top = (screenHeight - height) / 2;
        rect.right = rect.left + width;
        rect.bottom = rect.top + height;
        AdjustWindowRectEx(&rect, style, FALSE, exStyle);
        x = Commands()->GetInt("-x", max(rect.left, 0));
        y = Commands()->GetInt("-y", max(rect.top, 0));
        width = rect.right - rect.left;
        height = rect.bottom - rect.top;
    }
    else
    {
        y = x = 0;
    }
    SetWindowLongA(g_GameWindow_141741E60, GWL_STYLE, style);
    SetWindowLongA(g_GameWindow_141741E60, GWL_EXSTYLE, exStyle);
    SetWindowPos(g_GameWindow_141741E60, nullptr, x < 0 ? 0 : x, y < 0 ? 0 : y,
                 width < 0 ? 0 : width, height < 0 ? 0 : height, SWP_NOZORDER);
}
