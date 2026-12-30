#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct IMatInfo
{
    struct Vtbl
    {
        void* pad[0x68 / 8];
        void* (*FindMat)(IMatInfo*, const char* name); // +0x68
    }* vtbl;
};

struct IMatProxyTarget
{
    struct Vtbl
    {
        void* pad0;
        void (*Release)(IMatProxyTarget*);                      // +0x08
        void* pad1[(0x98 - 0x10) / 8];
        void (*Apply)(IMatProxyTarget*, void* sub, s32 unused); // +0x98
    }* vtbl;
};

struct IEngineSys
{
    struct Vtbl
    {
        void* pad[0x3f0 / 8];
        IMatProxyTarget* (*GetObj)(IEngineSys*); // +0x3f0
    }* vtbl;
};

extern "C" IMatInfo* g_pMatInfo_14D413E20;
extern "C" IEngineSys* g_pEngineSys_14D40B378;
extern "C" void* MatHolder_SetFrame_140745EF0(void* mat, s32 b, s32 a);
}

// @decomp va=0x1405b4a90 symbol=Mat_FindAndApplySub status=cleaned name=Mat_FindAndApplySub subsys=physics
extern "C" DECOMP_NOINLINE void* Mat_FindAndApplySub(const char* name, s32 a, s32 b)
{
    void* mat = g_pMatInfo_14D413E20->vtbl->FindMat(g_pMatInfo_14D413E20, name);
    void* sub = MatHolder_SetFrame_140745EF0(mat, b, a);
    if (!sub)
        return nullptr;
    IMatProxyTarget* target = g_pEngineSys_14D40B378->vtbl->GetObj(g_pEngineSys_14D40B378);
    IMatProxyTarget* proxy = reinterpret_cast<IMatProxyTarget*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(target))));
    target->vtbl->Apply(proxy, sub, 0);
    proxy->vtbl->Release(proxy);
    return mat;
}
