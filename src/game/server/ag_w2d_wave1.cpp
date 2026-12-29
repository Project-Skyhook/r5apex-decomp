// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server and world math clamps, half-space checks, and IMemAlloc container cleanup.

#include "tier0/platform.h"

namespace AgW2DWave1
{

struct Vec3
{
    float x, y, z;
};

struct CPlaneEnt
{
    u8 pad00[0x230];
    u32 m_iEFlags;       // +0x230
    u8 pad234[0x1CC];
    Vec3 m_planeNormal;  // +0x400 (stride 0x10)
    float pad40C;
    float m_planeY;      // +0x410
    u8 pad414[0x0C];
    float m_planeZ;      // +0x420
    u8 pad424[0x18C];
    float m_flPlaneDist; // +0x5B0
};

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct StrItem32
{
    const char* m_pszStr;
    u64 pad08;
    u64 pad10;
    s64 m_nLen;
};
static_assert(sizeof(StrItem32) == 0x20, "StrItem32 stride");

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    extern u8 g_vtbl_Base_1414D92F8[];
    extern void* g_pFileSys_14D40B390;

    void CalcAbsOrigin_140D00790(CPlaneEnt* self);
    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void Dtor_489ff0_140489FF0(void* sub);
    void BaseDtor_bbf470_140BBF470(void* self);
    void FindFiles_c936a0_140C936A0(void* outVec, const char* dir, s32 flag, const char* ext, bool b);
    void FreeStrVec_1e2e60_1401E2E60(void* vec);
}

struct UtlMem
{
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = CreateGlobalMemAlloc_140462930();
                    pMem = m_pMemory;
                    g_pMemAlloc_14D40B538 = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

    __forceinline ~UtlMem()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = CreateGlobalMemAlloc_140462930();
                    pMem = m_pMemory;
                    g_pMemAlloc_14D40B538 = pAlloc;
                }
                pAlloc->Free(pMem);
            }
        }
    }
};

struct Obj_c0c840
{
    void* vtbl;
    u8 pad08[0x28];
    UtlMem m_mem30; // +0x30
};

static __forceinline void ClampAxis(float* x)
{
    float v = *x;
    *x = (v < -65535.0f) ? -65535.0f : ((v > 65535.0f) ? 65535.0f : v);
}

// @decomp va=0x140e39820 size=94 status=cleaned symbol=ClampVector65535_140E39820
extern "C" DECOMP_NOINLINE void ClampVector65535_140E39820(Vec3* v)
{
    ClampAxis(&v->x);
    ClampAxis(&v->y);
    ClampAxis(&v->z);
}

// @decomp va=0x140c42d50 size=160 status=cleaned symbol=CheckPlaneHalfSpace_140C42D50
extern "C" DECOMP_NOINLINE bool CheckPlaneHalfSpace_140C42D50(CPlaneEnt* self, s32, const Vec3* dir)
{
    float dist = self->m_flPlaneDist;
    if (dist != 0.0f)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(self);
        float dot = self->m_planeNormal.x * dir->x + self->m_planeY * dir->y + self->m_planeZ * dir->z;
        if (dist * dot > 0.0f || dot * dot < dist * dist)
            return false;
    }
    return true;
}

// @decomp va=0x140c0c840 size=184 status=cleaned symbol=UtlMemOwner_Dtor_140C0C840
extern "C" DECOMP_NOINLINE void UtlMemOwner_Dtor_140C0C840(Obj_c0c840* self)
{
    Dtor_489ff0_140489FF0(&self->m_mem30);
    self->m_mem30.Purge();
    self->m_mem30.Purge();
    self->vtbl = g_vtbl_Base_1414D92F8;
    BaseDtor_bbf470_140BBF470(self);
}

// @decomp va=0x140c93f80 size=305 status=cleaned symbol=RemoveExcessRpakFiles_140C93F80
extern "C" DECOMP_NOINLINE void RemoveExcessRpakFiles_140C93F80(const char* dir, s32 unused, s32 maxCount)
{
    struct { UtlMem m; s32 c; } files;
    files.m.m_pMemory = nullptr;
    files.m.m_nAllocCount = 0;
    files.m.m_nGrowSize = 0;
    files.c = 0;
    FindFiles_c936a0_140C936A0(&files, dir, 0, "rpak", false);
    if (files.c > maxCount)
    {
        for (s32 i = 0; i < files.c; ++i)
        {
            StrItem32* item = static_cast<StrItem32*>(files.m.m_pMemory) + i;
            const char* name = "";
            if (item->m_nLen != 0)
                name = item->m_pszStr;
            using RmFn = void (__fastcall*)(void*, const char*, s32);
            (*reinterpret_cast<RmFn**>(g_pFileSys_14D40B390))[0xA0 / 8](g_pFileSys_14D40B390, name, 0);
        }
    }
    FreeStrVec_1e2e60_1401E2E60(&files);
    files.m.Purge();
}

} // namespace AgW2DWave1
