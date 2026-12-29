// @decomp-flags /fp:precise
// Weapons and combat origin-sync and target visibility helpers.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnUOrig2W3I {

struct Vec3 {
    float x, y, z;
};

struct EntSlot48 {
    u8* ent;
    u32 serial;
    u8 pad0c[0x24];
};

struct StateFlag6C {
    u8 pad00[0x6c];
    s32 flag;
};

struct Globals44 {
    u8 pad00[0x44];
    float interval;
};

extern "C" {
extern StateFlag6C* g_pStateA_1423405F8_w3iu2;
extern StateFlag6C* g_pTickInfo_1427B6CF8_w3iu2;
extern Globals44* g_pGlobals_1414EC308_w3iu2;
extern EntSlot48 g_EntList48_14241F1A8_w3iu2[];
extern u8 g_EventQueue_1427C9E70_w3iu2[];
void __fastcall UpdateOrigin_140D00790_w3iu2(u8* self);
u8 __fastcall PlayerCanSync_140DE4B10_w3iu2(u8* player);
void __fastcall EnqueueEvent_1401E97E0_w3iu2(void* q, u8** pEnt);
const Vec3* __fastcall InfoGetPos_140B38600_w3iu2(void* info);
}

static __forceinline void EnsureOrigin(u8* self) {
    if ((static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 0xb)) & 1) {
        UpdateOrigin_140D00790_w3iu2(self);
    }
}

static __forceinline u8* LookupEnt48(u32 h) {
    if (h != 0xffffffffu) {
        u64 idx = static_cast<u16>(h);
        EntSlot48* list = g_EntList48_14241F1A8_w3iu2;
        if (list[idx].serial == (h >> 16)) {
            return list[idx].ent;
        }
    }
    return nullptr;
}

} // namespace WpnUOrig2W3I

using namespace WpnUOrig2W3I;

// @decomp va=0x140faa560 size=270 status=cleaned symbol=Entity_TryQueueOriginSync_w3i
extern "C" DECOMP_NOINLINE void Entity_TryQueueOriginSync_w3i(u8* self) {
    if (!g_pStateA_1423405F8_w3iu2->flag) {
        return;
    }
    u8* owner = LookupEnt48(*reinterpret_cast<u32*>(self + 0x3a0));
    void** vt = *reinterpret_cast<void***>(owner);
    if (!reinterpret_cast<u8 (__fastcall*)(void*)>(vt[0x2e8 / 8])(owner)) {
        return;
    }
    EnsureOrigin(self);
    *reinterpret_cast<u32*>(self + 0x23f4) = *reinterpret_cast<u32*>(self + 0x450);
    *reinterpret_cast<u32*>(self + 0x23f8) = *reinterpret_cast<u32*>(self + 0x454);
    *reinterpret_cast<u32*>(self + 0x23fc) = *reinterpret_cast<u32*>(self + 0x458);
    if (owner[0x6104] && PlayerCanSync_140DE4B10_w3iu2(owner) && self[0x308]) {
        self[0x23e6] = 1;
        u8* p = self;
        EnqueueEvent_1401E97E0_w3iu2(g_EventQueue_1427C9E70_w3iu2, &p);
        float dt = static_cast<float>(g_pTickInfo_1427B6CF8_w3iu2->flag) * g_pGlobals_1414EC308_w3iu2->interval;
        float base = *reinterpret_cast<float*>(*reinterpret_cast<u8**>(owner + 0x6578) + 8);
        *reinterpret_cast<float*>(self + 0x23e8) = dt + base;
    }
}

// @decomp va=0x14102f100 size=388 status=cleaned symbol=CNPC_Titan_vfunc430_w3i
extern "C" DECOMP_NOINLINE u8 CNPC_Titan_vfunc430_w3i(u8* self) {
    u8* target = LookupEnt48(*reinterpret_cast<u32*>(self + 0x5b98));
    void** vt = *reinterpret_cast<void***>(self);
    void* info = reinterpret_cast<void* (__fastcall*)(void*)>(vt[0x3f8 / 8])(self);
    if (!info) {
        return 0;
    }
    EnsureOrigin(self);
    EnsureOrigin(target);
    float dx = *reinterpret_cast<float*>(target + 0x450) - *reinterpret_cast<float*>(self + 0x450);
    float dy = *reinterpret_cast<float*>(target + 0x454) - *reinterpret_cast<float*>(self + 0x454);
    float dz = *reinterpret_cast<float*>(target + 0x458) - *reinterpret_cast<float*>(self + 0x458);
    float distSq = dy * dy + dx * dx + dz * dz;
    float maxR = *reinterpret_cast<float*>(self + 0x5ba0);
    if (distSq < 90000.0f || distSq > maxR * maxR * 1.4f) {
        return 0;
    }
    const Vec3* p = InfoGetPos_140B38600_w3iu2(info);
    float px = p->x - *reinterpret_cast<float*>(self + 0x450);
    float py = p->y - *reinterpret_cast<float*>(self + 0x454);
    float pz = p->z - *reinterpret_cast<float*>(self + 0x458);
    if ((px * dx + py * dy + pz * dz) < 0.0f) {
        return 0;
    }
    return 1;
}
