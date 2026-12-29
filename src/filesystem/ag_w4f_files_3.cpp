// Source Engine filesystem, zip pack, sorting, and container cleanup helpers.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" long _InterlockedIncrement(long volatile* Addend);
#pragma intrinsic(_InterlockedIncrement)

namespace
{
struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Realloc(void* ptr, size_t size) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* ptr) = 0;
};

struct SortItem32
{
    u64 q0;
    u64 q1;
    u32 d10;
    u32 d14;
    u32 d18;
    u32 d1c;
};
static_assert(sizeof(SortItem32) == 0x20, "SortItem32 size");

struct ZipDirEntry
{
    u32 offset; // +0x00
    u32 size;   // +0x04
    u32 hash;   // +0x08
    u32 pad_0c;
    u32 pad_10;
};
static_assert(sizeof(ZipDirEntry) == 0x14, "ZipDirEntry size");

struct ZipPackFile
{
    u8           pad_00[0x40];
    s64          baseOffset; // +0x40
    u8           pad_48[0x98];
    ZipDirEntry* entries;    // +0xe0
    u8           pad_e8[0x10];
    s32          entryCount; // +0xf8
};

struct RefTarget
{
    u8            pad_00[0x08];
    volatile long refs; // +0x08
};

struct CopyElem
{
    u32        d00;
    u32        pad_04;
    u64        q08;
    u16        w10;
    u8         pad_12[6];
    u64        q18;
    RefTarget* ref20;
    u8         b28;
    u8         pad_29[7];
};
static_assert(sizeof(CopyElem) == 0x30, "CopyElem size");

struct CopyVec
{
    CopyElem* items; // +0x00
    u8        pad_08[0x10];
    s32       count; // +0x18
};

struct CopyOwner
{
    u8      pad_00[0x08];
    CopyVec vec; // +0x08
};

struct UtlMemBuf
{
    void* mem;   // +0x00
    s64   alloc; // +0x08
    s64   grow;  // +0x10
};

struct MeshBufObj
{
    void*     vtbl0;   // +0x00
    void*     vtbl8;   // +0x08
    u8        pad_10[0x48];
    UtlMemBuf bufA;    // +0x58
    s32       countA;  // +0x70
    u32       pad_74;
    void*     ptrA;    // +0x78
    UtlMemBuf bufB;    // +0x80
    s32       countB;  // +0x98
    u32       pad_9c;
    void*     ptrB;    // +0xa0
};

struct Chunk80
{
    u8 data[0x80];
};
static_assert(sizeof(Chunk80) == 0x80, "Chunk80 size");

struct BigDestroyObj
{
    u8      pad_00[0x490];
    u8      sub490[0xb0];   // +0x490
    void*   p540;           // +0x540
    u8      pad_548[0x08];
    s32     ret550;         // +0x550
    u8      pad_554[0x05c];
    Chunk80 arrA[0x40];     // +0x5b0 .. +0x25b0
    Chunk80 arrB[0x40];     // +0x25b0 .. +0x45b0
    Chunk80 arrC[0x02];     // +0x45b0 .. +0x46b0
    Chunk80 arrD[0x02];     // +0x46b0 .. +0x47b0
    u8      pad_47b0[0x80]; // Wait: check exact end offsets
};
} // namespace

extern "C" {
extern IMemAlloc* g_pMemAlloc;      // 0x14d40b538
extern void*      g_vtbl_14135afe0; // 0x14135afe0
extern void*      g_vtbl_141324d00; // 0x141324d00

IMemAlloc* __cdecl CreateGlobalMemAlloc(void);                                      // 0x140462930
bool __fastcall sub_14039b330(void* ctx, const SortItem32* a, const SortItem32* b); // 0x14039b330
char* __cdecl   sub_1411bd6d0(char* dst, const char* src, size_t n);                // 0x1411bd6d0
char* __cdecl   sub_1411c1878(char* s);                                             // 0x1411c1878
bool __fastcall sub_14047d2e0(const char* path, char sep);                          // 0x14047d2e0
s32  __cdecl    sub_1411bc5ac(s32 ch);                                              // 0x1411bc5ac
void __fastcall sub_14038d780(CopyVec* v);                                          // 0x14038d780
void __fastcall sub_14038d620(CopyVec* v, s32 n);                                   // 0x14038d620
void* __cdecl   sub_14119e100(void* dst, const void* src, size_t n);                // 0x14119e100
void __fastcall sub_14038bec0(CopyElem* e);                                         // 0x14038bec0
void __fastcall sub_14037bf20(void* p);                                             // 0x14037bf20
void __fastcall sub_140368b50(void* p);                                             // 0x140368b50
}

static FORCEINLINE void SwapSortItem(SortItem32* a, SortItem32* b)
{
    SortItem32 tmp;
    tmp.q0 = b->q0;
    tmp.q1 = b->q1;
    tmp.d10 = b->d10;
    tmp.d14 = b->d14;
    tmp.d18 = b->d18;
    tmp.d1c = b->d1c;
    b->q0 = a->q0;
    b->q1 = a->q1;
    b->d10 = a->d10;
    b->d14 = a->d14;
    b->d18 = a->d18;
    b->d1c = a->d1c;
    a->q0 = tmp.q0;
    a->q1 = tmp.q1;
    a->d10 = tmp.d10;
    a->d14 = tmp.d14;
    a->d18 = tmp.d18;
    a->d1c = tmp.d1c;
}




static FORCEINLINE void PurgeUtlMem(UtlMemBuf* m)
{
    if (m->grow >= 0)
    {
        if (m->mem)
        {
            IMemAlloc* a = g_pMemAlloc;
            if (!a)
            {
                a = CreateGlobalMemAlloc();
                g_pMemAlloc = a;
            }
            a->Free(m->mem);
            m->mem = nullptr;
        }
        m->alloc = 0;
    }
}

// @decomp va=0x1403b9d70 symbol=MeshBufObj_Dtor_ag status=cleaned name=sub_1403b9d70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MeshBufObj_Dtor_ag(MeshBufObj* self)
{
    self->countB = 0;
    PurgeUtlMem(&self->bufB);
    self->ptrB = self->bufB.mem;
    PurgeUtlMem(&self->bufB);

    self->countA = 0;
    PurgeUtlMem(&self->bufA);
    self->ptrA = self->bufA.mem;
    PurgeUtlMem(&self->bufA);

    self->vtbl0 = &g_vtbl_14135afe0;
    self->vtbl8 = &g_vtbl_141324d00;
}


struct Sub490
{
    u8 data[0xb0];
    ~Sub490() { sub_140368b50(this); }
};

struct Chunk80Dtor
{
    u8 data[0x80];
    ~Chunk80Dtor() { sub_14037bf20(this); }
};

struct BigDestroyObjReal
{
    u8          pad_00[0x490];
    Sub490      sub490;        // +0x490
    void*       p540;          // +0x540
    u8          pad_548[0x08];
    s32         ret550;        // +0x550
    u8          pad_554[0x5c];
    Chunk80Dtor arrA[0x40];    // +0x5b0
    Chunk80Dtor arrB[0x40];    // +0x25b0
    Chunk80Dtor singleC;       // +0x45b0
    Chunk80Dtor arrD[2];       // +0x4630
    Chunk80Dtor arrE[2];       // +0x4730
    Chunk80Dtor singleF;       // +0x4830
};
static_assert(offsetof(BigDestroyObjReal, arrA) == 0x5b0, "arrA");
static_assert(offsetof(BigDestroyObjReal, singleC) == 0x45b0, "singleC");
static_assert(offsetof(BigDestroyObjReal, arrD) == 0x4630, "arrD");
static_assert(offsetof(BigDestroyObjReal, arrE) == 0x4730, "arrE");
static_assert(offsetof(BigDestroyObjReal, singleF) == 0x4830, "singleF");

// @decomp va=0x14036a870 symbol=BigDestroyObj_Free_ag status=cleaned name=sub_14036a870 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 BigDestroyObj_Free_ag(BigDestroyObjReal* self)
{
    if (!self)
        return 0;

    void* p540 = self->p540;
    s32 ret = self->ret550;
    if (p540 && (reinterpret_cast<uintptr_t>(p540) & 0xf) == 0)
    {
        IMemAlloc* a = g_pMemAlloc;
        if (!a)
        {
            a = CreateGlobalMemAlloc();
            g_pMemAlloc = a;
        }
        a->Free(p540);
    }

    self->~BigDestroyObjReal();

    if ((reinterpret_cast<uintptr_t>(self) & 0xf) == 0)
    {
        IMemAlloc* a = g_pMemAlloc;
        if (!a)
        {
            a = CreateGlobalMemAlloc();
            g_pMemAlloc = a;
        }
        a->Free(self);
    }
    return ret;
}

