// @decomp-ltcg
// VPhysics, VTF texture, and CHLClient helpers matched under LTCG.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_w3d_pl {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct ImageFormatInfo_w3d_pl {
    u8 pad00[0x08];
    u8 m_NumBytes;
    u8 pad09[0x06];
    u8 m_IsCompressed;
};

struct IVTbl_w3d_pl {
    void** vtbl;
};

struct CVTFTexture_w3d_pl {
    u8 pad00[0x10];
    s32 m_nWidth;       // +0x10
    s32 m_nHeight;      // +0x14
    u32 pad18;
    s32 m_Format;       // +0x1c
};

struct PolyVec_w3d_pl {
    s32 pad0;
    s32 m_nCount;
    void** m_pElems;
};

struct PhysCollide_w3d_pl {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void GetPolys(PolyVec_w3d_pl* out) = 0;
};

extern "C" {
    IMemAlloc_w3d_pl* g_pMemAlloc_w3d_pl;
    IMemAlloc_w3d_pl* CreateGlobalMemAlloc_w3d_pl();

    ImageFormatInfo_w3d_pl g_imageFormatInfo_w3d_pl[128];
    IVTbl_w3d_pl g_clientModeObj_w3d_pl;
    float g_dummyVol_w3d_pl;

    void Client_Pre27_w3d_pl(void* self, s32 zero, s32 one);
    void Client_Post27_w3d_pl();
    void UsePoly_w3d_pl(void* p);
}

static DECOMP_NOINLINE float CalcConvexVol_w3d_pl(void* /*self*/, void* poly) {
    UsePoly_w3d_pl(poly);
    return g_dummyVol_w3d_pl;
}

extern "C" __declspec(dllexport) float Keep_CalcConvexVol_w3d_pl(void* self, void* poly) {
    return CalcConvexVol_w3d_pl(self, poly);
}

// @decomp va=0x1405a32a0 size=66 status=cleaned symbol=CVTFTexture_vfunc20_w3d
extern "C" DECOMP_NOINLINE s32 CVTFTexture_vfunc20_w3d(CVTFTexture_w3d_pl* self, s32 mip) {
    s32 w = self->m_nWidth >> mip;
    if (w < 1) {
        w = 1;
    }
    const ImageFormatInfo_w3d_pl& info = g_imageFormatInfo_w3d_pl[self->m_Format + 1];
    if (info.m_IsCompressed & 1) {
        w = (w + 3) >> 2;
    }
    return info.m_NumBytes * w;
}

// @decomp va=0x1405bafc0 size=81 status=cleaned symbol=CHLClient_vfunc27_w3d
extern "C" DECOMP_NOINLINE void CHLClient_vfunc27_w3d(void* self, s32 a, float b, bool c) {
    Client_Pre27_w3d_pl(self, 0, 1);
    using Fn = void (__fastcall*)(void*, s32, float, bool);
    reinterpret_cast<Fn>(g_clientModeObj_w3d_pl.vtbl[0x20 / 8])(&g_clientModeObj_w3d_pl, a, b, c);
    Client_Post27_w3d_pl();
}

// @decomp va=0x14058cdd0 size=170 status=cleaned symbol=PhysicsCollision_vfunc6_w3d
extern "C" DECOMP_NOINLINE float PhysicsCollision_vfunc6_w3d(void* self, PhysCollide_w3d_pl* collide) {
    PolyVec_w3d_pl vec;
    vec.pad0 = 0;
    vec.m_nCount = 0;
    vec.m_pElems = nullptr;
    collide->GetPolys(&vec);
    float sum = 0.0f;
    for (s32 i = 0; i < vec.m_nCount; ++i) {
        void* elem = vec.m_pElems[i];
        sum += CalcConvexVol_w3d_pl(self, elem);
    }
    void** p = vec.m_pElems;
    if (p != reinterpret_cast<void**>(&vec + 1) && p) {
        if (!g_pMemAlloc_w3d_pl) {
            g_pMemAlloc_w3d_pl = CreateGlobalMemAlloc_w3d_pl();
        }
        g_pMemAlloc_w3d_pl->Free(p);
    }
    return sum;
}
