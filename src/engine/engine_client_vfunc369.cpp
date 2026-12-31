#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"
extern "C" {
    __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
    __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);
}
struct NetMsgVtbl_Q {
    void* pad0[5]; void (*WriteToBuffer)(void*, void*); bool (*IsReliable)(void*);
    void* pad1[1]; u32 (*GetSize)(void*); void (*Prepare)(void*);
};
struct NetChanBuf_Q { u8 pad0[0x0c]; s32 curBit; s32 maxBits; u8 overflow; u8 pad15[3]; };
struct NetChan_Q {
    u8 pad0[0x20]; void* srwLock; NetChanBuf_Q reliable; u8 pad40[0x20];
    NetChanBuf_Q unreliable; u8 pad78[0x1ab0 - 0x78]; s32 active;
};
extern "C" NetChan_Q* g_Channel_14180A0F0;
extern "C" NetMsgVtbl_Q g_MsgVtable_14132A118;
extern "C" void (*g_MsgInit_14132A148)(void*);
extern "C" void WriteCheckedBits_1401F9620(NetChanBuf_Q* buf, u32 bits, s32 type);
struct ScopedSRW {
    void* l;
    FORCEINLINE ScopedSRW(void* p) : l(p) { AcquireSRWLockExclusive(l); }
    FORCEINLINE ~ScopedSRW() { ReleaseSRWLockExclusive(l); }
};

struct CMsg { NetMsgVtbl_Q* vtbl; s32 f08; u8 b0c; u8 pad0d[3]; u64 f10; u64 pad18; u32 a, b, c, d;  };
// @decomp va=0x1401ffef0 symbol=CEngineClient_vfunc_369 status=cleaned name=CEngineClient::vfunc_369 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_369(void*, u32 a, u32 b, u32 c, u32 d) {
    NetChan_Q* chan = g_Channel_14180A0F0;
    struct Frame { u8 leading[16]; CMsg payload; } frame;
    CMsg& msg = frame.payload;
    msg.f08 = 0; msg.f10 = 0; msg.vtbl = &g_MsgVtable_14132A118;
    msg.d = d; msg.b0c = 1; msg.a = a; msg.b = b; msg.c = c;
    if (!chan->active) return;
    g_MsgInit_14132A148(&msg); _ReadWriteBarrier();
    NetChanBuf_Q* other = PointerOps::ThroughCarry(&chan->unreliable);
    NetChanBuf_Q* buf = &chan->reliable;
    if (buf == other && ((buf->curBit - buf->maxBits) & ~7) < 0x800) return;
    ScopedSRW g(&chan->srwLock);
    msg.vtbl->Prepare(&msg);
    u32 bits = msg.vtbl->GetSize(&msg);
    WriteCheckedBits_1401F9620(buf, bits, 7);
    if (!buf->overflow) msg.vtbl->WriteToBuffer(&msg, buf);
}
