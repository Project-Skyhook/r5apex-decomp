// Network subsystem studio lock constructor.
#include <new>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef int s32;

struct StudioLockVec {
    u64 m_mem;
    u64 m_alloc;
    u64 m_grow;
    s32 m_size;
    u8 pad1c[4];

    __forceinline StudioLockVec() : m_mem(0), m_alloc(0), m_grow(0), m_size(0) {}
};
static_assert(sizeof(StudioLockVec) == 0x20, "StudioLockVec size");

struct StudioLockList {
    s32 m_count;
    u8 pad04[4];

    __forceinline StudioLockList() { m_count = 0; }
};
static_assert(sizeof(StudioLockList) == 0x08, "StudioLockList size");

struct StudioLockTail {
    u64 m_q00;
    u64 m_q08;
    u64 m_q10;
    u16 m_w18;

    __forceinline StudioLockTail() : m_q00(0), m_q08(0), m_q10(0) {}
};

struct StudioLockObj {
    u8 pad00[0x18];
    StudioLockVec m_vec;      // 0x18
    StudioLockList m_list;    // 0x38
    void* m_head;             // 0x40
    u8 pad48[0x800];
    u64 m_q848;               // 0x848
    u8 pad850[0x20];
    StudioLockTail m_tail;    // 0x870

    __forceinline StudioLockObj(s32 a);
};
static_assert(offsetof(StudioLockObj, m_list) == 0x38, "m_list offset");
static_assert(offsetof(StudioLockObj, m_head) == 0x40, "m_head offset");
static_assert(offsetof(StudioLockObj, m_q848) == 0x848, "m_q848 offset");
static_assert(offsetof(StudioLockObj, m_tail) == 0x870, "m_tail offset");

extern "C" void __fastcall sub_14033d8b0(StudioLockObj* self, s32 a, s32 b, s32 c); // 0x14033d8b0

__forceinline StudioLockObj::StudioLockObj(s32 a) : m_head(&m_list) {
    m_q848 = 0;
    m_tail.m_w18 = 0xffffu;
    sub_14033d8b0(this, a, 0, 0);
}

extern "C" {

// @decomp va=0x14033d840 size=99 status=cleaned symbol=sub_14033d840
StudioLockObj* __fastcall sub_14033d840(StudioLockObj* self, s32 a) {
    return new (self) StudioLockObj(a);
}

} // extern "C"
