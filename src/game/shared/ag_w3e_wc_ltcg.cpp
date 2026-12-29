// @decomp-ltcg
// Client physics object velocity helper under LTCG.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct Vec3_w3e_fl {
    float x, y, z;
};

struct ClientEntEntry_w3e_fl {
    void* ent;
    u32 serial;
    u8 pad0c[0x14];
};

struct PhysGlobal_w3e_fl {
    u8 pad00[0x10];
    void* staticPhys;
};

struct PhysCoreObj_w3e_fl {
    u8 pad00[0x48];
    s32 lockCount;
};

struct Kick_w3e_fl {
    float pitch;
    float yaw;
    float pitchRange;
    float yawRange;
};

struct KickPattern_w3e_fl {
    u8 pad00[0x24];
    Kick_w3e_fl kicks[1];
};

struct RandomStream_w3e_fl {
    struct Methods {
        void (*Seed)(RandomStream_w3e_fl*, s32);
        void* unused;
        float (*RandomFloat)(RandomStream_w3e_fl*, float, float);
        s32 (*RandomInt)(RandomStream_w3e_fl*, s32, s32);
    }* methods;
};

extern "C" {
    extern ClientEntEntry_w3e_fl g_ClientEntList_w3e_fl[];
    extern PhysGlobal_w3e_fl* g_pPhysGlobal_w3e_fl;
    extern RandomStream_w3e_fl* g_pRandom_w3e_fl;

    void __fastcall Phys_UnlinkCli_w3e_fl(void* obj);
}

static volatile u64 g_wakeSink_w3e_fl;

static DECOMP_NOINLINE void Phys_WakeCli_w3e_fl(void* obj) {
    g_wakeSink_w3e_fl += reinterpret_cast<u64>(obj);
}

extern "C" __declspec(dllexport) void Keep_w3e_fl(void* a) {
    Phys_WakeCli_w3e_fl(a);
}

static __forceinline void* ResolveCli_w3e_fl(u32 h) {
    if (h == 0xFFFFFFFFu) {
        return nullptr;
    }
    if (g_ClientEntList_w3e_fl[static_cast<u16>(h)].serial != (h >> 16)) {
        return nullptr;
    }
    return g_ClientEntList_w3e_fl[static_cast<u16>(h)].ent;
}

// @decomp va=0x140a88fe0 size=326 status=cleaned symbol=PhysObj_AddVelocityCli_w3e
extern "C" DECOMP_NOINLINE void PhysObj_AddVelocityCli_w3e(u8* self, const Vec3_w3e_fl* vel, const Vec3_w3e_fl* angVel) {
    Vec3_w3e_fl tmp;
    const Vec3_w3e_fl* pAng = nullptr;
    if (angVel) {
        pAng = &tmp;
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(u8*, Vec3_w3e_fl*, const Vec3_w3e_fl*)>(vtbl[0x178 / 8])(self, &tmp, angVel);
    }
    u8* obj = *reinterpret_cast<u8**>(self + 0x08);
    PhysCoreObj_w3e_fl* phys = *reinterpret_cast<PhysCoreObj_w3e_fl**>(obj);
    if (phys != g_pPhysGlobal_w3e_fl->staticPhys) {
        u8* owner = *reinterpret_cast<u8**>(*reinterpret_cast<u8**>(obj + 0x270) + 0x18);
        if (ResolveCli_w3e_fl(*reinterpret_cast<u32*>(owner + 0x118)) != nullptr) {
            return;
        }
        Phys_UnlinkCli_w3e_fl(obj);
    } else if (!(obj[0x40] & 4)) {
        ++phys->lockCount;
        Phys_WakeCli_w3e_fl(obj);
        --(*reinterpret_cast<PhysCoreObj_w3e_fl**>(obj))->lockCount;
    }
    if (vel) {
        *reinterpret_cast<float*>(obj + 0x1b0) += vel->x;
        *reinterpret_cast<float*>(obj + 0x1b4) += vel->y;
        *reinterpret_cast<float*>(obj + 0x1b8) += vel->z;
    }
    if (pAng) {
        *reinterpret_cast<float*>(obj + 0x1c0) += pAng->x * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c4) += pAng->y * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c8) += pAng->z * 0.017453292f;
    }
}

// @decomp va=0x140a49c20 size=265 status=cleaned symbol=SampleKick_Client_w3e
extern "C" DECOMP_NOINLINE void SampleKick_Client_w3e(const KickPattern_w3e_fl* pattern, float scale, s32 index, s32 seed, float* yaw, float* pitch) {
    const Kick_w3e_fl kick = pattern->kicks[index];
    g_pRandom_w3e_fl->methods->Seed(g_pRandom_w3e_fl, seed);
    const float yawSign = g_pRandom_w3e_fl->methods->RandomInt(g_pRandom_w3e_fl, 0, 1) == 0 ? -1.f : 1.f;
    *yaw = (g_pRandom_w3e_fl->methods->RandomFloat(g_pRandom_w3e_fl, 0.f, kick.yawRange * 0.5f) * yawSign + kick.yaw) * scale;
    const float pitchSign = g_pRandom_w3e_fl->methods->RandomInt(g_pRandom_w3e_fl, 0, 1) == 0 ? -1.f : 1.f;
    *pitch = (g_pRandom_w3e_fl->methods->RandomFloat(g_pRandom_w3e_fl, 0.f, kick.pitchRange * 0.5f) * pitchSign + kick.pitch) * scale;
}
