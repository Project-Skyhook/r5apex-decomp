#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct StateObj
{
    struct Vtbl
    {
        void* pad0[2];
        void (*Release)(StateObj*); // +0x10
    }* vtbl;
};
struct D3DCtxState
{
    struct Vtbl
    {
        void* pad0[36];
        void (*SetDepthStencilState)(D3DCtxState*, StateObj*, u32 stencilRef); // +0x120
    }* vtbl;
};
struct StateCache
{
    u8 pad00[0xd4d40];
    StateObj* fixed[32];  // +0xd4d40
    u8 pad_d4e40[0xd4f70 - 0xd4e40];
    u64 keys[4];                 // +0xd4f70
    StateObj* objs[4];    // +0xd4f90
};
extern "C" u64 g_curStateKey_163FEA318;
extern "C" StateCache g_stateCache_163F153C0;
struct Cursor { u32 next, generation; };
extern "C" Cursor g_cacheCursor_163FEA370;
extern "C" StateObj* StateObj_Create_14041A870(u64 key);
extern "C" D3DCtxState* g_pImmediateCtxState_14D3F7F10;
}

// @decomp va=0x14041adc0 symbol=Render_SetDepthStencilState status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_SetDepthStencilState(u64 key)
{
    g_curStateKey_163FEA318 = key;
    if ((key & ~0x1full) == 0)
    {
        StateObj* obj = g_stateCache_163F153C0.fixed[key];
        if (!obj)
        {
            obj = StateObj_Create_14041A870(key);
            g_stateCache_163F153C0.fixed[key] = obj;
        }
        g_pImmediateCtxState_14D3F7F10->vtbl->SetDepthStencilState(g_pImmediateCtxState_14D3F7F10, obj, 0);
        return;
    }
    u32 stencilRef = static_cast<u8>(key >> 48);
    u64 maskedKey = key & 0xff00ffffffffffffull;
    u32 cursor = g_cacheCursor_163FEA370.next;
    size_t count = cursor > 4u ? 4u : cursor;
    for (size_t i = 0; i < count; ++i)
    {
        if (g_stateCache_163F153C0.keys[i] == maskedKey)
        {
            g_pImmediateCtxState_14D3F7F10->vtbl->SetDepthStencilState(
                g_pImmediateCtxState_14D3F7F10, g_stateCache_163F153C0.objs[i], stencilRef);
            return;
        }
    }
    u64 packed;
    memcpy(&packed, &g_cacheCursor_163FEA370, sizeof(packed));
    _addcarry_u32(0, cursor, 1, &cursor);
    g_cacheCursor_163FEA370.next = cursor;
    u32 slot = packed & 3u;
    StateObj* old = g_stateCache_163F153C0.objs[slot];
    if (old)
        old->vtbl->Release(old);
    g_stateCache_163F153C0.objs[slot] = StateObj_Create_14041A870(maskedKey);
    g_stateCache_163F153C0.keys[slot] = maskedKey;
    g_pImmediateCtxState_14D3F7F10->vtbl->SetDepthStencilState(
        g_pImmediateCtxState_14D3F7F10, g_stateCache_163F153C0.objs[slot], stencilRef);
}
