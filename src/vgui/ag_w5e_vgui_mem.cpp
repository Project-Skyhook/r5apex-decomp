// @decomp-ltcg
// VGUI IMemAlloc menu item creation, CUtlVector growth/copy, and KeyValues helpers.

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5eVguiMem {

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
    IMemAlloc_vm* g_pMemAlloc_vm;
    IMemAlloc_vm* CreateGlobalMemAlloc_vm();
    void* memcpy_vm(void* dst, const void* src, size_t n);
    void GrowVecInt_1e9c50_vm(void* vec, s64 count);
    void PushVecPtr_1e97e0_vm(void* vec, void** elem);
    void* Ctor_50bf30_vm(void* mem, void* owner);
    void KV_Dtor_473210_vm(void* kv);
    void* KV_MakeCopy_475760_vm(void* kv);
    void* g_pKVSystem_vm;
}

static FORCEINLINE IMemAlloc_vm* EnsureMem_vm() {
    IMemAlloc_vm* p = g_pMemAlloc_vm;
    if (!p) {
        p = CreateGlobalMemAlloc_vm();
        g_pMemAlloc_vm = p;
    }
    return p;
}

static FORCEINLINE void DeleteKV_vm(void* kv) {
    if (kv) {
        KV_Dtor_473210_vm(kv);
        reinterpret_cast<IKVSys_vm*>(&g_pKVSystem_vm)->Free(kv);
    }
}

template <typename T, s64 InitCount>
struct UtlMem_vm {
    T* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize) {
        if (nGrowSize) {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        } else {
            if (!nAllocationCount) {
                nAllocationCount = InitCount;
            }
            while (nAllocationCount < nNewSize) {
                nAllocationCount *= 2;
            }
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow(s64 num) {
        if (m_nGrowSize < 0) {
            return;
        }
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested) {
            if (nNew == 0 && nAllocationRequested < 0) {
                nNew = -1;
            } else {
                while (nNew < nAllocationRequested) {
                    nNew = (nNew + nAllocationRequested) / 2;
                }
            }
        }
        m_nAllocCount = nNew;
        if (m_pMemory) {
            m_pMemory = static_cast<T*>(EnsureMem_vm()->Realloc(m_pMemory, m_nAllocCount * static_cast<s64>(sizeof(T))));
        } else {
            size_t nBytes = m_nAllocCount * static_cast<s64>(sizeof(T));
            m_pMemory = static_cast<T*>(EnsureMem_vm()->Alloc(nBytes));
        }
    }
};

template <typename T, s64 InitCount = 4>
struct UtlVec_vm {
    UtlMem_vm<T, InitCount> m_Memory;
    s32 m_Size;
    u32 pad1C;

    FORCEINLINE s32 AddUninitialized() {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0) {
            m_Memory.Grow(static_cast<s64>(idx + 1));
        }
        m_Size++;
        return idx;
    }

    FORCEINLINE void AddToTail(const T& elem) {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0) {
            m_Memory.Grow(static_cast<s64>(idx + 1));
        }
        m_Size++;
        m_Memory.m_pMemory[idx] = elem;
    }
};

struct UtlVecInt_vm {
    s32* m_pMemory;        // +0x00
    s64 m_nAllocCount;     // +0x08
    s64 m_nGrowSize;       // +0x10
    s32 m_nSize;           // +0x18
    u32 pad1C;

    FORCEINLINE void AddToTail(s32 val) {
        s32 idx = m_nSize;
        s64 need = static_cast<s64>(idx + 1) - m_nAllocCount;
        if (need > 0) {
            GrowVecInt_1e9c50_vm(this, need);
        }
        ++m_nSize;
        m_pMemory[idx] = val;
    }
};

struct UtlVecPtr_vm {
    void** m_pMemory;      // +0x00
    s64 m_nAllocCount;     // +0x08
    s64 m_nGrowSize;       // +0x10
    s32 m_nSize;           // +0x18
    u32 pad1C;
};

struct Menu_vm {
    u8 pad00[0x2BC];
    s32 m_nItemCount2BC;   // +0x2BC
    u8 pad2C0[0x50];
    UtlVecInt_vm m_vec310; // +0x310
    UtlVecPtr_vm m_vec330; // +0x330
};

struct MenuBar_vm {
    u8 pad00[0x280];
    UtlVec_vm<void*, 4> m_menus; // +0x280
};

struct TreeData_4d1be0_vm {
    u8 pad00[0x18];
    void** m_pItems;       // +0x18
    u8 pad20[0x10];
    s32 m_nCount;          // +0x30
};

struct Holder_4d1be0_vm {
    u8 pad00[0x30];
    TreeData_4d1be0_vm* m_pData; // +0x30
};

struct TreeChild_508890_vm {
    u8 pad00[0x288];
    void* m_pVal288;       // +0x288
};

struct Tree_508890_vm {
    u8 pad00[0x2F0];
    TreeChild_508890_vm** m_pKids; // +0x2F0
    u8 pad2F8[0x10];
    s32 m_nKidCount;               // +0x308
};

struct Entry24_vm {
    void* m_pVal00;
    void* m_pVal08;
    s32 m_nFlags10;
    u16 pad14;
    u8 m_bFlag16;
    u8 pad17;
}; // size 0x18

struct Holder_496ca0_vm {
    u8 pad00[0xC0];
    UtlVec_vm<Entry24_vm, 2> m_vec; // +0xC0
};

struct Holder_4bd910_vm {
    u8 pad00[0x4A0];
    void* m_pKV4A0; // +0x4A0
};

struct BuildModeDialog_vm {
    void** vtbl;
    u8 pad08[0x3C0];
    void*** m_pCtrl3C8;     // +0x3C8
    void*** m_pCtrl3D0;     // +0x3D0
    u8 pad3D8[0x20];
    void*** m_pCtrl3F8;     // +0x3F8
    u8 pad400[0x38];
    void* m_pKV438;         // +0x438
    void* m_pKV440;         // +0x440
    char m_szName[0x100];   // +0x448
};

} // namespace AgW5eVguiMem

using namespace AgW5eVguiMem;

// @decomp va=0x140511490 size=173 status=cleaned symbol=Menu__vfunc_263_vm
extern "C" DECOMP_NOINLINE void Menu__vfunc_263_vm(Menu_vm* self, s32 val) {
    UtlVecInt_vm* vec = &self->m_vec310;
    vec->AddToTail(val);

    void* mem = EnsureMem_vm()->Alloc(0x280);
    void* obj = mem ? Ctor_50bf30_vm(mem, self) : nullptr;
    PushVecPtr_1e97e0_vm(&self->m_vec330, &obj);
}

// @decomp va=0x1405113d0 size=179 status=cleaned symbol=Menu__vfunc_262_vm
extern "C" DECOMP_NOINLINE void Menu__vfunc_262_vm(Menu_vm* self) {
    s32 val = self->m_nItemCount2BC - 1;
    UtlVecInt_vm* vec = &self->m_vec310;
    vec->AddToTail(val);

    void* mem = EnsureMem_vm()->Alloc(0x280);
    void* obj = mem ? Ctor_50bf30_vm(mem, self) : nullptr;
    PushVecPtr_1e97e0_vm(&self->m_vec330, &obj);
}

// @decomp va=0x1404bac00 size=361 status=cleaned symbol=MenuBar__vfunc_239_vm
extern "C" DECOMP_NOINLINE void MenuBar__vfunc_239_vm(MenuBar_vm* self, void*** menu) {
    using Fn = void (__fastcall*)(void*, void*);
    reinterpret_cast<Fn>(menu[0][0x188 / 8])(menu, self);
    reinterpret_cast<Fn>(menu[0][0x1B0 / 8])(menu, self);
    void* p = menu;
    self->m_menus.AddToTail(p);
}

// @decomp va=0x1404d1be0 size=372 status=cleaned symbol=shared_vfunc_4d1be0_vm
extern "C" DECOMP_NOINLINE void shared_vfunc_4d1be0_vm(Holder_4d1be0_vm* self, UtlVec_vm<void*, 4>* out) {
    out->m_Size = 0;
    s64 count = self->m_pData->m_nCount;
    for (s64 i = 0; i < count; ++i) {
        out->AddToTail(self->m_pData->m_pItems[i]);
    }
}

// @decomp va=0x140508890 size=376 status=cleaned symbol=CVGuiTree__vfunc_263_vm
extern "C" DECOMP_NOINLINE void CVGuiTree__vfunc_263_vm(Tree_508890_vm* self, UtlVec_vm<void*, 4>* out) {
    out->m_Size = 0;
    s64 count = self->m_nKidCount;
    for (s64 i = 0; i < count; ++i) {
        TreeChild_508890_vm* kid = self->m_pKids[i];
        out->AddToTail(kid->m_pVal288);
    }
}

// @decomp va=0x140496ca0 size=394 status=cleaned symbol=Holder_496ca0_Add_vm
extern "C" DECOMP_NOINLINE void Holder_496ca0_Add_vm(Holder_496ca0_vm* self, void* p08, void* p00) {
    s32 idx = self->m_vec.AddUninitialized();
    self->m_vec.m_Memory.m_pMemory[idx].m_nFlags10 = 0;
    self->m_vec.m_Memory.m_pMemory[idx].m_pVal00 = p00;
    self->m_vec.m_Memory.m_pMemory[idx].m_pVal08 = p08;
    self->m_vec.m_Memory.m_pMemory[idx].m_bFlag16 = 0;
}

// @decomp va=0x1404bd910 size=108 status=cleaned symbol=Holder_SetKV4A0_vm
extern "C" DECOMP_NOINLINE void Holder_SetKV4A0_vm(Holder_4bd910_vm* self, void* kv) {
    if (self->m_pKV4A0) {
        DeleteKV_vm(self->m_pKV4A0);
        self->m_pKV4A0 = nullptr;
    }
    if (kv) {
        self->m_pKV4A0 = KV_MakeCopy_475760_vm(kv);
    }
}

// @decomp va=0x140495160 size=138 status=cleaned symbol=BuildModeDialog__vfunc_316_vm
extern "C" DECOMP_NOINLINE void BuildModeDialog__vfunc_316_vm(BuildModeDialog_vm* self) {
    if (self->m_pKV440) {
        DeleteKV_vm(self->m_pKV440);
        self->m_pKV440 = nullptr;
    }
    using GetKVFn = void* (__fastcall*)(void*);
    using GetStrFn = const char* (__fastcall*)(void*);
    self->m_pKV440 = reinterpret_cast<GetKVFn>(self->vtbl[0x9A8 / 8])(self);
    const char* name = reinterpret_cast<GetStrFn>(self->m_pCtrl3C8[0][0xC8 / 8])(self->m_pCtrl3C8);
    char* dst = self->m_szName;
    memcpy_vm(dst, name, 0xFF);
    dst[0xFE] = '\0';
}
