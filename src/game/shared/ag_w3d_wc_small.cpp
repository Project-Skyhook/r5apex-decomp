// Shared weapons, combat, zipline, entity item, and CUtlVector destructor helpers.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_w3d_ws {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct CUtlMem_w3d_ws {
    void* m_pMemory;  // +0x00
    s64 m_nAlloc;     // +0x08
    s64 m_nGrow;      // +0x10 (negative = external)
};

struct UtlVec18_w3d_ws {
    void* vtbl;
    u8 pad08[0x10];
    CUtlMem_w3d_ws m_vec; // +0x18
};

struct UtlVec2_w3d_ws {
    void* vtbl;
    u8 pad08[0x10];
    CUtlMem_w3d_ws m_vec1; // +0x18
    u8 pad30[0x18];
    CUtlMem_w3d_ws m_vec2; // +0x48
};

struct ClientEntInfo_w3d_ws {
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0c[0x14];
};

struct EntInfo48_w3d_ws {
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0c[0x24];
};

struct EntOwnerVtbl_w3d_ws {
    bool Check4B8() {
        using Fn = bool (__fastcall*)(EntOwnerVtbl_w3d_ws*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[0x4b8 / 8])(this);
    }
    bool Check438() {
        using Fn = bool (__fastcall*)(EntOwnerVtbl_w3d_ws*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[0x438 / 8])(this);
    }
};

struct WeaponX_w3d_ws {
    u8 pad00[0x1300];
    u32 m_hOwner;
};

struct ZiplineMgr_w3d_ws {
    void** vtbl;
    void* Get50(s32 idx) {
        using Fn = void* (__fastcall*)(ZiplineMgr_w3d_ws*, s32);
        return reinterpret_cast<Fn>(vtbl[0x50 / 8])(this, idx);
    }
    void Call40(bool a, void* b, s32 c, u64 d) {
        using Fn = void (__fastcall*)(ZiplineMgr_w3d_ws*, bool, void*, s32, u64);
        reinterpret_cast<Fn>(vtbl[0x40 / 8])(this, a, b, c, d);
    }
};

struct CZipline_w3d_ws {
    u8 pad00[0xe60];
    s32 m_idx;
};

extern "C" {
    IMemAlloc_w3d_ws* g_pMemAlloc_w3d_ws;
    IMemAlloc_w3d_ws* CreateGlobalMemAlloc_w3d_ws();
    u8 g_vtbl_vec_w3d_ws;

    ClientEntInfo_w3d_ws g_clientEntList_w3d_ws[0x10000];
    EntInfo48_w3d_ws g_entList48_w3d_ws[0x10000];
    ZiplineMgr_w3d_ws* g_pZiplineMgr_w3d_ws;

    void Vec_Destruct_w3d_ws(CUtlMem_w3d_ws* v);
    void Vec_BaseDtor_w3d_ws(void* self);
    const char* GetKey_7bee60_w3d_ws(void* self);
    s32 FindItem_c18a70_w3d_ws(void* ctx, const char* key, s32 a, s32 b, void* c);
    void SetItemI_c191c0_w3d_ws(void* ent, void* ctx, s32 idx, s32 val);
    void SetItemP_c19690_w3d_ws(void* ent, void* ctx, s32 idx, void* val);
}

static __forceinline void PurgeVec_w3d_ws(CUtlMem_w3d_ws* v) {
    if (v->m_nGrow >= 0) {
        if (v->m_pMemory) {
            void* pMem = v->m_pMemory;
            IMemAlloc_w3d_ws* pAlloc = g_pMemAlloc_w3d_ws;
            if (!pAlloc) {
                pAlloc = CreateGlobalMemAlloc_w3d_ws();
                pMem = v->m_pMemory;
                g_pMemAlloc_w3d_ws = pAlloc;
            }
            pAlloc->Free(pMem);
            v->m_pMemory = nullptr;
        }
        v->m_nAlloc = 0;
    }
}

static __forceinline void* LookupClient_w3d_ws(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_clientEntList_w3d_ws[i].m_SerialNumber == static_cast<s32>(h >> 16)) {
        return g_clientEntList_w3d_ws[i].m_pEntity;
    }
    return nullptr;
}

static __forceinline void* LookupEnt48_w3d_ws(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_entList48_w3d_ws[i].m_SerialNumber == static_cast<s32>(h >> 16)) {
        return g_entList48_w3d_ws[i].m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140fd2fc0 size=71 status=cleaned symbol=CZipline_vfunc24_w3d
extern "C" DECOMP_NOINLINE void CZipline_vfunc24_w3d(CZipline_w3d_ws* self) {
    void* ent = g_pZiplineMgr_w3d_ws->Get50(self->m_idx);
    if (ent) {
        g_pZiplineMgr_w3d_ws->Call40(true, ent, -1, 0);
    }
}

// @decomp va=0x140a5bf30 size=106 status=cleaned symbol=WeaponX_vfunc135_w3d
extern "C" DECOMP_NOINLINE bool WeaponX_vfunc135_w3d(WeaponX_w3d_ws* self) {
    EntOwnerVtbl_w3d_ws* owner = static_cast<EntOwnerVtbl_w3d_ws*>(LookupClient_w3d_ws(self->m_hOwner));
    return owner && owner->Check4B8() && reinterpret_cast<u8*>(owner)[0x3a93] && owner->Check438();
}

// @decomp va=0x1410360d0 size=143 status=cleaned symbol=EntItemSetI_10360d0_w3d
extern "C" DECOMP_NOINLINE void EntItemSetI_10360d0_w3d(u8* self, void* ctx, s32 val) {
    const char* key = GetKey_7bee60_w3d_ws(self);
    s32 idx = FindItem_c18a70_w3d_ws(ctx, key, 3, -1, nullptr);
    if (idx >= 0) {
        SetItemI_c191c0_w3d_ws(LookupEnt48_w3d_ws(*reinterpret_cast<u32*>(self + 0xb10)), ctx, idx, val);
    }
}

// @decomp va=0x141036360 size=143 status=cleaned symbol=EntItemSetP_1036360_w3d
extern "C" DECOMP_NOINLINE void EntItemSetP_1036360_w3d(u8* self, void* ctx, void* val) {
    const char* key = GetKey_7bee60_w3d_ws(self);
    s32 idx = FindItem_c18a70_w3d_ws(ctx, key, 3, -1, nullptr);
    if (idx >= 0) {
        SetItemP_c19690_w3d_ws(LookupEnt48_w3d_ws(*reinterpret_cast<u32*>(self + 0xb10)), ctx, idx, val);
    }
}

// @decomp va=0x140fbc820 size=120 status=cleaned symbol=UtlVec18_Dtor_w3d
extern "C" DECOMP_NOINLINE void UtlVec18_Dtor_w3d(UtlVec18_w3d_ws* self) {
    Vec_Destruct_w3d_ws(&self->m_vec);
    PurgeVec_w3d_ws(&self->m_vec);
    self->vtbl = &g_vtbl_vec_w3d_ws;
    Vec_BaseDtor_w3d_ws(self);
}

// @decomp va=0x140fea740 size=193 status=cleaned symbol=UtlVec2_Dtor_w3d
extern "C" DECOMP_NOINLINE void UtlVec2_Dtor_w3d(UtlVec2_w3d_ws* self) {
    Vec_Destruct_w3d_ws(&self->m_vec2);
    PurgeVec_w3d_ws(&self->m_vec2);
    Vec_Destruct_w3d_ws(&self->m_vec1);
    PurgeVec_w3d_ws(&self->m_vec1);
    self->vtbl = &g_vtbl_vec_w3d_ws;
    Vec_BaseDtor_w3d_ws(self);
}
