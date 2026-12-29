// CMatQueuedRenderContext command queue recording helpers.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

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
