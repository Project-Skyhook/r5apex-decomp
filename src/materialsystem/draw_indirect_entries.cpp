// Material system: renders instanced entries via indirect draw calls.
#include "tier0/platform.h"

namespace
{
struct TexSlot
{
    byte pad0[0x18];
    void* srv;      // 0x18
    byte pad20[0x2c];
    u8 flag4c;      // 0x4c
    byte pad4d[3];
    u16 flag50;     // 0x50
    byte tail[6];
};

struct ShaderPack
{
    byte pad0[0x10];
    void** shaders; // 0x10
};

struct ShaderState
{
    byte pad0[0x104];
    byte cb1[0x104]; // 0x104
    byte cb2[0x104]; // 0x208
    byte cb0[0x106]; // 0x30c
    u16 ids[1];      // 0x412
};

struct PsObj
{
    byte pad0[0x168];
    void* srv;      // 0x168
};

struct Owner
{
    PsObj* psObjs[4];   // 0x00
    byte pad20[0x40];
    ShaderPack* vs;     // 0x60
    ShaderPack* gs;     // 0x68
    ShaderPack* ps;     // 0x70
    byte pad78[8];
    u8 stateIdx;        // 0x80
    u8 psSrvCount;      // 0x81
    byte pad82[6];
    void* cbuf88;       // 0x88
    ShaderState* state; // 0x90
};

struct HolderSub8
{
    byte pad0[0x200];
    void* cbuf200;  // 0x200
};

struct HolderSub10
{
    void* cbuf0;    // 0x00
    byte pad8[0x18];
    void* vsSrv20;  // 0x20
    byte pad28[8];
    void* psSrv30;  // 0x30
};

struct HolderParams
{
    byte pad0[0x10];
    float weight;   // 0x10
};

struct Holder
{
    Owner* owner;       // 0x00
    HolderSub8* sub8;   // 0x08
    HolderSub10* sub10; // 0x10
    HolderParams* params; // 0x18
    byte pad20[8];
};

struct SysEntry
{
    byte pad0[0x70];
    void* cbuf70;   // 0x70
    byte pad78[0x08];
};

struct SysHeader
{
    byte pad0[8];
    void* indirectBuf; // 0x08
    byte pad10[0x10];
    void* vsSrv20;     // 0x20
};

struct GlobalSys
{
    void* ptr0;         // 0x00
    SysHeader* hdr;     // 0x08
    void* ptr10;        // 0x10
    byte pad18[8];
    SysEntry* entries;  // 0x20
    byte pad28[8];
    Holder* holders;    // 0x30
};

struct DeviceContext
{
    void** vtbl;
};

extern "C" GlobalSys* g_GlobalSys_14C1DF458;
extern "C" s16 g_DefaultTexture_141322DF8;
extern "C" s16 g_TextureBase_141322F68;
extern "C" TexSlot** g_TexturePages_167200588;
extern "C" void* g_Material_141989BE0;
extern "C" void* g_ConstBuf0_14C1DB030;
extern "C" void* g_ConstBuf1_14C1DB038;
extern "C" void* g_ConstBuf2_14C1DB040;
extern "C" s32 g_ActiveTopology_14D3FC83C;
extern "C" DeviceContext* g_Context_14D3F7F10;

extern "C" void ShaderAPI_UnbindAllShaders_140418BE0();
extern "C" void UpdateHolder_1403F21E0(Holder*, Holder*, u16);
extern "C" void SetRenderShaderState_14041AF20(u16);

static inline TexSlot& GetTexSlot(s16 handle)
{
    u64 idx = static_cast<u32>(handle - g_TextureBase_141322F68);
    return g_TexturePages_167200588[idx >> 7][idx & 127];
}
}

// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp va=0x1403f3820 symbol=DrawIndirectEntries_1403F3820 status=cleaned name=DrawIndirectEntries subsys=rendering
extern "C" DECOMP_NOINLINE void DrawIndirectEntries_1403F3820(const u16* indices, u32 count, u16 entryIdx)
{
    GlobalSys* sys = g_GlobalSys_14C1DF458;
    if (!sys->ptr0 || !sys->ptr10 || !count)
        return;

    SysEntry* entry = &sys->entries[entryIdx];
    s16 texHandle = g_DefaultTexture_141322DF8 + 0x21;
    u8 texFlag = GetTexSlot(texHandle).flag4c;

    g_Material_141989BE0 = nullptr;
    ShaderAPI_UnbindAllShaders_140418BE0();

    for (u32 i = 0; i < count; ++i)
    {
        u16 idx = indices[i];
        Holder* h = &g_GlobalSys_14C1DF458->holders[idx];
        Owner* owner = h->owner;
        if (h->params->weight == 0.0f)
            continue;

        UpdateHolder_1403F21E0(g_GlobalSys_14C1DF458->holders, h, idx);
        SetRenderShaderState_14041AF20(owner->state->ids[owner->stateIdx]);

        g_ConstBuf1_14C1DB038 = owner->state->cb1;
        reinterpret_cast<void (*)(DeviceContext*, void*, void*, u32)>(g_Context_14D3F7F10->vtbl[11])(
            g_Context_14D3F7F10, owner->vs->shaders[0], nullptr, 0);

        u32 shaderIdx = (texFlag > 1) ? 2u : 0u;
        g_ConstBuf2_14C1DB040 = owner->state->cb2;
        reinterpret_cast<void (*)(DeviceContext*, void*, void*, u32)>(g_Context_14D3F7F10->vtbl[23])(
            g_Context_14D3F7F10, owner->gs->shaders[shaderIdx], nullptr, 0);

        g_ConstBuf0_14C1DB030 = owner->state->cb0;
        reinterpret_cast<void (*)(DeviceContext*, void*, void*, u32)>(g_Context_14D3F7F10->vtbl[9])(
            g_Context_14D3F7F10, owner->ps->shaders[shaderIdx], nullptr, 0);

        reinterpret_cast<void (*)(DeviceContext*, void*)>(g_Context_14D3F7F10->vtbl[17])(
            g_Context_14D3F7F10, nullptr);
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void*, void*, void*)>(g_Context_14D3F7F10->vtbl[18])(
            g_Context_14D3F7F10, 0, 0, nullptr, nullptr, nullptr);
        reinterpret_cast<void (*)(DeviceContext*, void*, u32, u32)>(g_Context_14D3F7F10->vtbl[19])(
            g_Context_14D3F7F10, nullptr, 0, 0);

        if (g_ActiveTopology_14D3FC83C != 1)
        {
            g_ActiveTopology_14D3FC83C = 1;
            reinterpret_cast<void (*)(DeviceContext*, u32)>(g_Context_14D3F7F10->vtbl[24])(
                g_Context_14D3F7F10, 1);
        }

        void* cbufs[4] = {};
        cbufs[0] = entry->cbuf70;
        cbufs[1] = owner->cbuf88;
        cbufs[2] = h->sub8->cbuf200;
        cbufs[3] = h->sub10->cbuf0;
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[16])(
            g_Context_14D3F7F10, 10, 4, cbufs);
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[22])(
            g_Context_14D3F7F10, 10, 4, cbufs);

        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[31])(
            g_Context_14D3F7F10, 0, 1, &g_GlobalSys_14C1DF458->hdr->vsSrv20);
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[31])(
            g_Context_14D3F7F10, 2, 2, &h->sub10->vsSrv20);
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[8])(
            g_Context_14D3F7F10, 4, 1, &h->sub10->psSrv30);

        void* psSrvs[4] = {};
        for (u32 j = 0; j < owner->psSrvCount; ++j)
            psSrvs[j] = owner->psObjs[j]->srv;
        if (owner->psSrvCount)
        {
            reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[8])(
                g_Context_14D3F7F10, 9, owner->psSrvCount, psSrvs);
        }

        DeviceContext* ctx5 = g_Context_14D3F7F10;
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(ctx5->vtbl[31])(
            ctx5, 5, 1, &GetTexSlot(texHandle).srv);
        const u64 index = static_cast<u32>(texHandle - g_TextureBase_141322F68);
        const u64 offset = (index & 127) * sizeof(TexSlot);
        const u32 viewOffset = static_cast<u32>(offset + offsetof(TexSlot, srv));
        TexSlot* page = g_TexturePages_167200588[index >> 7];
        byte* base = reinterpret_cast<byte*>(page);
        TexSlot* texEntry = reinterpret_cast<TexSlot*>(base + offset);
        void** ptr = reinterpret_cast<void**>(viewOffset + base);
        void** first = texEntry->flag50 ? static_cast<void**>(*ptr) : ptr;
        void* srv = *first;
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[8])(
            g_Context_14D3F7F10, 5, 1, &srv);

        reinterpret_cast<void (*)(DeviceContext*, void*, u32)>(g_Context_14D3F7F10->vtbl[40])(
            g_Context_14D3F7F10, g_GlobalSys_14C1DF458->hdr->indirectBuf, idx * 0x1c + 0xc);

        void* nulls[4] = {};
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[31])(
            g_Context_14D3F7F10, 2, 4, nulls);
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[8])(
            g_Context_14D3F7F10, 4, 1, nulls);
        if (owner->psSrvCount)
        {
            reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[8])(
                g_Context_14D3F7F10, 9, owner->psSrvCount, nulls);
        }
        void* nullSrv = nullptr;
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[31])(
            g_Context_14D3F7F10, 5, 1, &nullSrv);
        nullSrv = nullptr;
        reinterpret_cast<void (*)(DeviceContext*, u32, u32, void**)>(g_Context_14D3F7F10->vtbl[8])(
            g_Context_14D3F7F10, 5, 1, &nullSrv);
    }

    ShaderAPI_UnbindAllShaders_140418BE0();
}
