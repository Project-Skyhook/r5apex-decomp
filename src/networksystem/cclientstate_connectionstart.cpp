// Source Engine: CClientState::ConnectionStart registers client-state net message handlers on a netchan.

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

struct IMemAlloc { void* vtable; };

extern "C" IMemAlloc* g_Global_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" void RegisterNetMsg_140263430(void* netchan, void* msg);
extern "C" void* memset_14119FFD0(void* dst, int val, size_t size);
extern "C" float g_Global_167215070;
extern "C" float g_Global_167215074;
extern "C" float g_Global_167215078;

extern "C" u8 g_Vtbl_141344810;
extern "C" u8 g_Vtbl_141329B60;
extern "C" u8 g_Vtbl_141344CE0;
extern "C" u8 g_Vtbl_14133C5A0;
extern "C" u8 g_Vtbl_141344320;
extern "C" u8 g_Vtbl_141344E48;
extern "C" u8 g_Vtbl_14133F860;
extern "C" u8 g_Vtbl_14133F940;
extern "C" u8 g_Vtbl_1413449D8;
extern "C" u8 g_Vtbl_141344D68;
extern "C" u8 g_Vtbl_141352A28;
extern "C" u8 g_Vtbl_14132B868;
extern "C" u8 g_Vtbl_141344650;
extern "C" u8 g_Vtbl_141344C00;
extern "C" u8 g_Vtbl_14133BD68;
extern "C" u8 g_Vtbl_141344570;
extern "C" u8 g_Vtbl_141345118;
extern "C" u8 g_Vtbl_1413451F8;
extern "C" u8 g_Vtbl_1413440D0;
extern "C" u8 g_Vtbl_1413448B0;
extern "C" u8 g_Vtbl_1413446C0;
extern "C" u8 g_Vtbl_141345268;
extern "C" u8 g_Vtbl_1413445E0;
extern "C" u8 g_Vtbl_141352A98;
extern "C" u8 g_Vtbl_141345188;
extern "C" u8 g_Vtbl_1413442B0;
extern "C" u8 g_Vtbl_141344F28;
extern "C" u8 g_Vtbl_141344EB8;
extern "C" u8 g_Vtbl_141344730;
extern "C" u8 g_Vtbl_141344420;
extern "C" u8 g_Vtbl_1413447A0;
extern "C" u8 g_Vtbl_1413441B0;
extern "C" u8 g_Vtbl_141344C70;
extern "C" u8 g_Vtbl_1413528D8;
extern "C" u8 g_Vtbl_141352B08;
extern "C" u8 g_Vtbl_141339280;
extern "C" u8 g_Vtbl_141344500;
extern "C" u8 g_Vtbl_141344240;
extern "C" u8 g_Vtbl_141344490;

typedef void* (*AllocFn)(IMemAlloc*, size_t);

template <size_t N>
static FORCEINLINE u8* AllocMsgBytes()
{
    IMemAlloc* alloc = g_Global_14D40B538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc_140462930();
        g_Global_14D40B538 = alloc;
    }
    void* mem = reinterpret_cast<AllocFn>(reinterpret_cast<void**>(alloc->vtable)[1])(alloc, N);
    if (N > 0x48)
        memset_14119FFD0(mem, 0, N);
    else
        memset(mem, 0, N);
    return reinterpret_cast<u8*>(mem);
}

// @decomp va=0x1402d1f70 symbol=CClientState_ConnectionStart_1402D1F70 status=cleaned name=CClientState::ConnectionStart subsys=network
extern "C" DECOMP_NOINLINE void CClientState_ConnectionStart_1402D1F70(u8* self, void* netchan)
{
    { // #01 size=0x428 vt=0x141344810 hoff=0x18
        u8* m = AllocMsgBytes<0x428>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344810;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u64*>(m + 0x20) = 0;
            *reinterpret_cast<u64*>(m + 0x18) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    void* handler = self ? (self + 0x10) : nullptr;
    { // #02 size=0x40 vt=0x141329b60 hoff=0x18
        u8* m = AllocMsgBytes<0x40>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141329B60;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u64*>(m + 0x20) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x30) = 0;
            *reinterpret_cast<u32*>(m + 0x38) = 0;
            *reinterpret_cast<u64*>(m + 0x18) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #03 size=0xb0 vt=0x141344ce0 hoff=0x18
        u8* m = AllocMsgBytes<0xb0>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344CE0;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u64*>(m + 0x18) = 0;
            *reinterpret_cast<u8*>(m + 0x28) = 0;
            *reinterpret_cast<u8*>(m + 0x68) = 0;
            *reinterpret_cast<u8*>(m + 0x90) = 0;
            *reinterpret_cast<u8*>(m + 0x91) = 0;
            *reinterpret_cast<u64*>(m + 0x88) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #04 size=0x88 vt=0x14133c5a0 hoff=0x18
        u8* m = AllocMsgBytes<0x88>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_14133C5A0;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 1;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #05 size=0x830 vt=0x141344320 hoff=0x18
        u8* m = AllocMsgBytes<0x830>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344320;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 0;
            *reinterpret_cast<u32*>(m + 0x20) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #06 size=0x828 vt=0x141344e48 hoff=0x18
        u8* m = AllocMsgBytes<0x828>();
        if (m)
        {
            memset_14119FFD0(m, 0, 0x828);
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344E48;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #07 size=0x88 vt=0x14133f860 hoff=0x18
        u8* m = AllocMsgBytes<0x88>();
        if (m)
        {
            memset_14119FFD0(m, 0, 0x88);
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_14133F860;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #08 size=0x50 vt=0x14133f940 hoff=0x18
        u8* m = AllocMsgBytes<0x50>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_14133F940;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0;
            *reinterpret_cast<u32*>(m + 0x40) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #09 size=0x28 vt=0x1413449d8 hoff=0x18
        u8* m = AllocMsgBytes<0x28>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413449D8;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #10 size=0x7d030 vt=0x141344d68 hoff=0x18
        u8* m = AllocMsgBytes<0x7d030>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344D68;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x7d024) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #11 size=0x1b0 vt=0x141352a28 hoff=0x18
        u8* m = AllocMsgBytes<0x1b0>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141352A28;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x50) = 0;
            *reinterpret_cast<u64*>(m + 0x48) = 0;
            *reinterpret_cast<u64*>(m + 0x58) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x60) = 0;
            *reinterpret_cast<u64*>(m + 0x88) = 0;
            *reinterpret_cast<u32*>(m + 0x90) = 0;
            *reinterpret_cast<u32*>(m + 0x94) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x98) = 0;
            *reinterpret_cast<u8*>(m + 0x9c) = 0;
            *reinterpret_cast<u8*>(m + 0x9d) = 1;
            *reinterpret_cast<u64*>(m + 0xa0) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #12 size=0x90 vt=0x14132b868 hoff=0x18
        u8* m = AllocMsgBytes<0x90>();
        if (m)
        {
            memset_14119FFD0(m, 0, 0x90);
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_14132B868;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x38) = 0;
            *reinterpret_cast<u64*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x40) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x48) = 0;
            *reinterpret_cast<u64*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u32*>(m + 0x7c) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x80) = 0;
            *reinterpret_cast<u8*>(m + 0x84) = 0;
            *reinterpret_cast<u8*>(m + 0x85) = 1;
            *reinterpret_cast<u64*>(m + 0x88) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #13 size=0x70 vt=0x141344650 hoff=0x18
        u8* m = AllocMsgBytes<0x70>();
        if (m)
        {
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344650;
            _WriteBarrier();
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #14 size=0x78 vt=0x141344c00 hoff=0x18
        u8* m = AllocMsgBytes<0x78>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344C00;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x38) = 0;
            *reinterpret_cast<u64*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x40) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x48) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #15 size=0x90 vt=0x14133bd68 hoff=0x18
        u8* m = AllocMsgBytes<0x90>();
        if (m)
        {
            memset_14119FFD0(m, 0, 0x90);
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_14133BD68;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x38) = 0;
            *reinterpret_cast<u64*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x40) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x48) = 0;
            *reinterpret_cast<u64*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u32*>(m + 0x7c) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x80) = 0;
            *reinterpret_cast<u8*>(m + 0x84) = 0;
            *reinterpret_cast<u8*>(m + 0x85) = 1;
            *reinterpret_cast<u64*>(m + 0x88) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #16 size=0x38 vt=0x141344570 hoff=0x18
        u8* m = AllocMsgBytes<0x38>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344570;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<u8*>(m + 0x20) = 0;
            *reinterpret_cast<float*>(m + 0x24) = g_Global_167215070;
            *reinterpret_cast<float*>(m + 0x28) = g_Global_167215074;
            *reinterpret_cast<float*>(m + 0x2c) = g_Global_167215078;
            *reinterpret_cast<u64*>(m + 0x30) = 0xffffffffffffffffull;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #17 size=0x30 vt=0x141345118 hoff=0x18
        u8* m = AllocMsgBytes<0x30>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141345118;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #18 size=0x40 vt=0x1413451f8 hoff=0x18
        u8* m = AllocMsgBytes<0x40>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413451F8;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 1;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #19 size=0xa8 vt=0x1413440d0 hoff=0x18
        u8* m = AllocMsgBytes<0xa8>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413440D0;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
            *reinterpret_cast<u64*>(m + 0x88) = 0;
            *reinterpret_cast<u64*>(m + 0x90) = 0;
            *reinterpret_cast<u64*>(m + 0x98) = 0;
            *reinterpret_cast<u64*>(m + 0xa0) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #20 size=0xd8 vt=0x1413448b0 hoff=0x18
        u8* m = AllocMsgBytes<0xd8>();
        if (m)
        {
            memset_14119FFD0(m, 0, 0xd8);
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413448B0;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x80) = 0;
            *reinterpret_cast<u64*>(m + 0x78) = 0;
            *reinterpret_cast<u64*>(m + 0x88) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x90) = 0;
            *reinterpret_cast<u64*>(m + 0xb8) = 0;
            *reinterpret_cast<u32*>(m + 0xc0) = 0;
            *reinterpret_cast<u32*>(m + 0xc4) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0xc8) = 0;
            *reinterpret_cast<u8*>(m + 0xcc) = 0;
            *reinterpret_cast<u8*>(m + 0xcd) = 1;
            *reinterpret_cast<u64*>(m + 0xd0) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #21 size=0x38 vt=0x1413446c0 hoff=0x18
        u8* m = AllocMsgBytes<0x38>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413446C0;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 0;
            *reinterpret_cast<u32*>(m + 0x28) = 0;
            *reinterpret_cast<u32*>(m + 0x2c) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u8*>(m + 0x31) = 0;
            *reinterpret_cast<u32*>(m + 0x34) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #22 size=0x90 vt=0x141345268 hoff=0x18
        u8* m = AllocMsgBytes<0x90>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141345268;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 0;
            *reinterpret_cast<u32*>(m + 0x88) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #23 size=0x30 vt=0x1413445e0 hoff=0x18
        u8* m = AllocMsgBytes<0x30>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413445E0;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<u32*>(m + 0x28) = 1;
            *reinterpret_cast<u64*>(m + 0x20) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #24 size=0x28 vt=0x141352a98 hoff=0x20
        u8* m = AllocMsgBytes<0x28>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141352A98;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u64*>(m + 0x18) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x20) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #25 size=0x28 vt=0x141345188 hoff=0x18
        u8* m = AllocMsgBytes<0x28>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141345188;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #26 size=0x78 vt=0x1413442b0 hoff=0x18
        u8* m = AllocMsgBytes<0x78>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413442B0;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0;
            *reinterpret_cast<u64*>(m + 0x48) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x50) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #27 size=0x18030 vt=0x141344f28 hoff=0x18
        u8* m = AllocMsgBytes<0x18030>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344F28;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #28 size=0x138 vt=0x141344eb8 hoff=0x18
        u8* m = AllocMsgBytes<0x138>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344EB8;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #29 size=0x28 vt=0x141344730 hoff=0x18
        u8* m = AllocMsgBytes<0x28>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344730;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #30 size=0x48 vt=0x141344420 hoff=0x18
        u8* m = AllocMsgBytes<0x48>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344420;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            u64* sub = reinterpret_cast<u64*>(m + 0x20);
            if (sub) memset(sub, 0, 8);
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0;
            *reinterpret_cast<u32*>(m + 0x40) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #31 size=0x88 vt=0x1413447a0 hoff=0x18
        u8* m = AllocMsgBytes<0x88>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413447A0;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 1;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #32 size=0x88 vt=0x1413441b0 hoff=0x18
        u8* m = AllocMsgBytes<0x88>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413441B0;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #33 size=0x88 vt=0x141344c70 hoff=0x18
        u8* m = AllocMsgBytes<0x88>();
        if (m)
        {
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344C70;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
            *reinterpret_cast<u8*>(m + 0xc) = 1;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #34 size=0x60 vt=0x1413528d8 hoff=0x18
        u8* m = AllocMsgBytes<0x60>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_1413528D8;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
            *reinterpret_cast<u8*>(m + 0x20) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #35 size=0x28 vt=0x141352b08 hoff=0x18
        u8* m = AllocMsgBytes<0x28>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141352B08;
            _WriteBarrier();
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
            *reinterpret_cast<u64*>(m + 0x20) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #36 size=0x88 vt=0x141339280 hoff=0x18
        u8* m = AllocMsgBytes<0x88>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            _WriteBarrier();
            *reinterpret_cast<void**>(m) = &g_Vtbl_141339280;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u8*>(m + 0x30) = 0;
            *reinterpret_cast<u64*>(m + 0x28) = 0;
            *reinterpret_cast<u64*>(m + 0x38) = 0xffffffffffffffffull;
            *reinterpret_cast<u64*>(m + 0x40) = 0;
            *reinterpret_cast<u64*>(m + 0x68) = 0;
            *reinterpret_cast<u32*>(m + 0x70) = 0;
            *reinterpret_cast<u32*>(m + 0x74) = 0xffffffff;
            *reinterpret_cast<u32*>(m + 0x78) = 0;
            *reinterpret_cast<u8*>(m + 0x7c) = 0;
            *reinterpret_cast<u8*>(m + 0x7d) = 1;
            *reinterpret_cast<u64*>(m + 0x80) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #37 size=0x130 vt=0x141344500 hoff=0x18
        u8* m = AllocMsgBytes<0x130>();
        if (m)
        {
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344500;
            _WriteBarrier();
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<u64*>(m + 0x20) = 0;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #38 size=0xa0 vt=0x141344240 hoff=0x18
        u8* m = AllocMsgBytes<0xa0>();
        if (m)
        {
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344240;
            _WriteBarrier();
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<u32*>(m + 0x8) = 2;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
    { // #39 size=0x228 vt=0x141344490 hoff=0x18
        u8* m = AllocMsgBytes<0x228>();
        if (m)
        {
            *reinterpret_cast<u8*>(m + 0xc) = 1;
            *reinterpret_cast<void**>(m) = &g_Vtbl_141344490;
            _WriteBarrier();
            *reinterpret_cast<u32*>(m + 0x8) = 0;
            *reinterpret_cast<u64*>(m + 0x10) = 0;
            *reinterpret_cast<u64*>(m + 0x20) = 0;
            *reinterpret_cast<u8*>(m + 0x28) = 0;
        }
        else
        {
            m = nullptr;
        }
        *reinterpret_cast<void**>(m + 0x18) = self ? (self + 0x10) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }
}
