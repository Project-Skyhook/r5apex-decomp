// Rendering ring stream consumer, pool slot allocator, and packed object factory.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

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
