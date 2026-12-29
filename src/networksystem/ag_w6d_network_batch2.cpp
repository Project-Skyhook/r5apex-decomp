// Source Engine: Network bytecode VM, serialization, key comparison, and command dispatch helpers.
#include "tier0/platform.h"
#include <string.h>

// =============================================================================
// 0x1402f3230 - Bytecode dispatch loop
// =============================================================================
struct BytecodeCursor
{
    u8* ptr;          // +0x00
    u8  pad08[0x6498];
    u64 stateA;       // +0x64a0
    u64 stateB;       // +0x64a8
};

struct BytecodeStream
{
    u8  pad00[0x10];
    u8* start;        // +0x10
};

struct BytecodeVM
{
    BytecodeStream* stream; // +0x00
    u64 savedA;             // +0x08
    u64 savedB;             // +0x10
    BytecodeCursor* cursor; // +0x18
};

typedef void (__fastcall *BytecodeOpFn)(BytecodeVM* vm);
extern const BytecodeOpFn g_BytecodeOps[256]; // 0x141300a00

// @decomp va=0x1402f3230 symbol=BytecodeVM_Run status=cleaned name=sub_1402f3230 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall BytecodeVM_Run(BytecodeVM* vm, s32 length)
{
    struct Vec2f { float x, y; };
    BytecodeCursor* cursor = vm->cursor;
    Vec2f one = { 1.0f, 1.0f };
    cursor->stateA = *(u64*)&one;
    Vec2f one2 = { 1.0f, 1.0f };
    cursor->stateB = *(u64*)&one2;

    BytecodeCursor* cur = vm->cursor;
    u8* end = vm->stream->start + length;
    u8* p = cur->ptr;
    do
    {
        u8 op = *p++;
        cur->ptr = p;
        g_BytecodeOps[op](vm);
        p = cur->ptr;
    } while (p != end);

    cursor->stateA = vm->savedA;
    cursor->stateB = vm->savedB;
}

// =============================================================================
// 0x140339320 - Write length-prefixed 4-byte-aligned string to dword buffer
// =============================================================================
struct DwordStreamBuf
{
    u32* data;     // +0x00
    u32  pad08;    // +0x08
    u32  cursor;   // +0x0c
};

// @decomp va=0x140339320 symbol=NetBuf_WriteAlignedString status=cleaned name=sub_140339320 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall NetBuf_WriteAlignedString(
    void* /*a1*/, const char** pStr, void* /*a3*/, DwordStreamBuf* buf,
    void* /*a5*/, s32* outIsEmpty)
{
    const char* s = *pStr;
    size_t len = strlen(s);
    u32 nWords = ((u32)len + 3u) >> 2;
    buf->data[buf->cursor] = (u32)len;
    buf->cursor += 1;
    buf->data[buf->cursor - 1 + nWords] = 0;
    memcpy(buf->data + buf->cursor, s, (u32)len);
    buf->cursor += nWords;
    *outIsEmpty = (**pStr == '\0');
}

// =============================================================================
// 0x1402c3f00 - Compare (u64, s16) composite key less-than
// =============================================================================
struct CompositeKey10
{
    u64 hi;
    s16 lo;
};

// @decomp va=0x1402c3f00 symbol=CompositeKey_Less status=cleaned name=sub_1402c3f00 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CompositeKey_Less(const CompositeKey10* a, const CompositeKey10* b)
{
    return (a->hi < b->hi) || (a->hi == b->hi && a->lo < b->lo);
}

// =============================================================================
// 0x1402eca90 - Fibonacci-hash pointer into table by width mode
// =============================================================================
// @decomp va=0x1402eca90 symbol=PtrTable_StoreByWidth status=cleaned name=sub_1402eca90 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall PtrTable_StoreByWidth(
    const u64* keyPtr, void* table, s32 mode, u32 base)
{
    u32 shift = (mode == 2) ? 27u : 28u;
    u32 mask = (mode == 2) ? 0x1fffu : 0xfffu;
    u32 idx = (u32)((*keyPtr * 0xcf1bbcdcbbULL) >> shift) & mask;
    switch (mode)
    {
    case 0:
        ((u64*)table)[idx] = (u64)keyPtr;
        break;
    case 1:
        ((u32*)table)[idx] = (u32)(uintptr_t)keyPtr - base;
        break;
    case 2:
        ((u16*)table)[idx] = (u16)((uintptr_t)keyPtr - base);
        break;
    }
}

// =============================================================================
// 0x1402dbd40 - Dispatch command buffer entries (external table)
// =============================================================================
struct CmdBufHdr2db
{
    u32 count;
    struct Entry { u8 maskIdx; u8 fnIdx; u16 wordLen; } entries[1];
};

struct CmdCtx2db
{
    u8 pad00[0x20];
    u32* masks; // +0x20
};

struct CmdArg2db
{
    u8  pad00[0x54];
    u32 flags; // +0x54
};

typedef void (__fastcall *CmdDispatchFn2db)(CmdCtx2db* ctx, CmdArg2db* arg, const void* data);
extern const CmdDispatchFn2db g_CmdDispatchTable2db[]; // 0x1413007a0

// @decomp va=0x1402dbd40 symbol=CmdBuf_DispatchExt status=cleaned name=sub_1402dbd40 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CmdBuf_DispatchExt(
    CmdCtx2db* ctx, CmdArg2db* arg, const CmdBufHdr2db* buf)
{
    u32* masks = ctx->masks;
    u32 off = (buf->count + 1) * 4;
    for (u32 i = 0; i < buf->count; ++i)
    {
        const CmdBufHdr2db::Entry* e = &buf->entries[i];
        if (arg->flags & masks[e->maskIdx])
            g_CmdDispatchTable2db[e->fnIdx](ctx, arg, (const u8*)buf + off);
        off += (u32)e->wordLen * 4;
    }
}

// =============================================================================
// 0x1402db1a0 - Dispatch command buffer entries (member table)
// =============================================================================
struct CmdCtx2dbB
{
    struct Vtbl { u8 pad00[0x20]; u32* masks; }* vtbl;
    u8  pad08[0x18];
    u32 flags; // +0x20
    u8  pad24[0x22c];
    void (__fastcall **funcs)(CmdCtx2dbB* ctx, const void* data); // +0x250
};

// @decomp va=0x1402db1a0 symbol=CmdBuf_DispatchMember status=cleaned name=sub_1402db1a0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CmdBuf_DispatchMember(
    CmdCtx2dbB* ctx, const CmdBufHdr2db* buf)
{
    u32* masks = ctx->vtbl->masks;
    u32 off = (buf->count + 1) * 4;
    for (u32 i = 0; i < buf->count; ++i)
    {
        const CmdBufHdr2db::Entry* e = &buf->entries[i];
        if (ctx->flags & masks[e->maskIdx])
            ctx->funcs[e->fnIdx](ctx, (const u8*)buf + off);
        off += (u32)e->wordLen * 4;
    }
}
