// @decomp-flags /d2SSAOptimizer-
// materialsystem: CMatQueuedRenderContext draw command enqueuers.
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace QCtxW3K {

struct CmdBuf {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

struct Data24 {
    u64 words[3];
};

struct Data12 {
    u32 words[3];
};

struct Rect {
    s32 x, y, w, h;
};

struct Method {
    void (*call)();
    s32 offset;
};

extern "C" {
CmdBuf* __fastcall Reserve_1403DE660_w3kq(void(*play)(CmdBuf*), u32 size, u32 align);
void __fastcall Commit_1403DF1B0_w3kq(u32 size);
void* __fastcall AllocTemp_1403DE730_w3kq(u32 size, u32 align);
void Play_89_w3kq(CmdBuf*);
void Play_90_w3kq(CmdBuf*);
void Play_93_w3kq(CmdBuf*);
void Dispatch_89_w3kq();
void Dispatch_90_w3kq();
void Dispatch_93_w3kq();

extern u8* g_poolBase_14C1DF380_w3kq;
extern u64 g_poolSize_14C1DF388_w3kq;
}

template <typename Cmd>
static __forceinline Cmd* AllocCmd(void(*play)(CmdBuf*)) {
    u32 sz;
    _addcarry_u32(0, sizeof(Cmd), 0, &sz);
    CmdBuf* buf = Reserve_1403DE660_w3kq(play, sz, sz - (sizeof(Cmd) - 7));
    u64 addr;
    _addcarry_u64(0, buf->writeOffset, reinterpret_cast<u64>(buf->data), &addr);
    return reinterpret_cast<Cmd*>(addr);
}

} // namespace QCtxW3K

using namespace QCtxW3K;

// @decomp va=0x1403cdfd0 size=165 status=cleaned symbol=CMatQueuedRenderContext_vfunc89_w3k
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc89_w3k(void* self, const Data24* a, const Data12* b) {
    struct Cmd {
        Method method;
        void* ctx;
        Data24 a;
        Data12 b;
        u32 pad3C;
    };
    static_assert(sizeof(Cmd) == 0x40, "Cmd size");

    alignas(16) Data12 db = *b;
    alignas(16) Data24 da = *a;
    Method method;
    method.call = Dispatch_89_w3kq;
    method.offset = 0;

    Cmd* cmd = AllocCmd<Cmd>(Play_89_w3kq);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->a = da;
    cmd->b = db;
    Commit_1403DF1B0_w3kq(sizeof(Cmd));
}

// @decomp va=0x1403ce080 size=235 status=cleaned symbol=CMatQueuedRenderContext_vfunc90_w3k
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc90_w3k(
    void* self, const Data24* a, const Data12* b, const Rect* rect, s32 extra) {
    struct Cmd {
        Method method;
        void* ctx;
        Data24 a;
        Data12 b;
        u32 pad3C;
        Rect* rect;
        s32 extra;
        u32 pad4C;
    };
    static_assert(sizeof(Cmd) == 0x50, "Cmd size");

    alignas(16) Data12 db = *b;
    alignas(16) Data24 da = *a;
    Method method;
    method.call = Dispatch_90_w3kq;
    method.offset = 0;
    Rect* copy = nullptr;
    if (rect) {
        u32 zero;
        _addcarry_u32(0, 0, 0, &zero);
        copy = static_cast<Rect*>(AllocTemp_1403DE730_w3kq(zero + sizeof(Rect), zero + alignof(Rect)));
        copy->x = rect->x;
        copy->y = rect->y;
        copy->w = rect->w;
        copy->h = rect->h;
    }
    Cmd* cmd = AllocCmd<Cmd>(Play_90_w3kq);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->a = da;
    cmd->b = db;
    cmd->rect = copy;
    cmd->extra = extra;
    Commit_1403DF1B0_w3kq(sizeof(Cmd));
}

// @decomp va=0x1403ce350 size=356 status=cleaned symbol=CMatQueuedRenderContext_vfunc93_w3k
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc93_w3k(
    void* self, const Data24* a, const Data12* b, const Rect* rect, void* arr, u32 count) {
    struct Cmd {
        Method method;
        void* ctx;
        Data24 a;
        Data12 b;
        u32 pad3C;
        Rect* rect;
        void* arr;
        u32 count;
        u32 pad54;
    };
    static_assert(sizeof(Cmd) == 0x58, "Cmd size");

    alignas(16) Data12 db = *b;
    Method method;
    method.call = Dispatch_93_w3kq;
    method.offset = 0;
    alignas(16) Data24 da = *a;

    void* arrCopy;
    if (arr && static_cast<u64>(static_cast<u8*>(arr) - g_poolBase_14C1DF380_w3kq) >= g_poolSize_14C1DF388_w3kq) {
        if (count) {
            arrCopy = AllocTemp_1403DE730_w3kq(count * 0xd0u, 0x10);
            std::memcpy(arrCopy, arr, static_cast<u64>(count) * 0xd0u);
        } else {
            arrCopy = nullptr;
        }
    } else {
        arrCopy = arr;
    }

    Rect* rectCopy = nullptr;
    if (rect) {
        rectCopy = static_cast<Rect*>(AllocTemp_1403DE730_w3kq(sizeof(Rect), alignof(Rect)));
        rectCopy->x = rect->x;
        rectCopy->y = rect->y;
        rectCopy->w = rect->w;
        rectCopy->h = rect->h;
    }

    Cmd* cmd = AllocCmd<Cmd>(Play_93_w3kq);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->a = da;
    cmd->b = db;
    cmd->rect = rectCopy;
    cmd->arr = arrCopy;
    cmd->count = count;
    Commit_1403DF1B0_w3kq(sizeof(Cmd));
}
