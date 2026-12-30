// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <cstring>
#include <emmintrin.h>

// --- Merged from matsys_ops.cpp ---
namespace ag_u0 {
// Rendering: Arena node free helper.

extern "C" u8 g_RenderArena_3f61b0[];
extern "C" void (*g_RenderFree_3f61b0)(void* arena, void* ptr);

// @decomp va=0x1403f61b0 symbol=Render_ArenaFreeNode status=cleaned name=sub_1403f61b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ArenaFreeNode(u8* self, u8* node)
{
    if ((u64)(node - self - 0x80) < 0x92740ULL)
    {
        struct SubObj { u64 pad; void (*freeFn)(void*, u8*); };
        SubObj* sub = (SubObj*)(self + 0x10);
        if (node)
            sub->freeFn(sub, node);
        return;
    }
    u8* hdr = node - 0x18;
    u8* prev = *(u8**)(hdr + 0x08);
    u8* next = *(u8**)(hdr + 0x10);
    *(u8**)(prev + 0x10) = next;
    *(u8**)(next + 0x08) = prev;
    u8* raw = hdr - *(u32*)hdr;
    if (raw)
        g_RenderFree_3f61b0(g_RenderArena_3f61b0, raw);
}
} // namespace ag_u0

// --- Merged from matsys_ops_10.cpp ---
namespace ag_u1 {
// Rendering ring stream consumer, pool slot allocator, and packed object factory.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_w3g_rh {
    void** vtbl;
    void* Alloc(size_t sz) {
        return reinterpret_cast<void* (__fastcall*)(IMemAlloc_w3g_rh*, size_t)>(vtbl[1])(this, sz);
    }
};

struct RingStream_w3g_rh {
    u8 pad00[0x288];
    u8* buf;
    u64 mask;
    u64 pad298;
    u64 readPos;
    u8 pad2a8[0x548 - 0x2a8];
    u64 skipLeft;
    u64 copyLeft;
    u8* dstPtr;
    u64 totalLeft;
};

struct PoolSlot_w3g_rh {
    u8 pad00[0x70];
    void* obj;
    s32 used;
    u32 pad7c;
};

struct PoolMgr_w3g_rh {
    u8 pad00[0x20];
    PoolSlot_w3g_rh* slots;
    u8 pad28[0x18];
    s32 count;
};

struct PoolSlot210_w3g_rh {
    u8 pad00[0x200];
    void* obj;
    s32 used;
    u32 pad20c;
};

struct PoolMgr2_w3g_rh {
    u8 pad00[0x28];
    PoolSlot210_w3g_rh* slots;
    u8 pad30[0x14];
    s32 count;
};

struct AllocObj_w3g_rh {
    void* vtbl;
    u32* p1;
    u32* p2;
    u32* p3;
    u32* p4;
    u16 n1;
    u16 n2;
    u16 n3;
    u16 n4;
};

extern "C" {
extern PoolMgr_w3g_rh* g_pPoolMgr_w3g_rh;
extern PoolMgr2_w3g_rh* g_pPoolMgr2_w3g_rh;
extern void* g_VtblAllocObj_w3g_rh;
extern IMemAlloc_w3g_rh* g_pMemAlloc_w3g_rh;

void* __fastcall PoolAlloc_w3g_rh(u32 sz, u32 z, u32 two);
void* __fastcall PoolAlloc2_w3g_rh(u32 sz, u32 z, u32 two);
IMemAlloc_w3g_rh* __fastcall CreateGlobalMemAlloc_w3g_rh();
}

// @decomp va=0x14043e2a0 size=330 status=cleaned symbol=RingStream_Consume_w3g
extern "C" DECOMP_NOINLINE bool RingStream_Consume_w3g(RingStream_w3g_rh* s, u64* ioCount) {
    u64 want = *ioCount;
    u64 total = s->totalLeft;
    u64 avail = (total < want) ? total : want;
    u64 skip = s->skipLeft;
    if (skip != 0) {
        if (avail <= skip) {
            s->readPos += avail;
            s->skipLeft = skip - avail;
            s->totalLeft = total - avail;
            *ioCount = want - avail;
            return s->totalLeft == 0;
        }
        s->readPos += skip;
        s->skipLeft = 0;
        total -= skip;
        s->totalLeft = total;
        avail -= skip;
        want -= skip;
    }
    u64 mask = s->mask;
    u64 rp = s->readPos;
    u64 copyLeft = s->copyLeft;
    u64 n = (avail < copyLeft) ? avail : copyLeft;
    u64 firstMax = ((~rp) & mask) + 1;
    u8* src = s->buf + (rp & mask);
    u8* dst = s->dstPtr;
    if (n <= firstMax) {
        memcpy(dst, src, static_cast<size_t>(n));
    } else {
        memcpy(dst, src, static_cast<size_t>(firstMax));
        memcpy(s->dstPtr + firstMax, s->buf, static_cast<size_t>(n - firstMax));
    }
    s->readPos += n;
    s->copyLeft -= n;
    s->dstPtr += n;
    s->totalLeft -= n;
    *ioCount = want - n;
    return s->totalLeft == 0;
}

// @decomp va=0x1403f2d80 size=140 status=cleaned symbol=PoolMgr_AllocSlot_w3g
extern "C" DECOMP_NOINLINE u16 PoolMgr_AllocSlot_w3g() {
    PoolMgr_w3g_rh* mgr = g_pPoolMgr_w3g_rh;
    PoolSlot_w3g_rh* slots = mgr->slots;
    for (u16 i = 0; i < 8; ++i) {
        if (slots[i].used == 0) {
            slots[i].obj = PoolAlloc_w3g_rh(0x150, 0, 2);
            slots[i].used = 1;
            ++mgr->count;
            return i;
        }
    }
    return 0xffffu;
}

// @decomp va=0x1403f3350 size=147 status=cleaned symbol=PoolMgr2_AllocSlot_w3g
extern "C" DECOMP_NOINLINE u16 PoolMgr2_AllocSlot_w3g() {
    PoolMgr2_w3g_rh* mgr = g_pPoolMgr2_w3g_rh;
    PoolSlot210_w3g_rh* slots = mgr->slots;
    for (u16 i = 0; i < 0x80; ++i) {
        if (slots[i].used == 0) {
            slots[i].obj = PoolAlloc2_w3g_rh(0x200, 0, 2);
            slots[i].used = 1;
            ++mgr->count;
            return i;
        }
    }
    return 0xffffu;
}

// @decomp va=0x140430bc0 size=215 status=cleaned symbol=AllocObj_Create_w3g
extern "C" DECOMP_NOINLINE AllocObj_w3g_rh* AllocObj_Create_w3g(u16 n1, u16 n2, u16 n3, u16 n4) {
    IMemAlloc_w3g_rh* mem = g_pMemAlloc_w3g_rh;
    if (!mem) {
        mem = CreateGlobalMemAlloc_w3g_rh();
        g_pMemAlloc_w3g_rh = mem;
    }
    size_t words = static_cast<size_t>(n1) * 3 + n2 + n3 + static_cast<size_t>(n4) * 4 + 12;
    AllocObj_w3g_rh* obj = reinterpret_cast<AllocObj_w3g_rh*>(mem->Alloc(words * 4));
    obj->vtbl = &g_VtblAllocObj_w3g_rh;
    obj->n1 = n1;
    obj->n2 = n2;
    obj->n3 = n3;
    obj->n4 = n4;
    obj->p1 = reinterpret_cast<u32*>(reinterpret_cast<u8*>(obj) + 0x30);
    obj->p2 = obj->p1 + static_cast<size_t>(n1) * 3;
    obj->p3 = obj->p2 + n2;
    obj->p4 = obj->p3 + n3;
    return obj;
}
} // namespace ag_u1

// --- Merged from matsys_ops_11.cpp ---
namespace ag_u2 {
// CMatQueuedRenderContext command queue recording helpers.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace RendCmdQW3I {

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

struct Rect4 {
    s32 x, y, w, h;
};

extern "C" {
CommandBuffer* __fastcall Reserve_1403DE660_w3iq(Playback, u32 bytes, u32 alignmentMask);
void* __fastcall AllocAlign_1403DE730_w3iq(u32 bytes, u32 align);
void __fastcall Commit_1403DF1B0_w3iq(u32 bytes);
void __fastcall Play_1403CB770_w3iq(CommandBuffer*);
void __fastcall Exec_1403D0610_w3iq();
}

template<class Command>
static __forceinline Command* Reserve(Playback playback) {
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660_w3iq(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static __forceinline void ClearSlot(void* command, size_t offset) {
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

struct CmdVfunc146 {
    void (*execute)();
    void* immediate;
    void* a;
    u32 b;
    void* c;
    void* d;
};

struct MatQueuedCtx {
    u8 pad00[0x100];
    void* immediate;
};

} // namespace RendCmdQW3I

using namespace RendCmdQW3I;

// @decomp va=0x1403cf5a0 size=219 status=cleaned symbol=CMatQueuedRenderContext_vfunc146_w3i
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc146_w3i(
    MatQueuedCtx* self, void* a, u32 b, const Rect4* c, const Rect4* d) {
    Rect4* copyD;
    if (!d) {
        copyD = nullptr;
    } else {
        copyD = static_cast<Rect4*>(AllocAlign_1403DE730_w3iq(sizeof(Rect4), 4));
        *copyD = *d;
    }
    Rect4* copyC = nullptr;
    if (c) {
        copyC = static_cast<Rect4*>(AllocAlign_1403DE730_w3iq(sizeof(Rect4), 4));
        *copyC = *c;
    }
    void* imm = self->immediate;
    CmdVfunc146* cmd = Reserve<CmdVfunc146>(Play_1403CB770_w3iq);
    ClearSlot(cmd, offsetof(CmdVfunc146, b));
    cmd->execute = Exec_1403D0610_w3iq;
    cmd->immediate = imm;
    cmd->a = a;
    cmd->b = b;
    cmd->c = copyC;
    cmd->d = copyD;
    Commit_1403DF1B0_w3iq(sizeof(CmdVfunc146));
}
} // namespace ag_u2

// --- Merged from matsys_ops_12.cpp ---
namespace ag_u3 {
// CTexture release and allocation command queue helpers.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace MatTexW3I {

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

struct IMemAlloc {
    void* vftable;
    void* Alloc(size_t size) {
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<void* (__fastcall*)(void*, size_t)>(vt[1])(this, size);
    }
    void Free(void* ptr) {
        void** vt = *reinterpret_cast<void***>(this);
        reinterpret_cast<void (__fastcall*)(void*, void*)>(vt[5])(this, ptr);
    }
};

extern "C" {
CommandBuffer* __fastcall Reserve_1403DE660_w3it(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0_w3it(u32 bytes);
void __fastcall Wait_1403DF090_w3it();
void __fastcall Play_1403CB500_w3it(CommandBuffer*);
void __fastcall ExecReleaseTex_1403D6EC0_w3it();
IMemAlloc* __fastcall GetMemAlloc_140462930_w3it();
void* __fastcall TexCtor_1403D5890_w3it(void* p);
const char* __fastcall FormatTexName_1403D5380_w3it(const char* name, char* buf);
void __fastcall AssignTexName_14047FE40_w3it(void* dst, const char* src);
u8 __fastcall RecreateTex_1403D6A70_w3it(void* self, s32 a, s32 b);
extern s32 g_MatRenderMode_w3it;
extern IMemAlloc* g_pMemAlloc_w3it;
}

template<class Command>
static __forceinline Command* Reserve(Playback playback) {
    u32 size = sizeof(Command);
    CommandBuffer* buffer = Reserve_1403DE660_w3it(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    return reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
}

static __forceinline void ClearSlot(void* command, size_t offset) {
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

static __forceinline IMemAlloc* MemAlloc() {
    IMemAlloc* p = g_pMemAlloc_w3it;
    if (!p) {
        p = GetMemAlloc_140462930_w3it();
        g_pMemAlloc_w3it = p;
    }
    return p;
}

struct CmdReleaseTex {
    void (*execute)();
    void* tex;
    u8 destroy;
};

struct CTexture {
    u8 pad00[0x08];
    void* name;         // 0x08
    u8 pad10[0x04];
    u32 flags;          // 0x14
    u32 stateFlags;     // 0x18
    u8 pad1c[0x08];
    s32 refId;          // 0x24
    void* res28;        // 0x28
    u16 width;          // 0x30
    u16 height;         // 0x32
    u16 depth;          // 0x34
    u16 extra36;        // 0x36
    u16 numLevels;      // 0x38
    u8 pad3a[0x0a];
    u16 field44;        // 0x44
    u8 pad46[0x02];
    void* gpuTex;       // 0x48
};

static __forceinline u8 IsActive(const CTexture* self) {
    return static_cast<u8>((self->stateFlags >> 1) & 1);
}

static __forceinline u8 HasFlagBit11(const CTexture* self) {
    return static_cast<u8>((self->flags >> 11) & 1);
}

static __forceinline void ReleaseGpuTexture(CTexture* self, u8 resetLevels) {
    if (self->gpuTex && IsActive(self)) {
        if (g_MatRenderMode_w3it < 2) {
            CmdReleaseTex* cmd = Reserve<CmdReleaseTex>(Play_1403CB500_w3it);
            ClearSlot(cmd, offsetof(CmdReleaseTex, destroy));
            cmd->execute = ExecReleaseTex_1403D6EC0_w3it;
            cmd->tex = self;
            cmd->destroy = resetLevels;
            Commit_1403DF1B0_w3it(sizeof(CmdReleaseTex));
            Wait_1403DF090_w3it();
            if (resetLevels && !HasFlagBit11(self)) {
                self->numLevels = 0;
            }
        }
    }
    self->stateFlags &= ~2u;
}

static __forceinline void ReleaseGpuTextureAlwaysReset(CTexture* self) {
    if (self->gpuTex && IsActive(self)) {
        if (g_MatRenderMode_w3it < 2) {
            CmdReleaseTex* cmd = Reserve<CmdReleaseTex>(Play_1403CB500_w3it);
            ClearSlot(cmd, offsetof(CmdReleaseTex, destroy));
            cmd->execute = ExecReleaseTex_1403D6EC0_w3it;
            cmd->tex = self;
            cmd->destroy = 1;
            Commit_1403DF1B0_w3it(sizeof(CmdReleaseTex));
            Wait_1403DF090_w3it();
            if (!HasFlagBit11(self)) {
                self->numLevels = 0;
            }
        }
    }
    self->stateFlags &= ~2u;
}

} // namespace MatTexW3I

using namespace MatTexW3I;

// @decomp va=0x1403d5d40 size=127 status=cleaned symbol=CTexture_Release_w3i
extern "C" DECOMP_NOINLINE void CTexture_Release_w3i(CTexture* self) {
    ReleaseGpuTextureAlwaysReset(self);
}

// @decomp va=0x1403d6ff0 size=144 status=cleaned symbol=CTexture_ReleaseOpt_w3i
extern "C" DECOMP_NOINLINE void CTexture_ReleaseOpt_w3i(CTexture* self, u8 resetLevels) {
    ReleaseGpuTexture(self, resetLevels);
}

// @decomp va=0x1403da380 size=189 status=cleaned symbol=CTexture_EnsureSize_w3i
extern "C" DECOMP_NOINLINE u8 CTexture_EnsureSize_w3i(CTexture* self, u32 w, u32 h, u32 d, u32 levels) {
    u8 active = IsActive(self);
    if (active && self->width == w && self->height == h && self->depth == d && self->numLevels == levels) {
        return 1;
    }
    if (self->gpuTex && active) {
        if (g_MatRenderMode_w3it < 2) {
            CmdReleaseTex* cmd = Reserve<CmdReleaseTex>(Play_1403CB500_w3it);
            ClearSlot(cmd, offsetof(CmdReleaseTex, destroy));
            cmd->execute = ExecReleaseTex_1403D6EC0_w3it;
            cmd->tex = self;
            cmd->destroy = 1;
            Commit_1403DF1B0_w3it(sizeof(CmdReleaseTex));
            Wait_1403DF090_w3it();
            if (!HasFlagBit11(self)) {
                self->numLevels = 0;
            }
        }
    }
    self->stateFlags &= ~2u;
    return RecreateTex_1403D6A70_w3it(self, 0, -1);
}

// @decomp va=0x1403d5740 size=330 status=cleaned symbol=CTexture_CreateCSMNull_w3i
extern "C" DECOMP_NOINLINE CTexture* CTexture_CreateCSMNull_w3i() {
    void* mem = MemAlloc()->Alloc(0x90);
    CTexture* tex = mem ? static_cast<CTexture*>(TexCtor_1403D5890_w3it(mem)) : nullptr;
    char nameBuf[0x104];
    AssignTexName_14047FE40_w3it(&tex->name, FormatTexName_1403D5380_w3it("_rt_CSMShadowNull", nameBuf));
    tex->stateFlags &= ~1u;
    ReleaseGpuTextureAlwaysReset(tex);
    void* gpu = tex->gpuTex;
    if (gpu) {
        MemAlloc()->Free(gpu);
        tex->gpuTex = nullptr;
    }
    tex->res28 = nullptr;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(tex) + 0x36) = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(tex) + 0x30) = 0;
    tex->depth = 0;
    tex->field44 = 0;
    tex->refId = -1;
    tex->flags = 0x8800000;
    return tex;
}
} // namespace ag_u3

// --- Merged from matsys_ops_13.cpp ---
namespace ag_u4 {
// Material system texture-page dispatch and command-buffer teardown helpers.

namespace RendFastW3J {

struct PageEntry {
    u8 pad00[0x10];
    void* obj;      // 0x10
    u8 pad18[0x30];
    u8 flag48;      // 0x48
    u8 pad49[0x05];
    u16 bits4e;     // 0x4e
    u8 pad50[0x08];
};
static_assert(sizeof(PageEntry) == 0x58, "PageEntry size");

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

struct IMemAlloc {
    void* vftable;
    void Free(void* ptr) {
        void** vt = *reinterpret_cast<void***>(this);
        reinterpret_cast<void (__fastcall*)(void*, void*)>(vt[5])(this, ptr);
    }
};

struct Cmd_3CC640 {
    void (*execute)();
    void* ptr;
    u32 bytes;
};
static_assert(sizeof(Cmd_3CC640) == 0x18, "Cmd_3CC640 size");

extern "C" {
extern s16 g_PageBase_w3jrf;
extern PageEntry** g_Pages_w3jrf;
extern void* g_RenderDev_w3jrf;

CommandBuffer* __fastcall Reserve_1403DE660_w3jcb(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0_w3jcb(u32 bytes);
void __fastcall Wait_1403DF090_w3jcb();
IMemAlloc* __fastcall GetMemAlloc_140462930_w3jcb();
extern IMemAlloc* g_pMemAlloc_w3jcb;
void __fastcall Play_140223ED0_w3jcb(CommandBuffer*);
void __fastcall Exec_1404117C0_w3jcb();
}

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback) {
    u32 size = sizeof(Command);
    CommandBuffer* buffer = Reserve_1403DE660_w3jcb(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    return reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
}

static FORCEINLINE IMemAlloc* MemAlloc() {
    IMemAlloc* p = g_pMemAlloc_w3jcb;
    if (!p) {
        p = GetMemAlloc_140462930_w3jcb();
        g_pMemAlloc_w3jcb = p;
    }
    return p;
}

} // namespace RendFastW3J

using namespace RendFastW3J;

// @decomp va=0x140411260 size=109 status=cleaned symbol=RendPage_Dispatch_w3j
extern "C" DECOMP_NOINLINE void RendPage_Dispatch_w3j(s16 handleA, s16 handleB) {
    s32 base = g_PageBase_w3jrf;
    u32 a = static_cast<u32>(handleA - base);
    u32 b = static_cast<u32>(handleB - base);
    void* objB = g_Pages_w3jrf[b >> 7][b & 0x7f].obj;
    void* objA = g_Pages_w3jrf[a >> 7][a & 0x7f].obj;
    void* dev = g_RenderDev_w3jrf;
    void** vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<void (__fastcall*)(void*, void*, void*)>(vt[0x178 / 8])(dev, objA, objB);
}

// @decomp va=0x1403cc640 size=272 status=cleaned symbol=RendCmd_DestroyBuf3CC640_w3j
extern "C" DECOMP_NOINLINE void RendCmd_DestroyBuf3CC640_w3j(u8* self) {
    void* buf8 = *reinterpret_cast<void**>(self + 0x08);
    if (buf8) {
        u32 elemSize = 2;
        if (*reinterpret_cast<void**>(self + 0x20)) {
            elemSize = self[0x30] ? 4u : 5u;
        }
        u32 totalBytes = *reinterpret_cast<u32*>(self) * elemSize;
        if (*reinterpret_cast<void**>(self + 0x18)) {
            void* p10 = *reinterpret_cast<void**>(self + 0x10);
            Cmd_3CC640* cmd = Reserve<Cmd_3CC640>(Play_140223ED0_w3jcb);
            std::memset(reinterpret_cast<u8*>(cmd) + offsetof(Cmd_3CC640, bytes), 0, sizeof(u64));
            cmd->execute = Exec_1404117C0_w3jcb;
            cmd->ptr = p10;
            cmd->bytes = totalBytes;
            Commit_1403DF1B0_w3jcb(sizeof(Cmd_3CC640));
            Wait_1403DF090_w3jcb();
            buf8 = *reinterpret_cast<void**>(self + 0x08);
        }
        MemAlloc()->Free(buf8);
        IMemAlloc* m = g_pMemAlloc_w3jcb;
        void* p10 = *reinterpret_cast<void**>(self + 0x10);
        *reinterpret_cast<void**>(self + 0x08) = nullptr;
        if (!m) {
            m = GetMemAlloc_140462930_w3jcb();
            g_pMemAlloc_w3jcb = m;
        }
        m->Free(p10);
        *reinterpret_cast<u64*>(self + 0x10) = 0;
        *reinterpret_cast<u64*>(self + 0x18) = 0;
        *reinterpret_cast<u64*>(self + 0x20) = 0;
        *reinterpret_cast<u64*>(self + 0x28) = 0;
        *reinterpret_cast<u64*>(self) = 0;
    } else {
        *reinterpret_cast<u32*>(self) = 0;
    }
}
} // namespace ag_u4

// --- Merged from matsys_ops_14.cpp ---
namespace ag_u5 {
// materialsystem: wide-string buffer release helper.

namespace RenStringW3L {

struct WString {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    size_t size; // 0x10
    size_t res;  // 0x18
};

extern "C" {
void __fastcall EngineString_Free_14117FCF0_w3l(void* ptr, size_t bytes);
__declspec(noreturn) void __cdecl EngineString_InvalidParameter_1411BABF4_w3l();
}

} // namespace RenStringW3L

using namespace RenStringW3L;

// @decomp va=0x140402ec0 size=97 status=cleaned symbol=WString_Tidy_w3l
extern "C" DECOMP_NOINLINE void WString_Tidy_w3l(WString* self) {
    size_t res = self->res;
    if (res >= 8) {
        void* p = self->ptr;
        size_t bytes = res * 2 + 2;
        if (bytes >= 0x1000) {
            bytes += 0x27;
            void* raw = *(reinterpret_cast<void**>(p) - 1);
            size_t off = reinterpret_cast<uintptr_t>(p) - reinterpret_cast<uintptr_t>(raw);
            if (off < 8 || off > 39) {
                EngineString_InvalidParameter_1411BABF4_w3l();
            }
            p = raw;
        }
        EngineString_Free_14117FCF0_w3l(p, bytes);
    }
    self->res = 7;
    self->size = 0;
    self->buf[0] = 0;
}
} // namespace ag_u5

// --- Merged from matsys_ops_15.cpp ---
namespace ag_u6 {
// Source Engine: Compact rendering allocator helper.

struct MemAlloc_w6cr { void (**vtable)(); };

extern "C" {
    extern MemAlloc_w6cr* g_pMemAlloc_14d40b538;
    DECOMP_NOINLINE MemAlloc_w6cr* CreateGlobalMemAlloc_462930();
}

// @decomp va=0x1403dadc0 symbol=AllocStrDup_3dadc0 status=cleaned name=sub_1403dadc0 subsys=rendering
extern "C" DECOMP_NOINLINE char* AllocStrDup_3dadc0(const char* src)
{
    MemAlloc_w6cr* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc_462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    typedef void* (*AllocFn)(MemAlloc_w6cr*, u64);
    char* dst = static_cast<char*>(reinterpret_cast<AllocFn>(alloc->vtable[1])(alloc, std::strlen(src) + 1));
    std::strcpy(dst, src);
    return dst;
}
} // namespace ag_u6

// --- Merged from matsys_ops_16.cpp ---
namespace ag_u7 {
// Source Engine: Rendering queued offset command emitter.

struct CommandBuffer_r { void* reserved; u8* data; u32 writeOffset; u32 readOffset; };
struct OffsetCommand_r { void (*apply)(void*); int offset; u8* base; };
struct alignas(16) Header16_r { void (*apply)(void*); int offset; int pad; };

extern "C" {
    CommandBuffer_r* Reserve_1403DE660(void (*)(CommandBuffer_r*), u32, u32); // 0x1403de660
    void Commit_1403DF1B0(u32);                                               // 0x1403df1b0
    void PlayOffsetCommand_1403CB9B0(CommandBuffer_r* buffer);                // 0x1403cb9b0
}

// @decomp va=0x1403cacd0 symbol=QueueOffsetCommand_1403CACD0 status=cleaned name=sub_1403cacd0 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueOffsetCommand_1403CACD0(const Header16_r* header, void* target)
{
    constexpr u32 bytes = sizeof(OffsetCommand_r);
    CommandBuffer_r* buffer = Reserve_1403DE660(PlayOffsetCommand_1403CB9B0, bytes, bytes - 0x11);
    Header16_r h = *header;
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    auto* command = reinterpret_cast<u8*>(address);
    memcpy(command, &h, 16);
    *reinterpret_cast<void**>(command + 16) = target;
    Commit_1403DF1B0(bytes);
}
} // namespace ag_u7

// --- Merged from matsys_ops_2.cpp ---
namespace ag_u8 {
// Rendering subsystem (materialsystem) - small function exact-match units (< 400 B).

// =============================================================================
// 0x1403f5920: AdjustHeap_1403F5920 (377 B)
// Sift-down / sift-up heap adjustment over 0x44-byte elements keyed at +0x40.
// =============================================================================
struct HeapItem_3f5920
{
    u8 data[0x40];
    u32 key;
};
static_assert(sizeof(HeapItem_3f5920) == 0x44, "HeapItem_3f5920");

// @decomp va=0x1403f5920 symbol=AdjustHeap_1403F5920 status=cleaned name=AdjustHeap_1403F5920 subsys=rendering
extern "C" DECOMP_NOINLINE void AdjustHeap_1403F5920(
    HeapItem_3f5920* first, s64 hole, s64 bottom, const HeapItem_3f5920* val)
{
    s64 top = hole;
    s64 idx = hole;
    const s64 maxSq = (bottom - 1) >> 1;
    while (idx < maxSq)
    {
        idx = 2 * idx + 2;
        if (first[idx - 1].key < first[idx].key)
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == maxSq && bottom % 2 == 0)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && first[parent].key > val->key; parent = (hole - 1) >> 1)
    {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = *val;
}

// =============================================================================
// 0x1403c4b70: Render_UpdateFrameTimeBuckets_1403C4B70 (307 B)
// Updates 5-bucket frame-time histogram from a 512-entry timing ring buffer.
// =============================================================================
struct RingTimes_3C4B70
{
    u8 pad_00[0x1000];
    f64 times[512];   // +0x1000
    u8 pad_2000[0x200c];
    s32 curIdx;       // +0x400c
    u8 pad_4010[0x10];
};
struct RingCtx_3C4B70
{
    struct Vtbl
    {
        void* pad0[137];
        void (*GetTimes)(RingCtx_3C4B70*, RingTimes_3C4B70* out); // +0x448
    }* vtbl;
};

extern "C" u8 g_bBucketsInit_1696A9F9C;
extern "C" u8 g_bResetBuckets_14C1DB061;
extern "C" u8 g_bBucketsEnabled_14C1DB060;
extern "C" u8 g_bBucketDirty_14C1DB063;
extern "C" u64 g_bucketCounts_1699EEE60[5];
extern "C" u64 g_bucketTotal_1696A9F90;

// @decomp va=0x1403c4b70 symbol=Render_UpdateFrameTimeBuckets_1403C4B70 status=cleaned name=Render_UpdateFrameTimeBuckets_1403C4B70 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_UpdateFrameTimeBuckets_1403C4B70(RingCtx_3C4B70* self)
{
    f64 thresh[5] = { 1.0, 1.25, 1.5, 2.0, 10000.0 };
    if (!g_bBucketsInit_1696A9F9C || g_bResetBuckets_14C1DB061)
    {
        g_bBucketsInit_1696A9F9C = 1;
        g_bResetBuckets_14C1DB061 = 0;
        g_bucketCounts_1699EEE60[0] = 0;
        g_bucketCounts_1699EEE60[1] = 0;
        g_bucketCounts_1699EEE60[2] = 0;
        g_bucketCounts_1699EEE60[3] = 0;
        g_bucketCounts_1699EEE60[4] = 0;
        g_bucketTotal_1696A9F90 = 0;
    }
    if (g_bBucketsEnabled_14C1DB060)
    {
        RingTimes_3C4B70 data;
        self->vtbl->GetTimes(self, &data);
        s32 cur = data.curIdx & 0x1ff;
        f64 dt = (data.times[cur] - data.times[(cur - 4) & 0x1ff]) * 0.25;
        ++g_bucketTotal_1696A9F90;
        for (size_t i = 0; i < 5; ++i)
        {
            if (thresh[i] * 0.017 > dt)
            {
                ++g_bucketCounts_1699EEE60[i];
                break;
            }
        }
    }
    g_bBucketDirty_14C1DB063 = 0;
}

// =============================================================================
// 0x140401960: codecvt::vfunc_6 (do_in) (232 B)
// Converts narrow multibyte sequence to wide characters using stored facet state.
// =============================================================================
struct Cvtvec_401BF0
{
    u8 data[0x20];
};
struct Codecvt_401BF0
{
    u8 pad_00[0x10];
    Cvtvec_401BF0 m_cvt; // +0x10
};

extern "C" s32 Mbrtowc_1411593A8(u16* pwc, const char* s, size_t n, u64* pst, const Cvtvec_401BF0* pcvt);

// @decomp va=0x140401960 symbol=codecvt_vfunc_6 status=cleaned name=codecvt::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE s32 codecvt_vfunc_6(
    const Codecvt_401BF0* self, u64* pState, const char* first1, const char* last1,
    const char** mid1, u16* first2, u16* last2, u16** mid2)
{
    *mid1 = first1;
    *mid2 = first2;
    s32 ans = (*mid1 == last1) ? 0 : 1;
    s32 bytes;
    while (*mid1 != last1 && *mid2 != last2)
    {
        switch (bytes = Mbrtowc_1411593A8(*mid2, *mid1, static_cast<size_t>(last1 - *mid1), pState, &self->m_cvt))
        {
        case -2:
            *mid1 = last1;
            return ans;
        case -1:
            return 2;
        case 0:
            if (**mid2 == 0)
                bytes = static_cast<s32>(strlen(*mid1)) + 1;
            // fall through
        default:
            if (bytes == -3)
                bytes = 0;
            *mid1 += bytes;
            ++(*mid2);
            ans = 0;
            break;
        }
    }
    return ans;
}

// =============================================================================
// 0x1404028b0: codecvt_utf8_utf16::vfunc_9 (do_length) (189 B)
// Counts decoded UTF-16 code units available from a UTF-8 input range.
// =============================================================================
struct CodecvtUtf8_4028B0
{
    struct Vtbl
    {
        void* pad_00[6];
        s32 (*do_in)(CodecvtUtf8_4028B0*, u64* state, const char* first1, const char* last1,
            const char** mid1, u16* first2, u16* last2, u16** mid2); // +0x30
    }* vtbl;
};

// @decomp va=0x1404028b0 symbol=codecvt_utf8_utf16_vfunc_9 status=cleaned name=codecvt_utf8_utf16::vfunc_9 subsys=rendering
extern "C" DECOMP_NOINLINE s32 codecvt_utf8_utf16_vfunc_9(
    CodecvtUtf8_4028B0* self, const u64* pState, const char* first1, const char* last1, size_t count)
{
    u64 state = *pState;
    size_t n = 0;
    while (n < count && first1 != last1)
    {
        const char* mid1;
        u16 ch;
        u16* mid2;
        switch (self->vtbl->do_in(self, &state, first1, last1, &mid1, &ch, &ch + 1, &mid2))
        {
        case 0:
            if (mid2 == &ch + 1)
                ++n;
            first1 = mid1;
            break;
        case 3:
            return static_cast<s32>(n + static_cast<size_t>(last1 - first1));
        default:
            return static_cast<s32>(n);
        }
    }
    return static_cast<s32>(n);
}

// =============================================================================
// 0x140401bf0: codecvt::vfunc_9 (do_length) (170 B)
// Counts wide characters decodable from a narrow multibyte range.
// =============================================================================
// @decomp va=0x140401bf0 symbol=codecvt_vfunc_9 status=cleaned name=codecvt::vfunc_9 subsys=rendering
extern "C" DECOMP_NOINLINE s32 codecvt_vfunc_9(
    const Codecvt_401BF0* self, const u64* pState, const char* first1, const char* last1, size_t count)
{
    s32 wchars = 0;
    const char* mid1 = first1;
    u64 mystate = *pState;
    for (; static_cast<size_t>(wchars) < count && mid1 != last1; )
    {
        s32 bytes;
        u16 ch;
        switch (bytes = Mbrtowc_1411593A8(&ch, mid1, static_cast<size_t>(last1 - mid1), &mystate, &self->m_cvt))
        {
        case -2:
            return wchars;
        case -1:
            return wchars;
        case 0:
            if (ch == 0)
                bytes = static_cast<s32>(strlen(mid1)) + 1;
            // fall through
        default:
            if (bytes == -3)
                bytes = 0;
            mid1 += bytes;
            ++wchars;
            break;
        }
    }
    return wchars;
}

// =============================================================================
// 0x140405d90: Gfx_ResetTargets_140405D90 (161 B)
// Clears render target slots and releases cached render target handles.
// =============================================================================
extern "C" void Gfx_ClearSlot_140411680(u32 idx, u32 zero);
extern "C" u16 g_rtHandle0_14D3F7F28;
extern "C" u16 g_rtHandle1_14D3F7F2A;
extern "C" u16 g_rtHandle2_14D3F7F2C;
extern "C" u16 g_rtHandle3_14D3F7F2E;
extern "C" u32 g_freedHandles_14D403070;
extern "C" void Handle_Free_140410F80(u16 handle, bool bClear);

// @decomp va=0x140405d90 symbol=Gfx_ResetTargets_140405D90 status=cleaned name=Gfx_ResetTargets_140405D90 subsys=rendering
extern "C" DECOMP_NOINLINE void Gfx_ResetTargets_140405D90()
{
    Gfx_ClearSlot_140411680(0x21, 0);
    Gfx_ClearSlot_140411680(0x26, 0);
    u16 h2 = g_rtHandle2_14D3F7F2C;
    u16 h1 = g_rtHandle1_14D3F7F2A;
    g_rtHandle0_14D3F7F28 = 0;
    if (h2 == h1)
    {
        h1 = 0;
        g_rtHandle1_14D3F7F2A = 0;
    }
    if (h2)
    {
        ++g_freedHandles_14D403070;
        Handle_Free_140410F80(h2, true);
        h1 = g_rtHandle1_14D3F7F2A;
        g_rtHandle2_14D3F7F2C = 0;
    }
    if (h1)
    {
        ++g_freedHandles_14D403070;
        Handle_Free_140410F80(h1, true);
        g_rtHandle1_14D3F7F2A = 0;
    }
    u16 h3 = g_rtHandle3_14D3F7F2E;
    if (h3)
    {
        ++g_freedHandles_14D403070;
        Handle_Free_140410F80(h3, true);
        g_rtHandle3_14D3F7F2E = 0;
    }
}

// =============================================================================
// 0x1404024e0: LocaleFacet_Dtor_1404024E0 (157 B)
// Destroys a locale facet holding an owned wide string and refcounted facet base.
// =============================================================================
struct FacetRef_4024E0Vtbl
{
    void* (*dtor)(void*, u32);
    void* pad;
    void* (*decref)(void*);
};

struct FacetRef_4024E0
{
    FacetRef_4024E0Vtbl* vtbl;
};

extern "C" void* g_localeFacetVtbl_14135FEA8[];
extern "C" void FacetSub_Dtor_1401E12A0(void*);
extern "C" void CrtFree_14117FCF0(void*, u64);
extern "C" __declspec(noreturn) void InvalidParam_1411BABF4();

static FORCEINLINE void AdjustVecAligned_4024E0(void*& ptr, u64& bytes)
{
    bytes += 0x27;
    const uintptr_t container = reinterpret_cast<uintptr_t*>(ptr)[-1];
    const uintptr_t back = reinterpret_cast<uintptr_t>(ptr) - container;
    if (back < 8 || back > 0x27)
    {
        InvalidParam_1411BABF4();
    }
    ptr = reinterpret_cast<void*>(container);
}

struct WStr_4024E0
{
    union
    {
        u16 buf[8];
        u16* ptr;
    };
    u64 size;
    u64 res;

    FORCEINLINE ~WStr_4024E0()
    {
        u64 r = res;
        if (r >= 8)
        {
            void* p = ptr;
            u64 bytes = 2 * r + 2;
            if (bytes >= 0x1000)
            {
                AdjustVecAligned_4024E0(p, bytes);
            }
            CrtFree_14117FCF0(p, bytes);
        }
        res = 7;
        size = 0;
        buf[0] = 0;
    }
};

struct LocaleFacetBase_4024E0
{
    void* vtbl;
    u8 pad[0x10];
    FacetRef_4024E0* ref;

    FORCEINLINE ~LocaleFacetBase_4024E0()
    {
        if (ref)
        {
            void* dead = ref->vtbl->decref(ref);
            if (dead)
            {
                static_cast<FacetRef_4024E0*>(dead)->vtbl->dtor(dead, 1);
            }
        }
    }
};

struct FacetSub_4024E0
{
    u8 data[0x20];

    FORCEINLINE ~FacetSub_4024E0()
    {
        FacetSub_Dtor_1401E12A0(data);
    }
};

struct LocaleFacetDtor_4024E0 : LocaleFacetBase_4024E0
{
    FacetSub_4024E0 sub;
    WStr_4024E0 str;
};

// @decomp va=0x1404024e0 symbol=LocaleFacet_Dtor_1404024E0 status=cleaned name=LocaleFacet_Dtor_1404024E0 subsys=rendering
extern "C" DECOMP_NOINLINE void LocaleFacet_Dtor_1404024E0(LocaleFacetDtor_4024E0* self)
{
    self->vtbl = g_localeFacetVtbl_14135FEA8;
    self->~LocaleFacetDtor_4024E0();
}

// =============================================================================
// 0x14042ac70: Shader_MatrixAngleDeg_14042AC70 (119 B)
// Extracts yaw angle in degrees from a rotation matrix using normalized atan2.
// =============================================================================
extern "C" f32 Vec_Atan2Norm_1402FE780(const __m128* pair);
extern "C" const f32 g_flt_1415BB2A0;
extern "C" const f32 g_flt_1415BBE38;
extern "C" const f32 g_flt_1415BBFF0;

// @decomp va=0x14042ac70 symbol=Shader_MatrixAngleDeg_14042AC70 status=cleaned name=Shader_MatrixAngleDeg_14042AC70 subsys=rendering
extern "C" DECOMP_NOINLINE f32 Shader_MatrixAngleDeg_14042AC70(const f32* mat)
{
    f32 m00 = mat[0];
    f32 m10 = mat[4];
    __m128 vec;
    if (m10 * m10 + m00 * m00 > g_flt_1415BB2A0)
    {
        vec = _mm_shuffle_ps(_mm_set_ss(m10), _mm_set_ss(m00), 0);
    }
    else
    {
        vec = _mm_shuffle_ps(_mm_set_ss(-mat[1]), _mm_set_ss(mat[5]), 0);
    }
    return Vec_Atan2Norm_1402FE780(&vec) * g_flt_1415BBE38 * g_flt_1415BBFF0;
}

// =============================================================================
// 0x140407cc0: Shader_ApplyIntParam_140407CC0 (115 B)
// Parses a non-negative integer shader parameter and forwards it to the target interface.
// =============================================================================
struct ShaderParamObj_407cc0
{
    u32 pad00;
    s32 type;          // +0x04
    u8 pad08[0x410];
    const char* name;  // +0x418
};

struct IStringTable_407cc0
{
    struct Vtbl
    {
        void* pad0[2];
        void (*Release)(IStringTable_407cc0*);       // +0x10
        void* pad1[9];
        void (*SetValue)(IStringTable_407cc0*, s32); // +0x60
    }* vtbl;
};

struct IMatSystem_407cc0
{
    struct Vtbl
    {
        void (*FindThing)(IMatSystem_407cc0*, const u8*, IStringTable_407cc0**); // +0x00
    }* vtbl;
};

extern "C" s32 Str_ToInt_1411ADD80(const char* s);
extern "C" IMatSystem_407cc0* g_pMatSys_14D3F7F08;
extern "C" const u8 g_guid_14135FE90[];

// @decomp va=0x140407cc0 symbol=Shader_ApplyIntParam_140407CC0 status=cleaned name=Shader_ApplyIntParam_140407CC0 subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_ApplyIntParam_140407CC0(ShaderParamObj_407cc0* self)
{
    if (self->type == 2 && Str_ToInt_1411ADD80(self->name) >= 0)
    {
        IStringTable_407cc0* obj;
        g_pMatSys_14D3F7F08->vtbl->FindThing(g_pMatSys_14D3F7F08, g_guid_14135FE90, &obj);
        const char* s = "";
        if (self->type > 1)
            s = self->name;
        obj->vtbl->SetValue(obj, Str_ToInt_1411ADD80(s));
        obj->vtbl->Release(obj);
    }
}

// =============================================================================
// 0x1403d17f0: CMatRenderContext::vfunc_27 (96 B)
// Computes byte pitch from the image format table and uploads a sub-texture region.
// =============================================================================
struct FormatDesc_3d17f0
{
    u64 pad00;
    u8 bytesPerPixel; // +0x08
    u8 pad09[6];
    u8 flags;         // +0x0f
};

extern "C" const FormatDesc_3d17f0 g_formatTable_141716900[];
extern "C" void RenderCtx_UploadSubTex_140404640(
    s32 a1, s32 a2, s32 a3, s32 a4,
    void* a5, s32 a6, s32 a7, u8 a8);

static FORCEINLINE s32 FormatBytesPerPixel_3d17f0(s32 fmt)
{
    s64 i = static_cast<s64>(fmt) + 1;
    const FormatDesc_3d17f0* tbl = g_formatTable_141716900;
    return (tbl[i].flags & 1) ? 0 : tbl[i].bytesPerPixel;
}

// @decomp va=0x1403d17f0 symbol=CMatRenderContext_vfunc_27 status=cleaned name=CMatRenderContext::vfunc_27 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_27(
    void* self, s32 a1, s32 a2, s32 a3,
    s32 a4, void* a5, s32 fmt, u8 a7)
{
    RenderCtx_UploadSubTex_140404640(a1, a2, a3, a4, a5, fmt, FormatBytesPerPixel_3d17f0(fmt) * a3, a7);
}
} // namespace ag_u8

// --- Merged from matsys_ops_3.cpp ---
namespace ag_u9 {
// Queued render command buffer draining (materialsystem).

// =============================================================================
// 0x1403cae90 (173 B) - Drain queued command chunk list under critical section
// =============================================================================
struct CmdChunk_3cae90
{
    CmdChunk_3cae90* next; // +0x00
    u32 pad08;             // +0x08
    u32 size;              // +0x0c
    u8 data[1];            // +0x10
};

struct CmdQueue_3cae90
{
    struct Vtbl
    {
        void* pad0;
        void (*FreeChunk)(CmdQueue_3cae90*, CmdChunk_3cae90*); // +0x08
    }* vtbl;
    u32 pad08;
    u32 readOffset;         // +0x0c
    CmdChunk_3cae90* head;  // +0x10
    u8 pad18[0x28];
    u8 lock[0x28];          // +0x40
};

typedef u8* (*CmdFunc_3cae90)(u8* args);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

// @decomp va=0x1403cae90 symbol=CmdQueue_Drain_1403CAE90 status=cleaned name=sub_1403cae90 subsys=rendering
extern "C" DECOMP_NOINLINE void CmdQueue_Drain_1403CAE90(CmdQueue_3cae90* self)
{
    while (self->readOffset != self->head->size)
    {
        CmdChunk_3cae90* chunk = self->head;
        u32 off = self->readOffset;
        CmdFunc_3cae90 fn = *reinterpret_cast<CmdFunc_3cae90*>(chunk->data + off);
        u8* end = fn(chunk->data + off + 8);
        AcquireSRWLockExclusive(self->lock);
        u32 newOff = static_cast<u32>(end - self->head->data);
        CmdChunk_3cae90* cur = self->head;
        if (newOff < cur->size)
        {
            self->readOffset = newOff;
        }
        else if (cur->next)
        {
            self->head = cur->next;
            self->readOffset = 0;
            self->vtbl->FreeChunk(reinterpret_cast<CmdQueue_3cae90*>(self->vtbl), cur);
        }
        else
        {
            cur->size = 0;
            self->readOffset = 0;
        }
        ReleaseSRWLockExclusive(self->lock);
    }
}
} // namespace ag_u9

// --- Merged from matsys_ops_4.cpp ---
namespace ag_u10 {
// Source Engine: Rendering helpers (occlusion query flush, VisQuery material initialization,
// camera render target cache lookup, and camera constant buffer upload).

extern "C" {
    void* memcpy(void* dst, const void* src, size_t n);
    s32 memcmp(const void* a, const void* b, size_t n);
}

// =============================================================================
// 0x1403d1cf0: CMatRenderContext::vfunc_130 (214 B)
// =============================================================================
struct QueryBlock_3d1cf0
{
    void* queries[4];
    s32 cachedResult;         // 0x20
    u8 pad24[0x08];
    u8 pending[4];            // 0x2c
    QueryBlock_3d1cf0* next;  // 0x30
    QueryBlock_3d1cf0* prev;  // 0x38
};

struct IDeviceQuery_3d1cf0
{
    struct Vtbl
    {
        void* pad[29];
        s32 (*GetData)(IDeviceQuery_3d1cf0*, void*, s32*, s32, s32); // +0xe8
    }* vtbl;
};

extern IDeviceQuery_3d1cf0* g_pRenderDevice_3d1cf0; // 0x14d3f7f10

// Drains pending GPU occlusion queries in a block and clears their pending state.
// @decomp va=0x1403d1cf0 symbol=CMatRenderContext_vfunc_130 status=cleaned name=CMatRenderContext::vfunc_130 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_130(void* self, QueryBlock_3d1cf0* block)
{
    if (!block)
        return;
    if (block->next == block && block->prev != block)
        return;

    for (s32 i = 0; i < 4; ++i)
    {
        if (block->pending[i])
        {
            void* q = block->queries[i];
            s32 res;
            do
            {
                s32 data;
                s32 hr = g_pRenderDevice_3d1cf0->vtbl->GetData(g_pRenderDevice_3d1cf0, q, &data, 8, 0);
                if (hr == 0)
                    res = data;
                else
                    res = (hr == 1) ? -1 : -2;
            } while (res == -1);
        }
        block->pending[i] = 0;
    }
    block->cachedResult = -1;
}

// =============================================================================
// 0x140414df0: VisQuery_InitMaterial (297 B)
// =============================================================================
struct KeyValues_414df0
{
    u32 sym : 24;   // 0x00
    u32 type : 8;   // 0x03
    u32 pad04;      // 0x04
    u64 f08;        // 0x08
    u64 f10;        // 0x10
    u64 f18;        // 0x18
    u64 pad20;      // 0x20
    u16 f28;        // 0x28
    u16 nameHigh;   // 0x2a
    u32 pad2c;      // 0x2c
    u64 f30;        // 0x30
    u64 f38;        // 0x38
    u64 f40;        // 0x40
    u64 pad48;      // 0x48
};
static_assert(sizeof(KeyValues_414df0) == 0x50, "KeyValues_414df0");

struct IKeyValuesSystem_414df0
{
    struct Vtbl
    {
        void* pad0;
        void* (*AllocKeyValuesMemory)(IKeyValuesSystem_414df0*, s32); // +0x08
        void* pad2[8];
        s32 (*GetSymbolForStringCaseSensitive)(IKeyValuesSystem_414df0*, s32*, const char*, bool); // +0x50
    }* vtbl;
};

struct IMaterial_414df0
{
    struct Vtbl
    {
        void* pad0[12];
        void (*IncrementReferenceCount)(IMaterial_414df0*); // +0x60
        void* pad1[70];
        void (*Refresh)(IMaterial_414df0*);                 // +0x298
        void* pad2[15];
        u16 (*FindVar)(IMaterial_414df0*, const char*, bool*, bool); // +0x318
    }* vtbl;
};

struct IMaterialSystem_414df0
{
    struct Vtbl
    {
        void* pad0[101];
        IMaterial_414df0* (*CreateMaterial)(IMaterialSystem_414df0*, const char*, s32, KeyValues_414df0*); // +0x328
    }* vtbl;
};

extern IKeyValuesSystem_414df0 g_keyValuesSys_414df0; // 0x141f105c0
extern IMaterialSystem_414df0* g_pMaterialSystem_414df0; // 0x14d40b378
extern u16 g_visQueryMsaa_414df0;                     // 0x167208974
extern s16 g_visQueryVarIdx_414df0;                   // 0x167208976
extern IMaterial_414df0* g_pVisQueryMaterial_414df0;  // 0x167208978

static FORCEINLINE void KeyValues_Init_414df0(KeyValues_414df0* kv, const char* name)
{
    kv->sym = 0;
    kv->type = 0;
    *(u32*)&kv->f28 = 0;
    kv->f38 = 0;
    kv->f30 = 0;
    kv->f40 = 0;
    kv->f08 = 0;
    kv->f10 = 0;
    kv->f18 = 0;
    s32 handle = -1;
    s32 sym = g_keyValuesSys_414df0.vtbl->GetSymbolForStringCaseSensitive(
        &g_keyValuesSys_414df0, &handle, name, true);
    kv->sym = (u32)handle;
    kv->type = (u8)sym;
    kv->nameHigh = (u16)(sym >> 8);
}

// Creates and initializes the __visquery material and resolves its $multisampleCount parameter.
// @decomp va=0x140414df0 symbol=VisQuery_InitMaterial status=cleaned name=sub_140414df0 subsys=rendering
extern "C" DECOMP_NOINLINE void VisQuery_InitMaterial(u16 msaa)
{
    g_visQueryMsaa_414df0 = msaa;
    if (!msaa)
    {
        g_pVisQueryMaterial_414df0 = nullptr;
        g_visQueryVarIdx_414df0 = -1;
        return;
    }

    KeyValues_414df0* kv = (KeyValues_414df0*)g_keyValuesSys_414df0.vtbl->AllocKeyValuesMemory(
        &g_keyValuesSys_414df0, 0x50);
    if (kv)
        KeyValues_Init_414df0(kv, "VisQuery");
    else
        kv = nullptr;

    IMaterial_414df0* mat = g_pMaterialSystem_414df0->vtbl->CreateMaterial(
        g_pMaterialSystem_414df0, "__visquery", 0, kv);
    g_pVisQueryMaterial_414df0 = mat;
    mat->vtbl->IncrementReferenceCount(mat);
    g_pVisQueryMaterial_414df0->vtbl->Refresh(g_pVisQueryMaterial_414df0);
    g_visQueryVarIdx_414df0 = g_pVisQueryMaterial_414df0->vtbl->FindVar(
        g_pVisQueryMaterial_414df0, "$multisampleCount", nullptr, false);
}

// =============================================================================
// 0x1403e5cd0: GetCameraRenderTarget (235 B)
// =============================================================================
struct ITexture_3e5cd0
{
    struct Vtbl
    {
        void* pad0[14];
        void (*IncRef)(ITexture_3e5cd0*, s32); // +0x70
        void (*DecRef)(ITexture_3e5cd0*, s32); // +0x78
        void* pad1[14];
        void (*Release)(ITexture_3e5cd0*);     // +0xf0
    }* vtbl;
};

struct IMaterialSys_3e5cd0
{
    struct Vtbl
    {
        void* pad[111];
        ITexture_3e5cd0* (*FindTexture)(IMaterialSys_3e5cd0*, const char*, bool); // +0x378
    }* vtbl;
};

extern ITexture_3e5cd0* g_camRTs_3e5cd0[10];      // 0x1635a7540
extern IMaterialSys_3e5cd0* g_pMatSys_3e5cd0;     // 0x14d40b378
extern "C" void FormatStr12_2f32f0(char* buf, s32 len, const char* fmt, s32 idx); // 0x1402f32f0

// Lazily populates the 10 _rt_Camera%d texture references and returns the requested slot.
// @decomp va=0x1403e5cd0 symbol=GetCameraRenderTarget status=cleaned name=sub_1403e5cd0 subsys=rendering
extern "C" DECOMP_NOINLINE ITexture_3e5cd0* GetCameraRenderTarget(s32 idx)
{
    if (!g_camRTs_3e5cd0[0])
    {
        for (s32 i = 0; i < 10; ++i)
        {
            char name[12];
            FormatStr12_2f32f0(name, sizeof(name), "_rt_Camera%d", i);
            ITexture_3e5cd0* tex = g_pMatSys_3e5cd0->vtbl->FindTexture(g_pMatSys_3e5cd0, name, true);
            ITexture_3e5cd0* old = g_camRTs_3e5cd0[i];
            if (old != tex)
            {
                if (old && g_pMatSys_3e5cd0)
                {
                    old->vtbl->DecRef(old, -1);
                    g_camRTs_3e5cd0[i]->vtbl->Release(g_camRTs_3e5cd0[i]);
                    g_camRTs_3e5cd0[i] = nullptr;
                }
                g_camRTs_3e5cd0[i] = tex;
                if (tex)
                    tex->vtbl->IncRef(tex, -1);
            }
        }
    }
    return g_camRTs_3e5cd0[idx];
}

// =============================================================================
// 0x14040be10: UploadCameraCB (343 B)
// =============================================================================
struct Mat_40be10
{
    struct Vtbl
    {
        void* pad0[10];
        void* (*GetData)(Mat_40be10*, u32 key, u64* outSize); // +0x50
        void* pad1[32];
        u16 (*GetId)(Mat_40be10*, s32 slot);                  // +0x158
    }* vtbl;
};

struct D3DMapSub_40be10
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct D3DCtx_40be10
{
    struct Vtbl
    {
        void* pad0[14];
        s32 (*Map)(D3DCtx_40be10*, void* res, u32 sub, u32 type, u32 flags, D3DMapSub_40be10* out); // +0x70
        void (*Unmap)(D3DCtx_40be10*, void* res, u32 sub); // +0x78
    }* vtbl;
};

struct CBSlot_40be10
{
    void* buffer;
    u8 pad08[0x18];
};
static_assert(sizeof(CBSlot_40be10) == 0x20, "CBSlot_40be10");

extern u16 g_cbCachedId_40be10;         // 0x141cfac9c
extern u8 g_cbShadow_40be10[];          // 0x141cfab9c
extern u64 g_cbRingIdx_40be10;          // 0x141cfab98
extern D3DCtx_40be10* g_pD3DCtx_40be10; // 0x14d3f7f10
extern CBSlot_40be10 g_cbPool_40be10[]; // 0x167198980
extern u32 g_renderSlot_40be10;         // 0x14198a0e0
extern u32 g_renderDirty_40be10;        // 0x141989d64

// Uploads camera constant buffer data (tag 'CMA') to the ring buffer when changed and tracks slot dirtiness.
// @decomp va=0x14040be10 symbol=UploadCameraCB status=cleaned name=sub_14040be10 subsys=rendering
extern "C" DECOMP_NOINLINE void UploadCameraCB(Mat_40be10* mat, u16 slot)
{
    u16 id = mat->vtbl->GetId(mat, 0);
    if (id != g_cbCachedId_40be10)
    {
        u64 size;
        void* data = mat->vtbl->GetData(mat, 0x414d43, &size);
        if (data)
        {
            u32 words = (u32)(size >> 2);
            if (words)
            {
                size_t bytes = (size_t)words << 2;
                if (memcmp(g_cbShadow_40be10, data, bytes))
                {
                    memcpy(g_cbShadow_40be10, data, bytes);
                    D3DMapSub_40be10 mapped;
                    g_pD3DCtx_40be10->vtbl->Map(
                        g_pD3DCtx_40be10, g_cbPool_40be10[g_cbRingIdx_40be10 & 0x7ff].buffer,
                        0, 4, 0, &mapped);
                    memcpy(mapped.pData, data, bytes);
                    g_pD3DCtx_40be10->vtbl->Unmap(
                        g_pD3DCtx_40be10, g_cbPool_40be10[g_cbRingIdx_40be10 & 0x7ff].buffer, 0);
                }
            }
        }
        g_cbCachedId_40be10 = id;
    }
    if (g_renderSlot_40be10 != (u32)slot)
    {
        g_renderDirty_40be10 |= 8;
        g_renderSlot_40be10 = (u32)slot;
    }
}
} // namespace ag_u10

// --- Merged from matsys_ops_5.cpp ---
namespace ag_u11 {
// Source Engine: Rendering subsystem helpers (object destruction, render triple
// slot release, and device binding reset).

extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs); // 0x141296960
    __declspec(dllimport) void LeaveCriticalSection(void* cs); // 0x141296968
}

// =============================================================================
// 0x1404017d0: Destructor freeing 2 owned allocations and 4 sub-objects (180 B)
// =============================================================================
struct IMemAlloc_4017d0
{
    struct Vtbl
    {
        void* pad[0x28 / 8];
        void (*Free)(IMemAlloc_4017d0*, void* p); // +0x28
    }* vtbl;
};

struct RenderObj_4017d0
{
    u8 pad0[0x08];
    u8 sub08[0x10]; // +0x08
    u8 sub18[0x10]; // +0x18
    void* ptr28;    // +0x28
    u64 pad30;
    void* ptr38;    // +0x38
    u64 pad40;
    u8 sub48[0x10]; // +0x48
    u8 sub58[0x10]; // +0x58
};

extern IMemAlloc_4017d0* g_pMemAlloc_4017d0; // 0x14d40b538
extern "C" {
    IMemAlloc_4017d0* CreateGlobalMemAlloc_4017d0(); // 0x140462930
    void RenderObj_InitDtor_115f654(void* self);     // 0x14115f654
    void RenderSub_Dtor_402db0(void* sub);           // 0x140402db0
    void RenderObj_EndDtor_1159648(void* self);      // 0x141159648
}

struct RenderMemVec_4017d0
{
    void* mem;
    u64 pad;

    void Clear()
    {
        void* p = mem;
        if (p)
        {
            if (!g_pMemAlloc_4017d0)
                g_pMemAlloc_4017d0 = CreateGlobalMemAlloc_4017d0();
            g_pMemAlloc_4017d0->vtbl->Free(g_pMemAlloc_4017d0, p);
        }
        mem = nullptr;
    }
};

// Releases owned render buffers and destroys nested sub-objects.
// @decomp va=0x1404017d0 symbol=RenderObj_Destroy_4017d0 status=cleaned name=sub_1404017d0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderObj_Destroy_4017d0(RenderObj_4017d0* self)
{
    RenderObj_InitDtor_115f654(self);
    RenderSub_Dtor_402db0(self->sub58);
    RenderSub_Dtor_402db0(self->sub48);
    ((RenderMemVec_4017d0*)&self->ptr38)->Clear();
    ((RenderMemVec_4017d0*)&self->ptr28)->Clear();
    RenderSub_Dtor_402db0(self->sub18);
    RenderSub_Dtor_402db0(self->sub08);
    RenderObj_EndDtor_1159648(self);
}

// =============================================================================
// 0x1403f07d0: Release render resource triple and free fixed-array slot (119 B)
// =============================================================================
struct IRelObj_3f07d0
{
    struct Vtbl
    {
        void* pad[0x10 / 8];
        void (*Release)(IRelObj_3f07d0*); // +0x10
    }* vtbl;
};

struct RenderTriple_3f07d0
{
    IRelObj_3f07d0* a; // +0x00
    IRelObj_3f07d0* b; // +0x08
    IRelObj_3f07d0* c; // +0x10
    u64 pad18;
};
static_assert(sizeof(RenderTriple_3f07d0) == 0x20, "RenderTriple_3f07d0");

extern RenderTriple_3f07d0 g_renderTriples_3f07d0[]; // 0x167198980
extern u8 g_renderTripleCS_3f07d0[];                 // 0x167198960
extern u8 g_renderTripleArr_3f07d0[];                // 0x167198940
extern "C" void RFixedArray_FreeSlot(void* arr, s32 handle); // 0x140436450

// Releases the three interfaces in a render slot entry and returns the slot to the pool under lock.
// @decomp va=0x1403f07d0 symbol=RenderTriple_Release status=cleaned name=sub_1403f07d0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderTriple_Release(s32 handle)
{
    RenderTriple_3f07d0* entry = &g_renderTriples_3f07d0[handle & 0x7ff];
    entry->a->vtbl->Release(entry->a);
    entry->b->vtbl->Release(entry->b);
    if (entry->c)
        entry->c->vtbl->Release(entry->c);
    AcquireSRWLockExclusive(g_renderTripleCS_3f07d0);
    RFixedArray_FreeSlot(g_renderTripleArr_3f07d0, handle);
    ReleaseSRWLockExclusive(g_renderTripleCS_3f07d0);
}

// =============================================================================
// 0x140410560: Reset render device bindings and state (150 B)
// =============================================================================
struct IRenderDev_410560
{
    struct Vtbl
    {
        void* pad0[0x68 / 8];
        void (*SetMode)(IRenderDev_410560*, s32 a, s32 b);                                  // +0x68
        void* pad1[(0x88 - 0x70) / 8];
        void (*SetDepth)(IRenderDev_410560*, s32 v);                                        // +0x88
        void (*SetTargets)(IRenderDev_410560*, s32 a, s32 b, s32 c, void* d, void* e);      // +0x90
        void (*SetShader)(IRenderDev_410560*, s32 a, s32 b, s32 c);                         // +0x98
        void* pad2[(0xc0 - 0xa0) / 8];
        void (*SetPass)(IRenderDev_410560*, s32 pass);                                      // +0xc0
    }* vtbl;
};

extern s32 g_activePass_410560;                // 0x14d3fc83c
extern IRenderDev_410560* g_pRenderDev_410560; // 0x14d3f7f10
extern "C" void RenderDev_Flush_40d520();      // 0x14040d520

// Switches to render pass 4 if needed, flushes state, and clears active device bindings.
// @decomp va=0x140410560 symbol=RenderDev_ClearBindings status=cleaned name=sub_140410560 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDev_ClearBindings()
{
    if (g_activePass_410560 != 4)
    {
        g_activePass_410560 = 4;
        g_pRenderDev_410560->vtbl->SetPass(g_pRenderDev_410560, 4);
    }
    RenderDev_Flush_40d520();
    g_pRenderDev_410560->vtbl->SetShader(g_pRenderDev_410560, 0, 0, 0);
    g_pRenderDev_410560->vtbl->SetTargets(g_pRenderDev_410560, 0, 0, 0, nullptr, nullptr);
    g_pRenderDev_410560->vtbl->SetDepth(g_pRenderDev_410560, 0);
    g_pRenderDev_410560->vtbl->SetMode(g_pRenderDev_410560, 3, 0);
}
} // namespace ag_u11

// --- Merged from matsys_ops_6.cpp ---
namespace ag_u12 {
// Source Engine: Render query value update.

extern u8 g_RenderFlags_40bdb0;    // 0x14d3fc740
extern u32 g_RenderOut_40bdb0;     // 0x14d3fc748
extern void* g_RenderCtx_40bdb0;   // 0x14d40b378
extern void* g_RenderQuery_40bdb0; // 0x141f03730

// @decomp va=0x14040bdb0 symbol=Render_UpdateQueryValue status=cleaned name=sub_14040bdb0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_UpdateQueryValue()
{
    if (g_RenderFlags_40bdb0 & 0x10)
    {
        void* ctx = g_RenderCtx_40bdb0;
        void** qvtbl = *(void***)&g_RenderQuery_40bdb0;
        u8* info = ((u8* (*)(void*))(*(void***)ctx)[0x180 / 8])(ctx);
        g_RenderOut_40bdb0 = ((u32 (*)(void*, u32))qvtbl[0x140 / 8])(&g_RenderQuery_40bdb0, *(u32*)(info + 0x20));
    }
    else
    {
        g_RenderOut_40bdb0 = 0;
    }
}
} // namespace ag_u12

// --- Merged from matsys_ops_7.cpp ---
namespace ag_u13 {
// Source Engine: Streaming memory copy and render format code mapping helpers.

extern "C" {
    void Render_MemcpyFallback(void* dst, const void* src, u64 size); // 0x14119e100
}

// @decomp va=0x1403ccdd0 symbol=Render_StreamCopy status=cleaned name=sub_1403ccdd0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_StreamCopy(u8* dst, const u8* src, u64 size)
{
    if (!size)
        return;
    if ((((u64)dst | (u64)src) & 0xf) == 0)
    {
        u64 bulk = size & ~0x7full;
        u8* end = dst + bulk;
        while (dst < end)
        {
            _mm_stream_ps((float*)(dst + 0x00), _mm_loadu_ps((const float*)(src + 0x00)));
            _mm_stream_ps((float*)(dst + 0x10), _mm_loadu_ps((const float*)(src + 0x10)));
            _mm_stream_ps((float*)(dst + 0x20), _mm_loadu_ps((const float*)(src + 0x20)));
            _mm_stream_ps((float*)(dst + 0x30), _mm_loadu_ps((const float*)(src + 0x30)));
            _mm_stream_ps((float*)(dst + 0x40), _mm_loadu_ps((const float*)(src + 0x40)));
            _mm_stream_ps((float*)(dst + 0x50), _mm_loadu_ps((const float*)(src + 0x50)));
            _mm_stream_ps((float*)(dst + 0x60), _mm_loadu_ps((const float*)(src + 0x60)));
            _mm_stream_ps((float*)(dst + 0x70), _mm_loadu_ps((const float*)(src + 0x70)));
            src += 0x80;
            dst += 0x80;
        }
        size -= bulk;
    }
    if (size)
        Render_MemcpyFallback(dst, src, size);
}

// @decomp va=0x140410d80 symbol=Render_MapFormatCode status=cleaned name=sub_140410d80 subsys=rendering
extern "C" DECOMP_NOINLINE s32 Render_MapFormatCode(s32 code)
{
    if (code >= 1 && code <= 4)
        return 3;
    if (code >= 0xf && code <= 0x12)
        return 0x11;
    if (code >= 9 && code <= 0xe)
        return 0xc;
    if (code >= 0x1b && code <= 0x20)
        return 0x1e;
    if (code >= 0x27 && code <= 0x2b)
        return 0x2a;
    if (code >= 0x30 && code <= 0x34)
        return 0x32;
    if (code >= 0x35 && code <= 0x3b)
        return 0x39;
    if (code >= 0x3c && code <= 0x40)
        return 0x3e;
    if (code >= 0x46 && code <= 0x54)
        return code;
    if (code >= 0x5e && code <= 0x63)
        return code;
    if (code == 0x41)
        return 0x41;
    return 0;
}
} // namespace ag_u13

// --- Merged from matsys_ops_8.cpp ---
namespace ag_u14 {
// Small materialsystem, render context, and CUtlString helpers.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_w3d_ms {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct CUtlString_w3d_ms {
    char* m_pStr;
};

struct QueryMgr_w3d_ms {
    void** vtbl;
    void CreateQuery(const u64* desc, void** out) {
        using Fn = void (__fastcall*)(QueryMgr_w3d_ms*, const u64*, void**);
        reinterpret_cast<Fn>(vtbl[0xc0 / 8])(this, desc, out);
    }
};

struct MatDesc_w3d_ms {
    void** vtbl;
    void Release() {
        using Fn = void (__fastcall*)(MatDesc_w3d_ms*);
        reinterpret_cast<Fn>(vtbl[0x98 / 8])(this);
    }
};

extern "C" {
    IMemAlloc_w3d_ms* g_pMemAlloc_w3d_ms;
    IMemAlloc_w3d_ms* CreateGlobalMemAlloc_w3d_ms();

    u32 g_frameTimeIdx_w3d_ms;
    double g_frameTimeCur_w3d_ms;
    double g_frameTimeRing_w3d_ms[512];

    u8 g_cbCount41_w3d_ms;
    void* g_cbList41_w3d_ms[256];
    u8 g_cbCount43_w3d_ms;
    void* g_cbList43_w3d_ms[256];

    QueryMgr_w3d_ms* g_pQueryMgr_w3d_ms;

    MatDesc_w3d_ms* Mat_Find_w3d_ms(const char* name);
    void** Mat_AllocQuerySet_w3d_ms();
    void UtlStr_Clear_w3d_ms(CUtlString_w3d_ms* self);
}

// @decomp va=0x1403c6610 size=48 status=cleaned symbol=CMatSys_vfunc167_w3d
extern "C" DECOMP_NOINLINE void CMatSys_vfunc167_w3d(void* self, float dt) {
    g_frameTimeCur_w3d_ms = dt;
    g_frameTimeRing_w3d_ms[g_frameTimeIdx_w3d_ms] = dt;
    g_frameTimeIdx_w3d_ms = (g_frameTimeIdx_w3d_ms + 1) & 0x1ff;
}

// @decomp va=0x1403c0040 size=62 status=cleaned symbol=CMatSys_vfunc111_w3d
extern "C" DECOMP_NOINLINE MatDesc_w3d_ms* CMatSys_vfunc111_w3d(void* self, const char* name) {
    MatDesc_w3d_ms* p = name ? Mat_Find_w3d_ms(name) : nullptr;
    if (p) {
        p->Release();
    }
    return p;
}

// @decomp va=0x1403c9a10 size=72 status=cleaned symbol=CMatSys_vfunc43_w3d
extern "C" DECOMP_NOINLINE void CMatSys_vfunc43_w3d(void* self, void* pCb) {
    u8 n = g_cbCount43_w3d_ms;
    for (u64 i = 0; i < n; ++i) {
        if (pCb == g_cbList43_w3d_ms[i]) {
            g_cbList43_w3d_ms[i] = g_cbList43_w3d_ms[g_cbCount43_w3d_ms-- - 1];
            return;
        }
    }
}

// @decomp va=0x1403c99a0 size=72 status=cleaned symbol=CMatSys_vfunc41_w3d
extern "C" DECOMP_NOINLINE void CMatSys_vfunc41_w3d(void* self, void* pCb) {
    u8 n = g_cbCount41_w3d_ms;
    for (u64 i = 0; i < n; ++i) {
        if (pCb == g_cbList41_w3d_ms[i]) {
            g_cbList41_w3d_ms[i] = g_cbList41_w3d_ms[g_cbCount41_w3d_ms-- - 1];
            return;
        }
    }
}

// @decomp va=0x1403d4ad0 size=110 status=cleaned symbol=CMatRCtx_vfunc114_w3d
extern "C" DECOMP_NOINLINE void** CMatRCtx_vfunc114_w3d(void* self) {
    void** arr = Mat_AllocQuerySet_w3d_ms();
    for (int i = 0; i < 4; ++i) {
        int desc[2] = { 1, 0 };
        void* q = nullptr;
        g_pQueryMgr_w3d_ms->CreateQuery(reinterpret_cast<const u64*>(desc), &q);
        arr[i] = q;
    }
    return arr;
}

// @decomp va=0x140402e20 size=153 status=cleaned symbol=CUtlString_Set_w3d
extern "C" DECOMP_NOINLINE CUtlString_w3d_ms* CUtlString_Set_w3d(CUtlString_w3d_ms* self, const char* s) {
    if (self->m_pStr != s) {
        UtlStr_Clear_w3d_ms(self);
        if (s) {
            const char* p = s;
            while (*p) {
                ++p;
            }
            size_t len = static_cast<size_t>(p - s) + 1;
            IMemAlloc_w3d_ms* pAlloc = g_pMemAlloc_w3d_ms;
            if (!pAlloc) {
                pAlloc = CreateGlobalMemAlloc_w3d_ms();
                g_pMemAlloc_w3d_ms = pAlloc;
            }
            char* buf = static_cast<char*>(pAlloc->Alloc(len));
            self->m_pStr = buf;
            if (buf) {
                std::memcpy(buf, s, len);
            }
        }
    }
    return self;
}
} // namespace ag_u14

// --- Merged from matsys_ops_9.cpp ---
namespace ag_u15 {
// Render context identity matrix load and shader lookup helpers.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct __declspec(align(16)) Mat4x4A_w3e_rt {
    float m[4][4];
};

struct ShaderEntry_w3e_rt {
    virtual const char* GetName() = 0;
};

struct ShaderTex_w3e_rt {
    struct Methods {
        void* slots[43];
        u16 (*GetHandle)(ShaderTex_w3e_rt*, s32);
    }* methods;
};

struct MapData_w3e_rt {
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};

struct D3DCtx_w3e_rt {
    struct Methods {
        void* slots[14];
        s32 (*Map)(D3DCtx_w3e_rt*, void*, u32, u32, u32, MapData_w3e_rt*);
        void (*Unmap)(D3DCtx_w3e_rt*, void*, u32);
    }* methods;
};

struct ShaderDrawState_w3e_rt {
    u8 pad00[16];
    void* buffer;
    u8 pad18[96];
    u16* handlePtr;
};

struct FloatPair_w3e_rt {
    float x;
    float y;
};

struct DepthWriteParams_w3e_rt {
    u32 flags;
    u8 pad04[20];
    s32 frame;
    u8 pad1c[12];
    ShaderTex_w3e_rt* texture;
    FloatPair_w3e_rt transform[3];
};

extern "C" {
    extern u32 g_MatDirtyMask_w3e_rt;
    extern u8 g_LightBase_w3e_rt[];
    extern ShaderEntry_w3e_rt* g_ShaderList_w3e_rt[29];
    extern D3DCtx_w3e_rt* g_pD3DCtx_w3e_rt;
}

static __forceinline s32 StrCaseCmp_w3e_rt(const char* left, const char* right) {
    const u8* a = reinterpret_cast<const u8*>(left);
    const u8* b = reinterpret_cast<const u8*>(right);
    for (;;) {
        s32 x = *a++;
        s32 y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
        x = *a++;
        y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

// @decomp va=0x1403d0d70 size=104 status=cleaned symbol=CMatRCtx_LoadIdentity_w3e
extern "C" DECOMP_NOINLINE void CMatRCtx_LoadIdentity_w3e(void*, s32 idx) {
    g_MatDirtyMask_w3e_rt |= (1 << idx);
    u32 depth = *reinterpret_cast<u32*>(g_LightBase_w3e_rt + 0x578 + static_cast<s64>(idx) * 4);
    Mat4x4A_w3e_rt* dst = reinterpret_cast<Mat4x4A_w3e_rt*>(g_LightBase_w3e_rt + 0x590 + (((static_cast<s64>(depth) + (static_cast<s64>(idx) << 4)) << 6)));
    static const Mat4x4A_w3e_rt kIdentity = {{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
    *dst = kIdentity;
}

// @decomp va=0x1403df980 size=247 status=cleaned symbol=CShaderSystem_FindShader_w3e
extern "C" DECOMP_NOINLINE ShaderEntry_w3e_rt* CShaderSystem_FindShader_w3e(void*, const char* name) {
    for (s32 i = 0; i < 29; ++i) {
        ShaderEntry_w3e_rt* sh = g_ShaderList_w3e_rt[i];
        if (!StrCaseCmp_w3e_rt(sh->GetName(), name)) {
            return sh;
        }
    }
    return nullptr;
}

// @decomp va=0x14041dcf0 size=258 status=cleaned symbol=DepthWrite_vfunc11_w3e
extern "C" DECOMP_NOINLINE void DepthWrite_vfunc11_w3e(void*, const DepthWriteParams_w3e_rt* params, ShaderDrawState_w3e_rt* state) {
    u16* dst = state->handlePtr;
    if (params->flags & 0x10) {
        ShaderTex_w3e_rt* texture = params->texture;
        *dst = texture->methods->GetHandle(texture, params->frame);
        MapData_w3e_rt mapped;
        g_pD3DCtx_w3e_rt->methods->Map(g_pD3DCtx_w3e_rt, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<FloatPair_w3e_rt*>(mapped.data);
        void* unmapBuf = state->buffer;
        union {
            FloatPair_w3e_rt pair;
            u64 bits;
        } packed;
        packed.pair = params->transform[0];
        reinterpret_cast<volatile u64*>(out)[0] = packed.bits;
        packed.pair = params->transform[1];
        reinterpret_cast<volatile u64*>(out)[1] = packed.bits;
        packed.pair = params->transform[2];
        reinterpret_cast<volatile u64*>(out)[2] = packed.bits;
        reinterpret_cast<volatile u64*>(out)[3] = 0x3f800000ull;
        reinterpret_cast<volatile u32*>(out)[8] = 0;
        g_pD3DCtx_w3e_rt->methods->Unmap(g_pD3DCtx_w3e_rt, unmapBuf, 0);
    } else {
        *dst = 0;
    }
}
} // namespace ag_u15
