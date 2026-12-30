#include "tier0/platform.h"
#include <intrin.h>

namespace
{
using Execute = byte* (*)(byte*);
using Command = void (*)();

struct AllocBlock
{
    AllocBlock* next;
    u32 capacity;
    u32 used;
};

struct Allocator
{
    void* (*alloc)(Allocator*, u32, u32);
    u32 blockSize;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void* lock);
extern "C" byte* CQ_Exec_Void(byte*);
extern "C" void RenderCommand_1403B51A0();

extern "C" Allocator* g_queueAlloc_1635A6480;
extern "C" u32 g_queueBlockSize_1635A6488;
extern "C" AllocBlock* g_queueCurBlock_1635A6498;
extern "C" void* g_queueLock_1635A64C0;
}

// @decomp va=0x14041f960 symbol=RenderQueue_PushNode_14041F960 status=cleaned name=RenderQueue_PushNode subsys=rendering
extern "C" DECOMP_NOINLINE void RenderQueue_PushNode_14041F960()
{
    AcquireSRWLockExclusive(&g_queueLock_1635A64C0);
    AllocBlock* block = g_queueCurBlock_1635A6498;
    byte* base = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(block))));
    u32 cur = block->used;
    u32 align = (0u - u32(reinterpret_cast<uintptr_t>(base + cur + 0x10))) & 7;
    if (cur + align + 0x18 > block->capacity)
    {
        AllocBlock* newBlock = static_cast<AllocBlock*>(
            g_queueAlloc_1635A6480->alloc(g_queueAlloc_1635A6480, g_queueBlockSize_1635A6488, 8));
        newBlock->next = nullptr;
        newBlock->capacity = g_queueBlockSize_1635A6488 - 0x10;
        newBlock->used = 0;
        g_queueCurBlock_1635A6498->next = newBlock;
        g_queueCurBlock_1635A6498 = newBlock;
        block = newBlock;
    }
    u32 used;
    _addcarry_u32(0, block->used, 0, &used);
    u32 off = _mm_cvtsi128_si32(_mm_cvtsi32_si128(used));
    u8* p = reinterpret_cast<u8*>(block);
    *reinterpret_cast<Execute*>(p + off + 0x10) = CQ_Exec_Void;
    u8* q = p + off + 0x18;
    u32 pad = (0u - u32(reinterpret_cast<uintptr_t>(q))) & 7;
    *reinterpret_cast<Command*>(q + pad) = RenderCommand_1403B51A0;
    g_queueCurBlock_1635A6498->used += pad + 0x10;
    ReleaseSRWLockExclusive(&g_queueLock_1635A64C0);
}
