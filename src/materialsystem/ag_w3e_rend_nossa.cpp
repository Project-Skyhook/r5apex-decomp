// @decomp-flags /d2SSAOptimizer-
// CMatQueuedRenderContext command enqueuer helper.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct CmdBuf_w3e_rn {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

struct Data24_w3e_rn {
    u64 words[3];
};

struct Rect_w3e_rn {
    int x, y, w, h;
};

struct Method_w3e_rn {
    void (*call)();
    int offset;
};

extern "C" {
    CmdBuf_w3e_rn* Reserve_w3e_rn(void(*)(CmdBuf_w3e_rn*), u32, u32);
    void Commit_w3e_rn(u32);
    Rect_w3e_rn* AllocRect_w3e_rn(u32, u32);
    void Dispatch_w3e_rn();
    void Play_w3e_rn(CmdBuf_w3e_rn*);
}

// @decomp va=0x1403ce170 size=246 status=cleaned symbol=CMatQueuedRenderContext_vfunc91_w3e
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc91_w3e(
    void* self, const Data24_w3e_rn* input, void* target, int slot, int idx, const Rect_w3e_rn* rect, int extra) {
    struct Cmd {
        Method_w3e_rn method;
        void* ctx;
        Data24_w3e_rn data;
        void* target;
        int slot;
        int idx;
        Rect_w3e_rn* rect;
        int extra;
    };
    static_assert(sizeof(Cmd) == 0x50, "Cmd size");

    alignas(16) Data24_w3e_rn data = *input;
    Method_w3e_rn method;
    method.call = Dispatch_w3e_rn;
    method.offset = 0;
    Rect_w3e_rn* copy = nullptr;
    if (rect) {
        u32 zero;
        _addcarry_u32(0, 0, 0, &zero);
        copy = AllocRect_w3e_rn(zero + sizeof(Rect_w3e_rn), zero + alignof(Rect_w3e_rn));
        copy->x = rect->x;
        copy->y = rect->y;
        copy->w = rect->w;
        copy->h = rect->h;
    }
    u32 sz;
    _addcarry_u32(0, sizeof(Cmd), 0, &sz);
    CmdBuf_w3e_rn* buf = Reserve_w3e_rn(Play_w3e_rn, sz, sz - 0x49);
    u64 addr;
    _addcarry_u64(0, buf->writeOffset, reinterpret_cast<u64>(buf->data), &addr);
    Cmd* cmd = reinterpret_cast<Cmd*>(addr);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->data = data;
    cmd->target = target;
    cmd->slot = slot;
    cmd->idx = idx;
    cmd->rect = copy;
    cmd->extra = extra;
    Commit_w3e_rn(sizeof(Cmd));
}
