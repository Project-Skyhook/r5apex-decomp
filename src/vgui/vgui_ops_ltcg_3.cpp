// @decomp-ltcg
// VGUI memory-allocated constructors, deleting destructors, and container cleanup.

#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5dVguiMem {

struct IMemAlloc_vm {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct IKVSys_vm {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_vm* g_pMemAlloc_vm;
    IMemAlloc_vm* CreateGlobalMemAlloc_vm();
}

struct UtlMem_vm {
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    void Purge() {
        if (m_nGrowSize >= 0) {
            if (m_pMemory) {
                IMemAlloc_vm* pAlloc = g_pMemAlloc_vm;
                void* pMem = m_pMemory;
                if (!pAlloc) {
                    pAlloc = CreateGlobalMemAlloc_vm();
                    g_pMemAlloc_vm = pAlloc;
                    pMem = m_pMemory;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

extern "C" {
    IMemAlloc_vm* g_pMemAlloc_vm;
    IMemAlloc_vm* CreateGlobalMemAlloc_vm();
    void CRT_free_vm(void* p, size_t sz);
    void VecPush_1e97e0_vm(void* vec, void* elemPtr);
    float KV_GetFloat_vm(void* kv, const char* key, float defVal);
    const char* KV_GetString_vm(void* kv, const char* key, const char* defVal);
    void BaseApplySettings_4ca510_vm(void* self, void* kv);
    void KV_Dtor_vm(void* kv);
    void BaseDtor_4ab150_vm(void* self);
    void BaseDtor_4be130_vm(void* self);
    void* g_pKVSystem_vm;
    void* g_pActive_4979a0_vm;
    u8 g_vtbl_4a8f30_vm;
    u8 g_vtbl_4979a0_vm;
    u8 g_vtbl_ListViewItem_vm;
    u8 g_vtbl_QueryBox_vm;
}

static __forceinline IMemAlloc_vm* EnsureMem_vm() {
    IMemAlloc_vm* p = g_pMemAlloc_vm;
    if (!p) {
        p = CreateGlobalMemAlloc_vm();
        g_pMemAlloc_vm = p;
    }
    return p;
}

static __forceinline void MemFree_vm(void* ptr) {
    EnsureMem_vm()->Free(ptr);
}

static __forceinline void DeleteKV_vm(void* kv) {
    if (kv) {
        KV_Dtor_vm(kv);
        reinterpret_cast<IKVSys_vm*>(&g_pKVSystem_vm)->Free(kv);
    }
}

struct Obj_4a8f30_vm {
    void* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nCount;
    u32 pad1C;
    u8 m_bFlag20;
};

struct ContProgBar_vm {
    u8 pad00[0x284];
    float m_flProgress;   // +0x284
    u8 pad288[0x10];
    char* m_pszVar;       // +0x298
};

struct Elem30_vm {
    UtlMem_vm m_mem;      // +0x00
    s32 m_nCount;         // +0x18
    u8 pad1C[0x14];
}; // size 0x30

struct Obj_532a30_vm {
    Elem30_vm* m_pElems;  // +0x00
    u8 pad08[0x10];
    s32 m_nElemCount;     // +0x18
    u32 pad1C;
    void** m_pPtrs;       // +0x20
    u8 pad28[0x10];
    s32 m_nPtrCount;      // +0x38
};

struct UtlVec20_vm {
    UtlMem_vm m_mem;      // +0x00
    s32 m_nCount;         // +0x18
    u32 pad1C;

    ~UtlVec20_vm() {
        m_nCount = 0;
        m_mem.Purge();
        m_mem.Purge();
    }
}; // size 0x20

struct Obj_4979a0_vm {
    void* vtbl;
    u8 pad08[0x320];
    void* m_pKV328;       // +0x328
    u8 pad330[0x50];
    UtlVec20_vm m_vecs[7];// +0x380..+0x460
};

struct ListViewItem_vm {
    void* vtbl;
    u8 pad08[0x330];
    void* m_pKV;          // +0x338
}; // size 0x350

struct QueryBox_vm {
    void* vtbl;
    u8 pad08[0x3F8];
    void** m_pChild400;   // +0x400
    void* m_pKV408;       // +0x408
    void* m_pKV410;       // +0x410
}; // size 0x418

} // namespace AgW5dVguiMem

using namespace AgW5dVguiMem;

// @decomp va=0x1404a8f30 size=124 status=cleaned symbol=Obj_4a8f30_Ctor_vm
extern "C" DECOMP_NOINLINE Obj_4a8f30_vm* Obj_4a8f30_Ctor_vm(Obj_4a8f30_vm* self) {
    self->m_pMem = nullptr;
    self->m_nAlloc = 0;
    self->m_nGrow = 0;
    self->m_nCount = 0;
    self->m_bFlag20 = 0;
    void* mem = EnsureMem_vm()->Alloc(8);
    if (mem) {
        *static_cast<void**>(mem) = &g_vtbl_4a8f30_vm;
    } else {
        mem = nullptr;
    }
    void* elem = mem;
    VecPush_1e97e0_vm(self, &elem);
    return self;
}

// @decomp va=0x1404b7d60 size=127 status=cleaned symbol=ListViewItem__DeletingDtor_vm
extern "C" DECOMP_NOINLINE ListViewItem_vm* ListViewItem__DeletingDtor_vm(ListViewItem_vm* self, u32 flags) {
    void* kv = self->m_pKV;
    self->vtbl = &g_vtbl_ListViewItem_vm;
    if (kv) {
        KV_Dtor_vm(kv);
        reinterpret_cast<IKVSys_vm*>(&g_pKVSystem_vm)->Free(kv);
        self->m_pKV = nullptr;
    }
    BaseDtor_4ab150_vm(self);
    if (flags & 1) {
        CRT_free_vm(self, 0x350);
    }
    return self;
}

// @decomp va=0x1404d8690 size=182 status=cleaned symbol=QueryBox__DeletingDtor_vm
extern "C" DECOMP_NOINLINE QueryBox_vm* QueryBox__DeletingDtor_vm(QueryBox_vm* self, u32 flags) {
    self->vtbl = &g_vtbl_QueryBox_vm;
    void* child = self->m_pChild400;
    if (child) {
        using Fn = void (__fastcall*)(void*, s32);
        reinterpret_cast<Fn>((*reinterpret_cast<void***>(child))[0x128 / 8])(child, 1);
    }
    DeleteKV_vm(self->m_pKV410);
    DeleteKV_vm(self->m_pKV408);
    BaseDtor_4be130_vm(self);
    if (flags & 1) {
        CRT_free_vm(self, 0x418);
    }
    return self;
}

// @decomp va=0x1404d8200 size=251 status=cleaned symbol=ContinuousProgressBar__ApplySettings_vm
extern "C" DECOMP_NOINLINE void ContinuousProgressBar__ApplySettings_vm(ContProgBar_vm* self, void* kv) {
    self->m_flProgress = KV_GetFloat_vm(kv, "progress", 0.0f);
    const char* var = KV_GetString_vm(kv, "variable", "");
    if (var && *var != '\0') {
        MemFree_vm(self->m_pszVar);
        s64 len = static_cast<s64>(strlen(var)) + 1;
        char* dst = static_cast<char*>(EnsureMem_vm()->Alloc(len));
        self->m_pszVar = dst;
        char ch;
        do {
            ch = *var++;
            *dst++ = ch;
        } while (ch != '\0');
    }
    BaseApplySettings_4ca510_vm(self, kv);
}

// @decomp va=0x140532a30 size=289 status=cleaned symbol=Obj_532a30_Clear_vm
extern "C" DECOMP_NOINLINE void Obj_532a30_Clear_vm(Obj_532a30_vm* self) {
    for (s32 i = 0; i < self->m_nPtrCount; ++i) {
        void* p = self->m_pPtrs[i];
        if (p) {
            using DtorFn = void (__fastcall*)(void*, s32);
            reinterpret_cast<DtorFn>((*reinterpret_cast<void***>(p))[0])(p, 1);
        }
    }
    self->m_nPtrCount = 0;
    _ReadWriteBarrier();
    for (s32 i = self->m_nElemCount - 1; i >= 0; --i) {
        Elem30_vm* e = &self->m_pElems[i];
        e->m_nCount = 0;
        e->m_mem.Purge();
        e->m_mem.Purge();
    }
    self->m_nElemCount = 0;
}

// @decomp va=0x1404979a0 size=291 status=cleaned symbol=Obj_4979a0_Dtor_vm
extern "C" DECOMP_NOINLINE void Obj_4979a0_Dtor_vm(Obj_4979a0_vm* self) {
    void* kv = self->m_pKV328;
    self->vtbl = &g_vtbl_4979a0_vm;
    if (kv) {
        KV_Dtor_vm(kv);
        reinterpret_cast<IKVSys_vm*>(&g_pKVSystem_vm)->Free(kv);
    }
    if (g_pActive_4979a0_vm) {
        if (g_pActive_4979a0_vm == self) {
            g_pActive_4979a0_vm = nullptr;
        }
    }
    self->~Obj_4979a0_vm();
    BaseDtor_4ab150_vm(self);
}
