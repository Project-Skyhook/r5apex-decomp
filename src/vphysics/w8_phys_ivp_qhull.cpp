// IVP hash initialization and QHull set replace helpers
#include "tier0/platform.h"

namespace PhysIvpQHullImpl
{
    struct IMemAlloc
    {
        virtual void V00();
        virtual void* Alloc(u64 sz); // +0x08
    };
    extern IMemAlloc* g_pMemAlloc;
    extern IMemAlloc* CreateGlobalMemAlloc();
    extern void* MemSet(void* dst, int val, u64 n);

    struct HashTable8
    {
        s32 mask;     // +0x00
        s32 capacity; // +0x04
        void** table; // +0x08
    };

    struct HashStore18
    {
        s32 capacity; // +0x00
        s32 mask;     // +0x04
        s32 count;    // +0x08
        s32 pad0C;
        void** table; // +0x10
        void* extra;  // +0x18
    };

    struct SetT
    {
        s32 maxsize; // +0x00
        u32 pad04;
        union
        {
            void* p[1];
            struct
            {
                s32 actualsize;
            } s;
        } e; // +0x08
    };

    extern "C" void QHull_PrintFunc(const char* fmt, ...);
    extern "C" void QHull_PrintSet(void* fp, const char* str, SetT* set);
    extern "C" [[noreturn]] void QHull_ErrExit(int exitcode, void* facet, void* ridge);
    extern "C" void* g_qh_ferr;
}

using namespace PhysIvpQHullImpl;

// @decomp va=0x1405898d0 symbol=IVP_HashTable_Init status=cleaned name=IVP_HashTable_Init subsys=physics
extern "C" DECOMP_NOINLINE HashTable8* IVP_HashTable_Init(HashTable8* self, s32 size, s32 mask, void** tablePtr)
{
    IMemAlloc* alloc = g_pMemAlloc;
    s32 bytes = size * 8;
    self->capacity = size;
    self->mask = mask;
    self->table = tablePtr;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(bytes);
    MemSet(mem, 0, bytes);
    *reinterpret_cast<void**>(&self[1]) = mem;
    return self;
}

// @decomp va=0x14058a850 symbol=IVP_HashStore_Init status=cleaned name=IVP_HashStore_Init subsys=physics
extern "C" DECOMP_NOINLINE HashStore18* IVP_HashStore_Init(HashStore18* self, s32 size)
{
    self->capacity = size;
    self->mask = size - 1;
    s32 bytes = size * 24;
    self->count = 0;
    self->extra = nullptr;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* mem = g_pMemAlloc->Alloc(bytes);
    MemSet(mem, 0, bytes);
    self->table = static_cast<void**>(mem);
    return self;
}

// @decomp va=0x140584550 symbol=qh_setreplace status=cleaned name=qh_setreplace subsys=physics
extern "C" DECOMP_NOINLINE void qh_setreplace(SetT* set, void* oldelem, void* newelem)
{
    void** elemp = &set->e.p[0];
    void* elem = *elemp;
    while (elem != oldelem)
    {
        if (!elem)
            goto not_found;
        elem = *++elemp;
    }
    if (elem)
    {
        *elemp = newelem;
        return;
    }
not_found:
    QHull_PrintFunc("qhull internal error (qh_setreplace): elem %p not found in set\n", oldelem);
    QHull_PrintSet(g_qh_ferr, "set: ", set);
    QHull_ErrExit(5, nullptr, nullptr);
}
