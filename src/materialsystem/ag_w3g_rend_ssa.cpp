// @decomp-flags /d2SSAOptimizer-
// Rendering fixed-array slot allocator and queued render context range reset.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct RFixedArray_w3g_rs {
    u32 freeHead;
    u32 freeTail;
    u32 stride;
    u32 capacity;
    u8* data;
    u32 count;
};

struct QueuedRange_w3g_rs {
    u64 end;
    u64 cap;
    u64 pad10;
    u64 start;
    u8 pad20[0x11];
    u8 flag31;
    u8 pad32[0x0e];
    s64 threshold;
    u8 pad48[0x18];
    u64 extra;
};

extern "C" {
extern s32 g_QrZero_w3g_rs;
extern s32 g_QrIdx_w3g_rs;
extern QueuedRange_w3g_rs g_QueuedRanges_w3g_rs[];
void __fastcall QrOverflow_w3g_rs(QueuedRange_w3g_rs* r, u64 target);
}

// @decomp va=0x1404363f0 size=95 status=cleaned symbol=RFixedArray_FindSlot_w3g
extern "C" DECOMP_NOINLINE u32 RFixedArray_FindSlot_w3g(RFixedArray_w3g_rs* self) {
    u32 cap = self->capacity;
    unsigned long bitIdx;
    u32 bits;
    if (_BitScanReverse(&bitIdx, cap - 1)) {
        bits = bitIdx + 1;
    } else {
        bits = 0;
    }
    u32 mask = (1u << (bits + 1)) - 1;
    u32 head = self->freeHead;
    if (head == cap) {
        return 0xffffffffu;
    }
    u32* slot = reinterpret_cast<u32*>(self->data + self->stride * head);
    u32 val = *slot;
    u32 res = (val & ~mask) | head;
    u32 next = val & mask;
    self->freeHead = next;
    if (next == cap) {
        self->freeTail = cap;
    }
    ++self->count;
    return res;
}

// @decomp va=0x1403d24d0 size=116 status=cleaned symbol=CMatQueuedRenderContext_vfunc196_w3g
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc196_w3g(void* self, bool flip) {
    (void)self;
    g_QrZero_w3g_rs = 0;
    s32 idx = flip ? (1 - g_QrIdx_w3g_rs) : g_QrIdx_w3g_rs;
    if (flip) {
        g_QrIdx_w3g_rs = idx;
    }
    QueuedRange_w3g_rs* r = &g_QueuedRanges_w3g_rs[idx];
    u64 start = r->start;
    if (start != 0 && start < r->cap) {
        s64 diff = static_cast<s64>(r->end - start);
        if (start <= r->end) {
            r->end = start;
            if (diff > r->threshold && r->flag31 == 0) {
                u64 target = r->extra + start;
                if (start > target) {
                    target = start;
                }
                QrOverflow_w3g_rs(r, target);
            }
        }
    }
}
