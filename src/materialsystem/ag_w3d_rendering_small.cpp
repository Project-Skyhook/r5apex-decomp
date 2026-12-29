// Small materialsystem, render context, and CUtlString helpers.

#include <stddef.h>
#include <stdint.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_w3d_ms {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct CUtlString_w3d_ms {
    char* m_pStr;
};

struct QueryMgr_w3d_ms {
    void** vtbl;
    void CreateQuery(const u64* desc, void** out) {
        using Fn = void (__fastcall*)(QueryMgr_w3d_ms*, const u64*, void**);
        reinterpret_cast<Fn>(vtbl[0xc0 / 8])(this, desc, out);
    }
};

struct MatDesc_w3d_ms {
    void** vtbl;
    void Release() {
        using Fn = void (__fastcall*)(MatDesc_w3d_ms*);
        reinterpret_cast<Fn>(vtbl[0x98 / 8])(this);
    }
};

extern "C" {
    IMemAlloc_w3d_ms* g_pMemAlloc_w3d_ms;
    IMemAlloc_w3d_ms* CreateGlobalMemAlloc_w3d_ms();

    u32 g_frameTimeIdx_w3d_ms;
    double g_frameTimeCur_w3d_ms;
    double g_frameTimeRing_w3d_ms[512];

    u8 g_cbCount41_w3d_ms;
    void* g_cbList41_w3d_ms[256];
    u8 g_cbCount43_w3d_ms;
    void* g_cbList43_w3d_ms[256];

    QueryMgr_w3d_ms* g_pQueryMgr_w3d_ms;

    MatDesc_w3d_ms* Mat_Find_w3d_ms(const char* name);
    void** Mat_AllocQuerySet_w3d_ms();
    void UtlStr_Clear_w3d_ms(CUtlString_w3d_ms* self);
}

// @decomp va=0x1403c6610 size=48 status=cleaned symbol=CMatSys_vfunc167_w3d
extern "C" DECOMP_NOINLINE void CMatSys_vfunc167_w3d(void* self, float dt) {
    g_frameTimeCur_w3d_ms = dt;
    g_frameTimeRing_w3d_ms[g_frameTimeIdx_w3d_ms] = dt;
    g_frameTimeIdx_w3d_ms = (g_frameTimeIdx_w3d_ms + 1) & 0x1ff;
}

// @decomp va=0x1403c0040 size=62 status=cleaned symbol=CMatSys_vfunc111_w3d
extern "C" DECOMP_NOINLINE MatDesc_w3d_ms* CMatSys_vfunc111_w3d(void* self, const char* name) {
    MatDesc_w3d_ms* p = name ? Mat_Find_w3d_ms(name) : nullptr;
    if (p) {
        p->Release();
    }
    return p;
}

// @decomp va=0x1403c9a10 size=72 status=cleaned symbol=CMatSys_vfunc43_w3d
extern "C" DECOMP_NOINLINE void CMatSys_vfunc43_w3d(void* self, void* pCb) {
    u8 n = g_cbCount43_w3d_ms;
    for (u64 i = 0; i < n; ++i) {
        if (pCb == g_cbList43_w3d_ms[i]) {
            g_cbList43_w3d_ms[i] = g_cbList43_w3d_ms[g_cbCount43_w3d_ms-- - 1];
            return;
        }
    }
}

// @decomp va=0x1403c99a0 size=72 status=cleaned symbol=CMatSys_vfunc41_w3d
extern "C" DECOMP_NOINLINE void CMatSys_vfunc41_w3d(void* self, void* pCb) {
    u8 n = g_cbCount41_w3d_ms;
    for (u64 i = 0; i < n; ++i) {
        if (pCb == g_cbList41_w3d_ms[i]) {
            g_cbList41_w3d_ms[i] = g_cbList41_w3d_ms[g_cbCount41_w3d_ms-- - 1];
            return;
        }
    }
}

// @decomp va=0x1403d4ad0 size=110 status=cleaned symbol=CMatRCtx_vfunc114_w3d
extern "C" DECOMP_NOINLINE void** CMatRCtx_vfunc114_w3d(void* self) {
    void** arr = Mat_AllocQuerySet_w3d_ms();
    for (int i = 0; i < 4; ++i) {
        int desc[2] = { 1, 0 };
        void* q = nullptr;
        g_pQueryMgr_w3d_ms->CreateQuery(reinterpret_cast<const u64*>(desc), &q);
        arr[i] = q;
    }
    return arr;
}

// @decomp va=0x140402e20 size=153 status=cleaned symbol=CUtlString_Set_w3d
extern "C" DECOMP_NOINLINE CUtlString_w3d_ms* CUtlString_Set_w3d(CUtlString_w3d_ms* self, const char* s) {
    if (self->m_pStr != s) {
        UtlStr_Clear_w3d_ms(self);
        if (s) {
            const char* p = s;
            while (*p) {
                ++p;
            }
            size_t len = static_cast<size_t>(p - s) + 1;
            IMemAlloc_w3d_ms* pAlloc = g_pMemAlloc_w3d_ms;
            if (!pAlloc) {
                pAlloc = CreateGlobalMemAlloc_w3d_ms();
                g_pMemAlloc_w3d_ms = pAlloc;
            }
            char* buf = static_cast<char*>(pAlloc->Alloc(len));
            self->m_pStr = buf;
            if (buf) {
                std::memcpy(buf, s, len);
            }
        }
    }
    return self;
}
