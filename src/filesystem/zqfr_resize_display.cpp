// Material system: updates display surface dimensions on resize.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Block
{
    Block* next;
    u32 capacity;
    u32 used;
};
struct QueueAllocator
{
    Block* (*Allocate)(QueueAllocator*, u32, u32);
};
struct Resize
{
    void (*callback)(u32, u32);
    u32 width, height;
};
extern "C" {
extern void* g_Window_1671FC580;
extern bool g_Minimized_1671FC590;
extern bool g_Fullscreen_1671FC591;
extern void* g_Device_1671FC598;
extern bool g_Restore_1671FC5B0;
extern byte g_DisplayFlags_14C1DB07C;
extern u32 g_Width_14D3F7F50, g_Height_14D3F7F54;
extern QueueAllocator* g_QueueAllocator_1635A6F40;
extern u32 g_BlockSize_1635A6F48;
extern Block* g_Tail_1635A6F58;
extern u64 g_QueueLock_1635A6F80;
void RunRenderCallbacks_1404036C0();
void ResetWindow_140407330();
void EnqueueRenderCallback_140407D40(void (*)(), int);
void SetDisplay_140407430(u32, u32, bool, bool);
void* CQ_ExecU32U32_140407DB0(byte*);
void ResizeWindow_1404076E0(u32, u32);
__declspec(dllimport) int ShowWindow(void*, int);
__declspec(dllimport) void AcquireSRWLockExclusive(void*);
__declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}
}

// @decomp va=0x1403b9ed0 symbol=HandleDisplayResize_1403B9ED0 status=cleaned name=HandleDisplayResize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void HandleDisplayResize_1403B9ED0(void*, u32 width, u32 height)
{
    if (!g_Device_1671FC598)
        return;
    if (!width && !height)
    {
        g_Minimized_1671FC590 = true;
        return;
    }
    if (g_Minimized_1671FC590)
    {
        RunRenderCallbacks_1404036C0();
        g_Minimized_1671FC590 = false;
        if (g_Restore_1671FC5B0)
        {
            if (g_Device_1671FC598)
                ShowWindow(g_Window_1671FC580, 9);
            return;
        }
    }
    else if (g_Restore_1671FC5B0 && !g_Fullscreen_1671FC591)
    {
        EnqueueRenderCallback_140407D40(ResetWindow_140407330, 0);
        return;
    }
    if (g_Fullscreen_1671FC591)
    {
        SetDisplay_140407430(width, height, false, (g_DisplayFlags_14C1DB07C & 8) != 0);
        return;
    }
    if (width == g_Width_14D3F7F50 && height == g_Height_14D3F7F54)
        return;
    AcquireSRWLockExclusive(&g_QueueLock_1635A6F80);
    Block* block = g_Tail_1635A6F58;
    if (block->used + 32 + (-(u32)(u64(block) + block->used) & 7) > block->capacity)
    {
        block = g_QueueAllocator_1635A6F40->Allocate(g_QueueAllocator_1635A6F40, g_BlockSize_1635A6F48, 8);
        block->next = nullptr;
        block->capacity = g_BlockSize_1635A6F48 - sizeof(Block);
        block->used = 0;
        g_Tail_1635A6F58->next = block;
        g_Tail_1635A6F58 = block;
    }
    auto callback = ResizeWindow_1404076E0;
    _ReadWriteBarrier();
    u64 used = block->used;
    byte* cursor = reinterpret_cast<byte*>(block + 1) + used;
    *reinterpret_cast<decltype(&CQ_ExecU32U32_140407DB0)*>(cursor) = CQ_ExecU32U32_140407DB0;
    u64 base;
    _addcarry_u64(0, u64(block), used, &base);
    cursor = reinterpret_cast<byte*>(base + 16);
    u32 start;
    _addcarry_u32(0, u32(u64(cursor)), 8, &start);
    u32 pad = (-start) & 7;
    Resize* cmd = reinterpret_cast<Resize*>(cursor + pad + 8);
    cmd->callback = callback;
    cmd->width = width;
    cmd->height = height;
    g_Tail_1635A6F58->used += (u32)pad + 24;
    ReleaseSRWLockExclusive(&g_QueueLock_1635A6F80);
}
