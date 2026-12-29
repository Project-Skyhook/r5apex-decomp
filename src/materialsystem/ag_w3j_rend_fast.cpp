// Material system texture-page dispatch and command-buffer teardown helpers.
#include "tier0/platform.h"
#include <cstring>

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
