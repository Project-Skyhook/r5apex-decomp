// CTexture release and allocation command queue helpers.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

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
