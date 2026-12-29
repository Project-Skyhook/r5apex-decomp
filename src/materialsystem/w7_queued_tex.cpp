#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace QueuedTextureCreate
{

struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);
extern "C" void Flush_1403DF090();

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

struct IMemAlloc
{
    void** vtbl;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE void GlobalFree(void* ptr)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    typedef void (*FreeFn)(IMemAlloc*, void*);
    reinterpret_cast<FreeFn>(g_pMemAlloc->vtbl[0x28 / 8])(g_pMemAlloc, ptr);
}

static FORCEINLINE void* GlobalAlloc(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    typedef void* (*AllocFn)(IMemAlloc*, size_t);
    return reinterpret_cast<AllocFn>(g_pMemAlloc->vtbl[0x08 / 8])(g_pMemAlloc, size);
}

struct TexObj
{
    u8 pad0[0x14];
    u32 flags14;        // 0x14
    u32 flags18;        // 0x18
    u8 pad1C[0x08];
    int fmt;            // 0x24
    u16 width;          // 0x28
    u16 height;         // 0x2A
    u16 depth;          // 0x2C
    u16 mipCount;       // 0x2E
    u32 f30;            // 0x30
    u32 f34;            // 0x34
    u16 frameCount;     // 0x38
    u8 pad3A[0x0A];
    u16 f44;            // 0x44
    u16 pad46;
    u16* handles;       // 0x48
    u8 pad50[0x08];
    struct { void** vtbl; }* sub58; // 0x58
};

struct TexObj2
{
    u8 pad0[0x14];
    u32 flags14;        // 0x14
    u32 flags18;        // 0x18
    u8 pad1C[0x1A];
    u16 faceOrArray;    // 0x36
    u16 frameCount;     // 0x38
    u8 pad3A[0x0E];
    u16* handles;       // 0x48
    u8 pad50[0x08];
    struct { void** vtbl; }* sub58; // 0x58
};

struct VtfObj
{
    void** vtbl;
};

struct TreeNodeLinks
{
    u16 left;
    u16 right;
    u16 parent;
};

struct MatNode
{
    u64 key;
    struct { void** vtbl; }* mat;
    u64 pad10;
}; // 0x18

struct MatTree
{
    u8 pad0[0x08];
    MatNode* nodes;     // 0x08
    u8 pad10[0x10];
    u16 root;           // 0x20
};

struct MatSys
{
    u8 pad0[0x3D0];
    MatTree tree;
};

extern "C" u8 g_TexCreateEnabled;
extern "C" int g_ThreadMode_14171a9b4;
extern "C" void Play_1403DAD80(CommandBuffer*);
extern "C" void Exec_1403D6C20(void*);
extern "C" void Play_1403CB500(CommandBuffer*);
extern "C" void Exec_1403D6EC0(void*, TexObj*, u8);
extern "C" void TexRelease_1403D6FF0(TexObj*, bool);
extern "C" VtfObj* TexOpenVtf_1403D99F0(TexObj2*, void*, void*);
extern "C" void Play_1403DACB0(CommandBuffer*);
extern "C" void Exec_140411AC0(void*);

extern "C" CommandBuffer* (*g_pfnReserve_14C1DF318)(Playback, u32, u32);
extern "C" void (*g_pfnCommit_14C1DF328)(u32);
extern "C" void Play_14026AA50(CommandBuffer*);
extern "C" void Exec_14041AAF0();
extern "C" void Play_1403AB240(CommandBuffer*);
extern "C" void Exec_1401B3280();
extern "C" TreeNodeLinks* TreeLinks_1403B2D20(MatTree*, u16);

} // namespace QueuedTextureCreate
using namespace QueuedTextureCreate;

// Translates VTF/texture flags into creation flags, queues GPU texture creation, flushes synchronously, and marks the texture ready.
// @decomp va=0x1403d6a70 symbol=Texture_QueuedCreate status=cleaned name=CTexture::QueuedCreate subsys=rendering
extern "C" DECOMP_NOINLINE bool Texture_QueuedCreate(TexObj* self, void* vtf, int extra)
{
    if (!g_TexCreateEnabled)
        return false;

    int fmt = self->fmt;
    u32 f = self->flags14;
    u32 out = (f >> 14) & 1u;
    u32 f18 = self->flags18;
    if (f18 & 4u)
        out |= 0x80u;
    bool isDepth = (fmt == 0x18) || (fmt >= 0x1B && fmt <= 0x1D);
    if ((f & (1u << 19)) && !isDepth)
        out |= 0x20000u;
    if (f & 0x10u)
        out |= 0x40000u;
    u32 m = static_cast<u32>((static_cast<int>(f) & 0x100000) << 8);
    out |= m | 4u;
    if (f & (1u << 15))
    {
        out &= ~4u;
        out |= 0x80002u;
    }
    if (f & (1u << 16))
    {
        out &= ~4u;
        out |= 0x80008u;
    }
    if (f & (1u << 21))
    {
        out &= ~6u;
        out |= 0x4480000u;
    }
    if (f & (1u << 22))
    {
        out &= ~0xCu;
        out |= 0x4880000u;
    }
    if (f & (1u << 24))
    {
        out &= ~4u;
        out |= 0x1080000u;
    }
    if (f & 0x80000000u)
        out |= 0x4000u;
    if (f & 1u)
        out |= 0x1000u;
    if (f & 0x4000000u)
        out |= 0x4000000u;

    self->flags18 = f18 & ~4u;
    int mips = (self->mipCount < 1) ? 1 : self->mipCount;
    u16 frames = self->frameCount;

    struct Cmd
    {
        void* fn;
        TexObj* obj;
        void* vtf;
        union
        {
            u64 raw[2];
            struct
            {
                int extra;
                int mips;
                u16 frames;
                u16 pad;
                u32 flags;
            };
        };
    };
    Cmd* c = Reserve<Cmd>(Play_1403DAD80);
    std::memset(c->raw, 0, sizeof(c->raw));
    c->fn = reinterpret_cast<void*>(&Exec_1403D6C20);
    c->obj = self;
    c->vtf = vtf;
    c->extra = extra;
    c->mips = mips;
    c->frames = frames;
    c->flags = out;
    Commit_1403DF1B0(sizeof(Cmd));
    Flush_1403DF090();
    self->flags18 |= 2u;
    return true;
}

