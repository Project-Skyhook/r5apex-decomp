// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <string.h>

// --- Merged from filesystem_ops_10.cpp ---
namespace ag_u0 {
// CMatQueuedRenderContext queued command enqueuers.


namespace QueuedRenderW4C
{
struct Context
{
    u8    reserved[0x100];
    void* immediate;
};

struct CommandBuffer
{
    void* reserved;
    u8*   data;
    u32   writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static FORCEINLINE void ClearSlot(void* command, size_t offset)
{
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

struct Cmd3Bool
{
    void* fn;
    void* immediate;
    u8    a;
    u8    b;
    u8    c;
    u8    pad[5];
};
static_assert(sizeof(Cmd3Bool) == 0x18, "Cmd3Bool size");

struct Cmd4Bool
{
    void* fn;
    void* immediate;
    u8    a;
    u8    b;
    u8    c;
    u8    d;
    u8    pad[4];
};
static_assert(sizeof(Cmd4Bool) == 0x18, "Cmd4Bool size");
}

using namespace QueuedRenderW4C;

extern "C" void Play_1403CB590(CommandBuffer*);
extern "C" void Play_1403CB6C0(CommandBuffer*);
extern "C" void QueuedFn_1403CC574(void*, u8, u8, u8);
extern "C" void QueuedFn_1403CC4A0(void*, u8, u8, u8);
extern "C" void QueuedFn_1403CC258(void*, u8, u8, u8, u8);

// @decomp va=0x1403b7730 symbol=CMatQueuedRenderContext_vfunc_26 status=cleaned name=CMatQueuedRenderContext::vfunc_26 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_26(Context* self, u8 a, u8 b, u8 c)
{
    void* imm = self->immediate;
    Cmd3Bool* cmd = Reserve<Cmd3Bool>(Play_1403CB590);
    ClearSlot(cmd, 0x10);
    cmd->fn = reinterpret_cast<void*>(&QueuedFn_1403CC574);
    cmd->immediate = imm;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Cmd3Bool));
}

// @decomp va=0x1403b8760 symbol=CMatQueuedRenderContext_vfunc_107 status=cleaned name=CMatQueuedRenderContext::vfunc_107 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_107(Context* self, u8 a, u8 b, u8 c)
{
    void* imm = self->immediate;
    Cmd3Bool* cmd = Reserve<Cmd3Bool>(Play_1403CB590);
    ClearSlot(cmd, 0x10);
    cmd->fn = reinterpret_cast<void*>(&QueuedFn_1403CC4A0);
    cmd->immediate = imm;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Cmd3Bool));
}

// @decomp va=0x1403b87f0 symbol=CMatQueuedRenderContext_vfunc_108 status=cleaned name=CMatQueuedRenderContext::vfunc_108 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_108(Context* self, u8 a, u8 b, u8 c, u8 d)
{
    void* imm = self->immediate;
    Cmd4Bool* cmd = Reserve<Cmd4Bool>(Play_1403CB6C0);
    ClearSlot(cmd, 0x10);
    cmd->fn = reinterpret_cast<void*>(&QueuedFn_1403CC258);
    cmd->d = d;
    cmd->immediate = imm;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Cmd4Bool));
}
} // namespace ag_u0

// --- Merged from filesystem_ops_11.cpp ---
namespace ag_u1 {
// Source Engine filesystem: exact material subrect accessors.

namespace
{
struct SubRectParam
{
    u16 id;
    u16 offset;
    u8  type;
    u8  flags;
};
static_assert(sizeof(SubRectParam) == 6, "SubRectParam size");

struct MatVtbl107
{
    void* pad[0x358 / 8];
    s32(__fastcall* GetIntParam)(void* self, s16 idx);
};

struct MatBaseObj
{
    MatVtbl107* vtable;
};

struct MatSubRect
{
    u8            pad_00[0x08];
    MatBaseObj*   base;
    u8            pad_10[0x30];
    SubRectParam* params;
    u8*           data;
};
} // namespace

// @decomp va=0x1403b67c0 symbol=CMaterialSubRect_vfunc_107 status=cleaned name=CMaterialSubRect::vfunc_107 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 CMaterialSubRect_vfunc_107(MatSubRect* self, s16 idx)
{
    if (idx < 1000)
        return self->base->vtable->GetIntParam(self->base, idx);
    SubRectParam* p = self->params + (idx - 1000);
    u8* ptr = p->offset + self->data;
    return (p->type == 0) ? *reinterpret_cast<s32*>(ptr) : static_cast<s32>(*reinterpret_cast<float*>(ptr));
}
} // namespace ag_u1

// --- Merged from filesystem_ops_12.cpp ---
namespace ag_u2 {
// Source Engine filesystem, zip pack, sorting, and container cleanup helpers.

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
} // namespace ag_u2

// --- Merged from filesystem_ops_13.cpp ---
namespace ag_u3 {
// Source Engine filesystem, allocator, and resource destructor helpers.

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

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
    virtual size_t GetSize(void* ptr) = 0;
};

struct RefCountObj
{
    virtual void DeleteThis(s32 flags) = 0;
    virtual bool OnZeroRef() = 0;
    volatile long refs; // +0x08
};

struct PackRef : public RefCountObj
{
    u8    cs[0x28];     // +0x10
    u8    pad_38[0x30];
    u8    bClose;       // +0x68
    u8    pad_69[0x0b];
    s32   openCount;    // +0x74
    void* hFS;          // +0x78
    u8    pad_80[0x58];
    void* fsSys;        // +0xd8
};
static_assert(offsetof(PackRef, cs) == 0x10, "PackRef::cs");
static_assert(offsetof(PackRef, bClose) == 0x68, "PackRef::bClose");
static_assert(offsetof(PackRef, openCount) == 0x74, "PackRef::openCount");
static_assert(offsetof(PackRef, hFS) == 0x78, "PackRef::hFS");
static_assert(offsetof(PackRef, fsSys) == 0xd8, "PackRef::fsSys");

struct FileWrap
{
    u8       pad_00[0x10];
    PackRef* pack; // +0x10
    u8       pad_18[0x10];
};
static_assert(sizeof(FileWrap) == 0x28, "FileWrap size");

struct FileHandleObj
{
    void*     vtbl;    // +0x00
    void*     buf;     // +0x08
    FileWrap* wrap;    // +0x10
    u8        pad_18[0x60];
    void*     hFS;     // +0x78
    void*     fsSys;   // +0x80
    u32       tag;     // +0x88
    u32       pad_8c;
};
static_assert(sizeof(FileHandleObj) == 0x90, "FileHandleObj size");

struct SubChunk37
{
    u8    pad_00[0xa8];
    void* pA8; // +0xa8
    u8    pad_b0[0x08];
    void* pB8; // +0xb8
};

struct Chunk37bf
{
    void*       p00;
    u8          pad_08[0x08];
    void*       p10;
    u8          pad_18[0x08];
    void*       p20;
    u8          pad_28[0x08];
    void*       p30;
    u8          pad_38[0x08];
    SubChunk37* p40;
};

struct Chunk368b
{
    u8    pad_00[0x48];
    void* p48;
    u8    pad_50[0x08];
    void* p58;
    u8    pad_60[0x08];
    void* p68;
};

struct TexSlot
{
    u8    pad_00[0x10];
    void* ptr; // +0x10
    u8    pad_18[0x40];
};
static_assert(sizeof(TexSlot) == 0x58, "TexSlot size");

struct ColorCorrEntry
{
    u8    pad_00[0x08];
    void* tex; // +0x08
    void* lut; // +0x10
    u8    pad_18[0x10];
};
static_assert(sizeof(ColorCorrEntry) == 0x28, "ColorCorrEntry size");

struct UtlMemBuf
{
    void* mem;   // +0x00
    s64   alloc; // +0x08
    s64   grow;  // +0x10
};

struct InputStackDtor
{
    void*     vtbl;     // +0x00
    UtlMemBuf buf;      // +0x08
    s32       count;    // +0x20
    u32       pad_24;
    void*     dbgItems; // +0x28
};

struct StdioHandle
{
    void* vtbl;  // +0x00
    void* fp;    // +0x08
    u8    writable; // +0x10
    u8    pad_11[7];
};
static_assert(sizeof(StdioHandle) == 0x18, "StdioHandle size");

struct StatBuf
{
    u8  pad_00[0x14];
    s32 size; // +0x14
    u8  pad_18[0x28];
};

struct ModeCfg
{
    u8  pad_00[0x6c];
    s32 flag; // +0x6c
};
} // namespace

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern IMemAlloc* g_pMemAlloc;         // 0x14d40b538
extern void*      g_vtbl_141355f30;    // 0x141355f30
extern void*      g_vtbl_141324a78;    // 0x141324a78
extern void*      g_vtbl_141356a88;    // 0x141356a88
extern ModeCfg*   g_pModeCfg;          // 0x1418773e8
extern TexSlot**  g_pTexSlots;         // 0x167200588
extern const s16  g_texBaseIdx;        // 0x141322f68
extern const u16  g_texSlotOffset;     // 0x141322df8

IMemAlloc* __cdecl CreateGlobalMemAlloc(void);                         // 0x140462930
void __fastcall sub_14037f580(void* fsSys, void* hFS);                 // 0x14037f580
void __cdecl    sub_14117fcf0(void* ptr, size_t size);                 // 0x14117fcf0
void __fastcall sub_14037bc50(void* p);                                // 0x14037bc50
void __fastcall sub_14119ffd0(void* dst, s32 val, size_t size);        // 0x14119ffd0
void* __fastcall sub_14038e8e0(const char* path, const char* mode, s64* outSize); // 0x14038e8e0
void* __cdecl    sub_1411b2a54(const char* path, const char* mode);    // 0x1411b2a54
const char* __cdecl sub_14119e744(const char* s, s32 ch);              // 0x14119e744
s32  __cdecl    sub_1411ba30c(const char* path, StatBuf* out);         // 0x1411ba30c
}

static FORCEINLINE IMemAlloc* MemAlloc()
{
    IMemAlloc* a = g_pMemAlloc;
    if (!a)
    {
        a = CreateGlobalMemAlloc();
        g_pMemAlloc = a;
    }
    return a;
}

static FORCEINLINE void FreeAligned(void* p)
{
    if (p && (reinterpret_cast<uintptr_t>(p) & 0xf) == 0)
        MemAlloc()->Free(p);
}

static FORCEINLINE void PurgeUtlMem(UtlMemBuf* m)
{
    if (m->grow >= 0)
    {
        if (m->mem)
        {
            MemAlloc()->Free(m->mem);
            m->mem = nullptr;
        }
        m->alloc = 0;
    }
}


struct AlignedPtr
{
    void* ptr;
    u64   pad;
    ~AlignedPtr()
    {
        if (ptr && (reinterpret_cast<uintptr_t>(ptr) & 0xf) == 0)
            MemAlloc()->Free(ptr);
    }
};

struct Chunk37bfDtor
{
    AlignedPtr p00;
    AlignedPtr p10;
    AlignedPtr p20;
    AlignedPtr p30;
    SubChunk37* p40;
};

struct Chunk368bDtor
{
    u8         pad_00[0x48];
    AlignedPtr p48;
    AlignedPtr p58;
    AlignedPtr p68;
};




// @decomp va=0x14039e390 symbol=InputStackDtor_ag status=cleaned name=sub_14039e390 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InputStackDtor_ag(InputStackDtor* self)
{
    self->count = 0;
    PurgeUtlMem(&self->buf);
    self->dbgItems = self->buf.mem;
    PurgeUtlMem(&self->buf);
    self->vtbl = &g_vtbl_141324a78;
}


// @decomp va=0x14037a640 symbol=MemAlloc_AllocAlign4_ag status=cleaned name=sub_14037a640 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* MemAlloc_AllocAlign4_ag(size_t size, size_t* outSize)
{
    size_t req = (size + 3) & ~size_t(3);
    if (req == 0)
        req = 4;
    else if (req > 0x400000000ull)
        return nullptr;

    void* p = MemAlloc()->Alloc(req);
    size_t actual;
    if (p)
        actual = MemAlloc()->GetSize(p);
    else
        actual = 0;
    if (outSize)
        *outSize = actual;
    if (p && actual >= req)
        return p;
    return nullptr;
}
} // namespace ag_u3

// --- Merged from filesystem_ops_14.cpp ---
namespace ag_u4 {
// Source Engine filesystem, material subrect, zip, and buffer helpers.

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

namespace
{
struct KeyValues
{
    u8    flags[4]; // +0x00
    u32   pad_04;
    void* p08;      // +0x08
    void* p10;      // +0x10
    void* p18;      // +0x18
    u8    pad_20[0x08];
    s32   d28;      // +0x28
    u32   pad_2c;
    void* p30;      // +0x30
    void* p38;      // +0x38
    void* p40;      // +0x40
};

struct IKVAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* p); // +0x10
};

struct Sub40Obj
{
    void* p40; // +0x40
    void* p48; // +0x48
    ~Sub40Obj();
};

struct MatSubRect
{
    void*      vtbl;      // +0x00
    void*      owner;     // +0x08
    u8         pad_10[0x28];
    u32        flags;     // +0x38
    u32        pad_3c;
    Sub40Obj   sub40;     // +0x40
    u8         pad_50[0x10];
    KeyValues* kv;        // +0x60
};
static_assert(sizeof(MatSubRect) == 0x68, "MatSubRect size");

struct RefCountObj
{
    virtual void DeleteThis(s32 flags) = 0;
    virtual bool OnZeroRef() = 0;
    volatile long refs; // +0x08
};

struct PackRef : public RefCountObj
{
    u8    cs[0x28];    // +0x10
    u8    pad_38[0x30];
    u8    bClose;      // +0x68
    u8    pad_69[0x0b];
    s32   openCount;   // +0x74
    void* hFS;         // +0x78
};
static_assert(offsetof(PackRef, cs) == 0x10, "PackRef::cs");
static_assert(offsetof(PackRef, bClose) == 0x68, "PackRef::bClose");
static_assert(offsetof(PackRef, openCount) == 0x74, "PackRef::openCount");
static_assert(offsetof(PackRef, hFS) == 0x78, "PackRef::hFS");

struct SearchPath
{
    u8       pad_00[0x20];
    PackRef* pack; // +0x20
    u8       pad_28[0x08];
};
static_assert(sizeof(SearchPath) == 0x30, "SearchPath size");

struct BaseFS
{
    u8          pad_00[0x50];
    u8          cs[0x28];      // +0x50
    u8          pad_78[0x08];
    SearchPath* paths;         // +0x80
    u8          pad_88[0x10];
    s32         pathCount;     // +0x98
    u8          pad_9c[0x9c];
    s32         lockCount;     // +0x138
};

struct ZipEntry
{
    u8  pad_00[0x10];
    u16 nameId; // +0x10
    u16 pad_12;
    u32 size;   // +0x14
    u8  pad_18[0x28];
};
static_assert(sizeof(ZipEntry) == 0x40, "ZipEntry size");

struct ZipObj
{
    u8        pad_00[0x18];
    u8        tree[8];   // +0x18
    ZipEntry* entries;   // +0x20
    u8        pad_28[0x10];
    s32       root;      // +0x38
};

struct CUtlBuffer
{
    u8* data;    // +0x00
    s64 alloc;   // +0x08
    s64 grow;    // +0x10
    u8  pad_18[0x08];
    s64 put;     // +0x20
    u8  err;     // +0x28
    u8  flags;   // +0x29
    u8  pad_2a[0x0e];
    s64 offset;  // +0x38
};

struct FreeNode
{
    FreeNode* next;
};
} // namespace

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern u8*           g_pFileSysBase;       // 0x14d40b390
extern void*         g_KVSystem;           // 0x141f105c0
extern void*         g_vtbl_141359130;     // 0x141359130
extern FreeNode*     g_subRectFreeList;    // 0x14187ad20
extern s32           g_subRectAllocCount;  // 0x14187ad0c
extern void*         g_pZipSymTable;       // 0x14d40e7d0

s32  __cdecl    sub_14047cbe0(char* dst, size_t n, const char* fmt, ...);                    // 0x14047cbe0
bool __fastcall KeyValues__LoadFromFile(KeyValues* kv, void* fs, const char* file, const char* pathId, void* pfn); // 0x140473670
bool __fastcall sub_1403afc50(void* a1, const char* a2, KeyValues** outKV, KeyValues* kv, const char* pathId, void* extra); // 0x1403afc50
void __fastcall sub_1403af780(KeyValues* dst, const char* a2);                               // 0x1403af780
void __fastcall sub_140473210(KeyValues* kv);                                                // 0x140473210
void __fastcall sub_140475360(KeyValues* dst, KeyValues* src);                               // 0x140475360
void __fastcall sub_1403dcf80(void* p, bool flag);                                           // 0x1403dcf80
void __cdecl    sub_1403df090(void);                                                         // 0x1403df090
void __fastcall shared_vfunc_1b3280(void* p, size_t size);                                   // 0x1401b3280
void __fastcall sub_14037f580(BaseFS* fs, void* hFS);                                        // 0x14037f580
s32* __fastcall sub_140392c90(void* tree, s32 i);                                            // 0x140392c90
s32  __fastcall sub_1403929e0(void* tree, s32 i);                                            // 0x1403929e0
void __cdecl    sub_14047fdc0(void);                                                         // 0x14047fdc0
const char* __fastcall sub_14033d690(void* tbl, u16* id);                                    // 0x14033d690
char* __cdecl   sub_1411bd6d0(char* dst, const char* src, size_t n);                         // 0x1411bd6d0
void __fastcall sub_140269550(CUtlBuffer* buf, s64 a2);                                      // 0x140269550
void __fastcall sub_1401c78e0(CUtlBuffer* buf, s64 need);                                    // 0x1401c78e0
void __fastcall sub_1401c7e70(CUtlBuffer* buf);                                              // 0x1401c7e70
void __fastcall sub_1401c8240(CUtlBuffer* buf, char ch);                                     // 0x1401c8240
}

static FORCEINLINE void PutCharCRLF(CUtlBuffer* buf, char ch)
{
    if ((buf->flags & 1) && buf->put != 0 && buf->data[buf->put - buf->offset - 1] == '\n')
        sub_1401c7e70(buf);
    sub_1401c8240(buf, ch);
}


inline Sub40Obj::~Sub40Obj()
{
    if (p48)
        sub_1403dcf80(this, true);
}

// @decomp va=0x1403b5930 symbol=CMaterialSubRect_vfunc_151 status=cleaned name=CMaterialSubRect::vfunc_151 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE MatSubRect* CMaterialSubRect_vfunc_151(MatSubRect* self, s32 flags)
{
    self->vtbl = &g_vtbl_141359130;
    typedef bool (__fastcall* BoolFn)(MatSubRect*);
    if (reinterpret_cast<BoolFn>((*reinterpret_cast<void***>(self))[0x458 / 8])(self))
        self->flags &= ~1u;
    if (reinterpret_cast<BoolFn>((*reinterpret_cast<void***>(self))[0x460 / 8])(self))
        self->flags &= ~2u;
    self->sub40.~Sub40Obj();
    if (self->owner)
    {
        typedef void (__fastcall* VoidFn)(void*);
        reinterpret_cast<VoidFn>((*reinterpret_cast<void***>(self->owner))[0x68 / 8])(self->owner);
        self->owner = nullptr;
    }
    KeyValues* kv = self->kv;
    if (kv)
    {
        sub_140473210(kv);
        reinterpret_cast<IKVAllocator*>(&g_KVSystem)->Free(kv);
        self->kv = nullptr;
    }
    sub_1403df090();
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            FreeNode* head = g_subRectFreeList;
            --g_subRectAllocCount;
            reinterpret_cast<FreeNode*>(self)->next = head;
            g_subRectFreeList = reinterpret_cast<FreeNode*>(self);
            return self;
        }
        shared_vfunc_1b3280(self, sizeof(MatSubRect));
    }
    return self;
}
} // namespace ag_u4

// --- Merged from filesystem_ops_15.cpp ---
namespace ag_u5 {
// Source Engine filesystem, color correction, zip, and string/buffer leaf helpers.

namespace
{
struct RGB24
{
    u8 r, g, b;
};

struct ColorCorrEntry
{
    s32   handle; // +0x00
    u8    pad_04[0x0c];
    RGB24* lut;   // +0x10
};

struct ColorCorrSys
{
    u8               pad_00[0x08];
    ColorCorrEntry** entries;  // +0x08
    u8               pad_10[0x10];
    s32              count;    // +0x20
    u32              pad_24;
    s32              active;   // +0x28
};

struct StrVec
{
    const char** items; // +0x00
    u8           pad_08[0x10];
    s32          count; // +0x18
};

struct LinkedNode
{
    u8  pad_00[0x210];
    u16 prev; // +0x210
    u16 next; // +0x212
    u8  pad_214[0x04];
};
static_assert(sizeof(LinkedNode) == 0x218, "LinkedNode size");

struct LinkedList
{
    LinkedNode* nodes;   // +0x00
    u16         cap;     // +0x08
    u8          pad_0a[0x0e];
    u16         head;    // +0x18
    u16         tail;    // +0x1a
    u16         pad_1c;
    u16         count;   // +0x1e
    u16         pad_20;
    u16         maxIdx;  // +0x22
};

struct MatGlue
{
    u8  pad_00[0x10];
    u64 key; // +0x10
};

struct MatHashEntry
{
    u16 slot; // +0x00
    u16 idx;  // +0x02
    u16 id;   // +0x04
};

struct Utf16Buf
{
    u16 chars[0x40]; // +0x00
    u32 count;       // +0x80
};

struct ZipObj
{
    u8   pad_00[0x0c];
    u32  align;     // +0x0c
    bool bBuffered; // +0x10
    bool bFlag11;   // +0x11
    u8   pad_12[0x8e];
    bool bUnaligned; // +0xa0
};

struct InputStack
{
    u8     pad_00[0x08];
    void** items; // +0x08
    u8     pad_10[0x10];
    s32    count; // +0x20
};
} // namespace

extern "C" {
extern u8 g_matKeyTable[];       // 0x16721dac0
extern MatHashEntry* g_matHash;  // 0x16723fb00
extern s32* g_matHashBuckets;    // 0x16723fb08
extern u32 g_matHashMask;        // 0x16723fb20
extern u8 g_matPool[];           // 0x1635c7990

s32 __cdecl sub_140393a80(const void* a, const void* b);
void __cdecl qsort_crt(void* base, size_t nmemb, size_t size, s32 (__cdecl* cmp)(const void*, const void*));
}







static FORCEINLINE bool StrEqN(const char* a, const char* b, s64 n)
{
    do
    {
        u8 ca = static_cast<u8>(*a);
        --n;
        if (ca != static_cast<u8>(*b))
            return false;
        if (ca == 0)
            break;
        ++b;
        ++a;
    } while (n > 0);
    return true;
}

static FORCEINLINE void* BaseQI(u8* self, const char* name)
{
    if (StrEqN(name, "VBaseFileSystem012", 19))
        return self ? (self + 8) : nullptr;
    return nullptr;
}

// @decomp va=0x14038dd20 symbol=CFileSystem_Stdio_vfunc_3 status=cleaned name=CFileSystem_Stdio::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CFileSystem_Stdio_vfunc_3(u8* self, const char* name)
{
    if (StrEqN(name, "VFileSystem017", 15))
        return self;
    return BaseQI(self, name);
}
} // namespace ag_u5

// --- Merged from filesystem_ops_16.cpp ---
namespace ag_u6 {
// Source Engine filesystem, material, and input system helpers.

extern "C" long _InterlockedCompareExchange(long volatile* Destination, long Exchange, long Comparand);
#pragma intrinsic(_InterlockedCompareExchange)

namespace
{
struct IMemStream
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual s64 Tell() = 0;                                                       // +0x20
    virtual void Slot5() = 0;
    virtual s64 Write(const void* buf, void* a3, s64 size) = 0;                   // +0x30
};

struct Sub38Obj
{
    void* p38; // +0x38
    void* p40; // +0x40
    ~Sub38Obj();
};

struct MaterialObj
{
    u8       pad_00[0x10];
    void*    p10;      // +0x10
    u8       pad_18[0x0e];
    u16      flags26;  // +0x26
    u8       pad_28[0x10];
    Sub38Obj sub38;    // +0x38
    u8       pad_48[0x08];
    u16      varCount; // +0x50
    u8       pad_52[0x0e];
    u8       slot60[0xc4]; // +0x60
    s32      reloadCount;  // +0x124
};
static_assert(offsetof(MaterialObj, flags26) == 0x26, "flags26");
static_assert(offsetof(MaterialObj, sub38) == 0x38, "sub38");
static_assert(offsetof(MaterialObj, varCount) == 0x50, "varCount");
static_assert(offsetof(MaterialObj, slot60) == 0x60, "slot60");
static_assert(offsetof(MaterialObj, reloadCount) == 0x124, "reloadCount");

struct VarSlot
{
    u16 nameId;
    u16 pad_02;
    u16 pad_04;
};
static_assert(sizeof(VarSlot) == 6, "VarSlot size");

struct InputSys
{
    u8    pad_00[0x10];
    void* hwnd;     // +0x10
    u8    pad_18[2];
    u8    curIdx;   // +0x1a
    u8    pad_1b[0x2d];
    u8    states[0x100]; // +0x48 (stride 0x90)
    u8    cs[0x28];      // +0x140 (note check below)
};

struct InputSysReal
{
    u8    pad_00[0x10];
    void* hwnd;     // +0x10
    u8    pad_18[2];
    u8    curIdx;   // +0x1a
    u8    pad_1b[0x2d];
    u8    states[0xf8]; // +0x48
    u8    cs[0x28];     // +0x140
    u8    pad_168[0xb74];
    s32   tick;     // +0xcdc
};
static_assert(offsetof(InputSysReal, cs) == 0x140, "cs");
static_assert(offsetof(InputSysReal, tick) == 0xcdc, "tick");

struct SpinLock
{
    volatile long state;
    u32           threadId;
};

struct SearchPathSym
{
    u16 pad_00;
    u16 id;
};

struct SearchPath
{
    u8             pad_00[0x08];
    SearchPathSym* sym;  // +0x08
    u8             pad_10[0x10];
    void*          pack; // +0x20
    u8             pad_28[0x08];
};
static_assert(sizeof(SearchPath) == 0x30, "SearchPath size");

struct BaseFS
{
    u8          pad_00[0x50];
    u8          cs[0x28];     // +0x50
    u8          pad_78[0x08];
    SearchPath* paths;        // +0x80
    u8          pad_88[0x10];
    s32         pathCount;    // +0x98
};

struct WinPoint
{
    s32 x, y;
};
} // namespace

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
__declspec(dllimport) u32  __stdcall GetCurrentThreadId(void);
__declspec(dllimport) s32  __stdcall ClientToScreen(void* hwnd, WinPoint* pt);
__declspec(dllimport) s32  __stdcall SetCursorPos(s32 x, s32 y);

extern void*    g_matCtx;        // 0x141985e20
extern SpinLock g_pathSymLock;   // 0x1635a3c70
extern u8       g_pathSymTbl[];  // 0x1635a3c10

void __fastcall sub_14037f7e0(void* self, void* a2, s64 pos, IMemStream* s, bool after); // 0x14037f7e0
void __cdecl    sub_1403df090(void);                                                      // 0x1403df090
void __fastcall sub_1403dcf80(void* p, bool flag);                                        // 0x1403dcf80
void __fastcall sub_1403abd20(MaterialObj* mat);                                          // 0x1403abd20
void __fastcall sub_1403abee0(MaterialObj* mat);                                          // 0x1403abee0
void __fastcall sub_1403ad7e0(MaterialObj* mat, void* a2, void* a3, void* a4);            // 0x1403ad7e0
u16  __cdecl    sub_1403db220(const char* name);                                          // 0x1403db220
const char* __fastcall CMaterial_vfunc_113(MaterialObj* mat, s32 idx);                    // 0x1403b0910
s32  __cdecl    sub_140466d30(const char* a, const char* b);                              // 0x140466d30
void __fastcall sub_14039f520(InputSysReal* self, s32 a2, s32 a3, s32 tick, s32 a5, s32 x, s32 y); // 0x14039f520
void __fastcall sub_1404630a0(SpinLock* lock);                                            // 0x1404630a0
void __fastcall sub_140480280(void* tbl, u16* outId, const char* name);                   // 0x140480280
}


inline Sub38Obj::~Sub38Obj()
{
    if (p40)
        sub_1403dcf80(this, true);
}

// @decomp va=0x1403add50 symbol=CMaterial_vfunc_135 status=cleaned name=CMaterial::vfunc_135 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_135(MaterialObj* self)
{
    sub_1403df090();
    if (static_cast<u8>(self->flags26 >> 2) & 1)
    {
        if (static_cast<u8>(self->flags26 >> 5) & 1)
        {
            typedef void (__fastcall* Fn)(void*, void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(&g_matCtx))[0x58 / 8])(&g_matCtx, self->slot60);
            self->flags26 &= ~0x20u;
        }
        self->flags26 &= ~0x04u;
        ++self->reloadCount;
    }

    if (static_cast<u8>(self->flags26 >> 4) & 1)
    {
        self->sub38.~Sub38Obj();
        sub_1403abd20(self);
        self->p10 = nullptr;
        sub_1403abee0(self);
        self->flags26 &= ~0x10u;
    }
}
} // namespace ag_u6

// --- Merged from filesystem_ops_17.cpp ---
namespace ag_u7 {
// Source Engine filesystem exact-matched helpers (Wave 4G).

namespace
{
struct FileStreamObj
{
    void** vtbl;
    void*  fp;
    void*  hFile;
};

struct ZipObj
{
    u8  pad_00[0x0c];
    u32 align;
    u8  b10;
    u8  b11;
    u8  pad_12[0x8e];
    u8  bA0;
};
} // namespace

extern "C" {
__declspec(dllimport) u32 __stdcall SetFilePointer(void* hFile, s32 lDistanceToMove, s32* lpDistanceToMoveHigh, u32 dwMoveMethod);
__declspec(dllimport) u32 __stdcall GetLastError(void);

s32 __cdecl sub_1411bd0e0(void* fp); // 0x1411bd0e0
}

// @decomp va=0x14038f410 symbol=CFileStream_Tell status=cleaned name=CFileStream::Tell subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 CFileStream_Tell(FileStreamObj* self)
{
    if (self->fp)
        return static_cast<s64>(sub_1411bd0e0(self->fp));
    union { s64 QuadPart; struct { u32 LowPart; s32 HighPart; }; } pos;
    pos.QuadPart = 0;
    pos.LowPart = SetFilePointer(self->hFile, 0, &pos.HighPart, 1);
    if (pos.LowPart == 0xffffffffu && GetLastError() != 0)
        pos.QuadPart = -1;
    return pos.QuadPart;
}

// @decomp va=0x1403926f0 symbol=CZip_vfunc_15 status=cleaned name=CZip::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip_vfunc_15(ZipObj* self, bool bEnable, u8 bFlag, u32 align)
{
    self->bA0 = 0;
    if (align == 0xffffffffu)
    {
        bEnable = false;
        self->bA0 = 1;
        align = 0;
    }
    self->b10 = bEnable ? 1 : 0;
    self->align = align;
    self->b11 = bFlag;
    if (!bEnable)
        self->align = 0;
    else if ((align & (align - 1)) != 0)
        self->align = 0;
}
} // namespace ag_u7

// --- Merged from filesystem_ops_18.cpp ---
namespace ag_u8 {
// Source Engine filesystem: dynamic buffer gap insertion helper.

namespace
{
struct Buf_bg
{
    u8* data;
    s64 cap;
    u8  pad10[8];
    s64 size;
};
} // namespace

extern "C" void __fastcall BufGrow_1401c8320(Buf_bg* buf, s64 needed);

// @decomp va=0x140397a90 symbol=BufInsertGap_140397A90 status=cleaned name=sub_140397a90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 BufInsertGap_140397A90(Buf_bg* self, s64 pos, s64 count)
{
    if (count == 0)
        return pos;
    s64 cur = self->size;
    s64 need = cur - self->cap + count;
    if (need > 0)
    {
        BufGrow_1401c8320(self, need);
        cur = self->size;
    }
    s64 newSize = cur + count;
    self->size = newSize;
    s64 moveCount = newSize - pos - count;
    if (moveCount > 0 && count > 0)
        memmove(self->data + pos + count, self->data + pos, static_cast<size_t>(moveCount));
    return pos;
}
} // namespace ag_u8

// --- Merged from filesystem_ops_19.cpp ---
namespace ag_u9 {
// Source Engine filesystem: in-place Huffman code-length calculation (Moffat-Katajainen).

// @decomp va=0x1403692e0 symbol=CalcHuffmanLengths_1403692E0 status=cleaned name=sub_1403692e0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CalcHuffmanLengths_1403692E0(s32* A, s32 n)
{
    if (n == 1)
    {
        A[0] = 0;
        return;
    }
    A[0] += A[1];
    s32 root = 0;
    s32 leaf = 2;
    for (s32 next = 1; next < n - 1; ++next)
    {
        if (leaf >= n || A[root] < A[leaf])
        {
            A[next] = A[root];
            A[root++] = next;
        }
        else
        {
            A[next] = A[leaf++];
        }
        if (leaf >= n || (root < next && A[root] < A[leaf]))
        {
            A[next] += A[root];
            A[root++] = next;
        }
        else
        {
            A[next] += A[leaf++];
        }
    }
    A[n - 2] = 0;
    for (s32 next = n - 3; next >= 0; --next)
        A[next] = A[A[next]] + 1;
    s32 avbl = 1;
    s32 used = 0;
    s32 dpth = 0;
    root = n - 2;
    s32 next = n - 1;
    while (avbl > 0)
    {
        while (root >= 0 && A[root] == dpth)
        {
            ++used;
            --root;
        }
        while (avbl > used)
        {
            A[next--] = dpth;
            --avbl;
        }
        avbl = 2 * used;
        ++dpth;
        used = 0;
    }
}

// @decomp va=0x14037b300 symbol=BuildCanonicalCodes_14037B300 status=cleaned name=sub_14037b300 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool BuildCanonicalCodes_14037B300(u32 count, const u8* lengths, u16* outCodes)
{
    u32 blCount[17] = {};
    for (u32 i = 0; i < count; ++i)
        ++blCount[lengths[i]];

    u32 nextCode[17];
    nextCode[0] = 0;
    nextCode[1] = 0;
    u32 code = 0;
    for (u32 bits = 2; bits <= 16; ++bits)
    {
        code = (code + blCount[bits - 1]) << 1;
        nextCode[bits] = code;
    }

    if (((blCount[16] + nextCode[16]) << 1) != 0x20000u)
    {
        u32 total = 0;
        for (u32 bits = 1; bits <= 16; ++bits)
        {
            total += blCount[bits];
            if (total > 1u)
                return false;
        }
    }

    for (u32 i = 0; i < count; ++i)
    {
        u32 l = lengths[i];
        outCodes[i] = static_cast<u16>(nextCode[l]++);
    }
    return true;
}
} // namespace ag_u9

// --- Merged from filesystem_ops_2.cpp ---
namespace ag_u10 {
// Source Engine: Material system flush command enqueueing and color correction
// texture restoration.

// =============================================================================
// 0x1403bc990: CMaterialSystem::vfunc_10 (122 B)
// =============================================================================
struct CmdBuf_3bc990
{
    u8 pad0[0x08];
    u8* base;   // +0x08
    u32 offset; // +0x10
};

struct RenderQueueApi_3bc990
{
    u8 pad0[0x18];
    CmdBuf_3bc990* (*Alloc)(void* execFn, s32 sz, s32 align); // +0x18
    u64 pad20;
    void (*Commit)(s32 sz);                                   // +0x28
};

extern RenderQueueApi_3bc990 g_renderQueue_3bc990; // 0x14c1df300 (Alloc @ +0x18, Commit @ +0x28)
extern "C" {
    void QCmd_Exec_26aa50();          // 0x14026aa50
    void QCmd_HandlerA_3e15f0();      // 0x1403e15f0
    void QCmd_HandlerB_3e9720();      // 0x1403e9720
    void RenderQueue_Flush_3df090();  // 0x1403df090
}

// Enqueues and flushes two sequential material system flush commands.
// @decomp va=0x1403bc990 symbol=CMaterialSystem_vfunc_10 status=cleaned name=CMaterialSystem::vfunc_10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_10()
{
    CmdBuf_3bc990* buf1 = g_renderQueue_3bc990.Alloc((void*)QCmd_Exec_26aa50, 8, 7);
    *(void**)(buf1->base + buf1->offset) = (void*)QCmd_HandlerA_3e15f0;
    g_renderQueue_3bc990.Commit(8);
    RenderQueue_Flush_3df090();

    CmdBuf_3bc990* buf2 = g_renderQueue_3bc990.Alloc((void*)QCmd_Exec_26aa50, 8, 7);
    *(void**)(buf2->base + buf2->offset) = (void*)QCmd_HandlerB_3e9720;
    g_renderQueue_3bc990.Commit(8);
    RenderQueue_Flush_3df090();
}

// =============================================================================
// 0x1403aa160: CColorCorrectionSystem::RestoreTextures (106 B)
// =============================================================================
struct ICCTex_3aa160
{
    struct Vtbl
    {
        void* pad0[0x88 / 8];
        void (*Upload)(ICCTex_3aa160*, s32 a, s32 b, s32 c); // +0x88
        void* pad1[(0x130 - 0x90) / 8];
        void (*Release)(ICCTex_3aa160*);                     // +0x130
    }* vtbl;
};

struct CCEntry_3aa160
{
    u64 pad0;
    ICCTex_3aa160* tex; // +0x08
};

struct CColorCorrectionSystem_3aa160
{
    u8 pad0[0x08];
    CCEntry_3aa160** entries; // +0x08
    u8 pad10[0x10];
    s32 count;                // +0x20
};

// Re-initializes and re-uploads every active color correction lookup texture.
// @decomp va=0x1403aa160 symbol=CColorCorrectionSystem_RestoreTextures status=cleaned name=CColorCorrectionSystem::RestoreTextures subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_RestoreTextures(CColorCorrectionSystem_3aa160* self)
{
    for (s32 i = 0; i < self->count; ++i)
    {
        CCEntry_3aa160* e = self->entries[i];
        e->tex->vtbl->Release(e->tex);
        e->tex->vtbl->Upload(e->tex, 0, 0, 0);
    }
}
} // namespace ag_u10

// --- Merged from filesystem_ops_20.cpp ---
namespace ag_u11 {
// Source Engine filesystem: CLocalize wide-string placeholder substitution.

extern "C" wchar_t* __fastcall WcsNCpy_1411bc214(wchar_t* dst, const wchar_t* src, size_t count);

// @decomp va=0x1403a6420 symbol=CLocalize_vfunc_16 status=cleaned name=CLocalize::vfunc_16 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CLocalize_vfunc_16(void* /*self*/, wchar_t* outBuf, size_t outBytes, const wchar_t* fmt, s64 argCount, const wchar_t** args)
{
    s64 outChars = static_cast<s64>(outBytes >> 1);
    s64 fmtLen = wcslen(fmt);
    while (*fmt != L'\0' && outChars > 0)
    {
        if (fmtLen >= 3 && fmt[0] == L'%' && fmt[1] == L's')
        {
            s64 idx = static_cast<s64>(fmt[2]) - L'1';
            if (idx < 0 || idx > 9)
            {
                *outBuf = L'\0';
                return false;
            }
            if (idx < argCount)
            {
                const wchar_t* rep = args[idx];
                s64 repLen = wcslen(rep);
                if (repLen > outChars)
                    repLen = outChars;
                WcsNCpy_1411bc214(outBuf, rep, static_cast<size_t>(repLen));
                outChars -= repLen;
                outBuf += repLen;
                fmt += 3;
                fmtLen -= 3;
                continue;
            }
        }
        *outBuf++ = *fmt++;
        --outChars;
        --fmtLen;
    }
    *outBuf = L'\0';
    return true;
}
} // namespace ag_u11

// --- Merged from filesystem_ops_21.cpp ---
namespace ag_u12 {
// Source Engine files_and_rpak: locked input row clear and CUtlVector<u16> grow-at-tail helpers.

namespace AgW4lFilesExact
{
struct UtlVec16
{
    u16* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nSize;
};

extern "C"
{
    void sub_1403a6e30(UtlVec16* vec, s32 count);
    void* MoveBytes_14119E100(void* dst, const void* src, size_t n);
    extern void (*g_pfnLock_1412969c0)(void* m);
    extern void (*g_pfnUnlock_1412969b0)(void* m);
}

struct ScopedMutex_3a0
{
    void* m;
    __forceinline ScopedMutex_3a0(void* p) : m(p) { g_pfnLock_1412969c0(m); }
    __forceinline ~ScopedMutex_3a0() { g_pfnUnlock_1412969b0(m); }
};
} // namespace AgW4lFilesExact

using namespace AgW4lFilesExact;

// @decomp va=0x1403a0350 symbol=InputRow_ClearRange_1403A0350 status=cleaned name=sub_1403a0350 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InputRow_ClearRange_1403A0350(u8* self, s32 start, s32 end)
{
    ScopedMutex_3a0 lock(self + 0x140);
    memset(reinterpret_cast<u32*>(self + 0x48) + static_cast<s64>(self[0x1A]) * 36 + start,
           0,
           static_cast<size_t>(end - start + 1) * sizeof(u32));
}

// @decomp va=0x1403a6af0 symbol=UtlVec16_GrowAtTail_1403A6AF0 status=cleaned name=sub_1403a6af0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 UtlVec16_GrowAtTail_1403A6AF0(UtlVec16* vec, s32 count)
{
    s32 oldSize = vec->m_nSize;
    if (count)
    {
        sub_1403a6e30(vec, count);
        s64 tail = vec->m_nSize - oldSize - count;
        if (tail > 0 && count > 0)
            MoveBytes_14119E100(vec->m_pMem + static_cast<s64>(oldSize + count), vec->m_pMem + oldSize, static_cast<size_t>(tail) * 2);
    }
    return oldSize;
}
} // namespace ag_u12

// --- Merged from filesystem_ops_22.cpp ---
namespace ag_u13 {
// Source Engine materialsystem: pointer vector removal vfuncs.

namespace AgW4lMatsysVec
{
struct PointerVector
{
    void** elements;
    size_t capacity;
    size_t growSize;
    int count;

    FORCEINLINE int Find(void* const& key) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (elements[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void Remove(int i)
    {
        ptrdiff_t move = count - i - 1;
        if (move > 0)
            memmove(&elements[i], &elements[i + 1], move * sizeof(void*));
        --count;
    }
};

struct CMatSys_Vecs
{
    u8 pad00[0x920];
    PointerVector vec920;
    PointerVector vec940;
};
} // namespace AgW4lMatsysVec

using namespace AgW4lMatsysVec;

// @decomp va=0x1403bdc40 symbol=CMaterialSystem_Remove920_1403BDC40 status=cleaned name=CMaterialSystem::vfunc_78 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_Remove920_1403BDC40(CMatSys_Vecs* self, void* key)
{
    int idx = self->vec920.Find(key);
    if (idx != -1)
        self->vec920.Remove(idx);
}

// @decomp va=0x1403bdcf0 symbol=CMaterialSystem_Remove940_1403BDCF0 status=cleaned name=CMaterialSystem::vfunc_80 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_Remove940_1403BDCF0(CMatSys_Vecs* self, void* key)
{
    int idx = self->vec940.Find(key);
    if (idx != -1)
        self->vec940.Remove(idx);
}
} // namespace ag_u13

// --- Merged from filesystem_ops_23.cpp ---
namespace ag_u14 {
// Source Engine filesystem: LF to CRLF line-ending expansion loop.

// @decomp va=0x140390af0 size=71 status=cleaned symbol=FS_ExpandCRLF_140390AF0 name=sub_140390af0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FS_ExpandCRLF_140390AF0(char* dst, const char* src, int, int count)
{
    const char* end = src + count;
    for (const char* p = src; p < end; ++p)
    {
        if (*p == '\n')
        {
            *dst++ = '\r';
            *dst++ = '\n';
        }
        else
        {
            *dst++ = *p;
        }
    }
}
} // namespace ag_u14

// --- Merged from filesystem_ops_3.cpp ---
namespace ag_u15 {
// Source Engine: Voice codec frame initializer.

struct VoiceCodecObj
{
    u8 pad00[0x810];
    void* frameCodec; // +0x810
    s32 frameBytes;   // +0x818
    s32 halfBytes;    // +0x81c
    s32 quality;      // +0x820
};

// @decomp va=0x140364180 symbol=VoiceCodec_Frame_Init status=cleaned name=VoiceCodec_Frame::Init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool VoiceCodec_Frame_Init(VoiceCodecObj* self, s32 sampleRate, s32 quality)
{
    void* codec = self->frameCodec;
    if (codec && ((bool (*)(void*, s32, s32, s32*, s32*))(*(void***)codec)[0x08 / 8])(
            codec, sampleRate, quality, &self->frameBytes, &self->quality))
    {
        self->halfBytes = self->frameBytes >> 1;
        return true;
    }
    if (self->frameCodec)
        ((void (*)(void*))(*(void***)self->frameCodec)[0x10 / 8])(self->frameCodec);
    self->frameCodec = nullptr;
    return false;
}
} // namespace ag_u15

// --- Merged from filesystem_ops_4.cpp ---
namespace ag_u16 {
// Source Engine: File active pointer check, IME edit session release,
// color correction weight reset, material system init, and IME store update.

extern "C" {
    void* Mem_FreeSized(void* ptr, u64 size);                      // 0x14117fcf0
    bool CMaterialSystem_ConnectInternal(void* self, void* cb);    // 0x1403bb880
    s32 CMaterialSystem_InitInternal(void* self);                  // 0x1403bbfd0
    void Ime_UpdateFromStore(void* self, void* store);             // 0x14039de50
}

extern u8* g_SysFlagObj_39e230;       // 0x141878d68
extern void* g_SysPtr_39e230;         // 0x14c199eb0
extern s32 g_MatSysInitMode;          // 0x14171a9b4
extern void* g_MatSysFactoryCb;       // 0x167174580
extern void* g_MatSysFactoryCtx;      // 0x167174578
extern void* MatSys_CreateInterface;  // 0x1403bbe00
extern u8 g_MatSysConnectCb;          // 0x1403bca30

struct ImeEditSessionObj
{
    u8 pad00[0x14];
    s32 refCount; // +0x14
};

struct ColorCorrectionEntry
{
    u8 pad00[0x1c];
    float weight; // +0x1c
    u8 disabled;  // +0x20
};

struct ColorCorrectionSys
{
    u64 pad00;
    ColorCorrectionEntry** entries; // +0x08
    u8 pad10[0x10];
    s32 count;                      // +0x20
};

// @decomp va=0x14039e230 symbol=File_GetPtrIfActive status=cleaned name=sub_14039e230 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* File_GetPtrIfActive()
{
    u8* obj = g_SysFlagObj_39e230;
    void* p = g_SysPtr_39e230;
    return (*(s32*)(obj + 0x6c) == 0) ? nullptr : p;
}

// @decomp va=0x14039bd20 symbol=ImeEditSession_Release status=cleaned name=ImeEditSession::Release subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 ImeEditSession_Release(ImeEditSessionObj* self)
{
    s32 rc = --self->refCount;
    if (rc <= 0)
        Mem_FreeSized(self, 0x18);
    return --self->refCount;
}

// @decomp va=0x1403aa000 symbol=CColorCorrectionSystem_ResetLookupWeights status=cleaned name=CColorCorrectionSystem::ResetLookupWeights subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_ResetLookupWeights(ColorCorrectionSys* self)
{
    for (s32 i = 0; i < self->count; ++i)
    {
        ColorCorrectionEntry* e = self->entries[i];
        if (e->disabled)
            e->weight = 0.0f;
        else
            e->weight = 1.0f;
    }
}

// @decomp va=0x1403bca70 symbol=CMaterialSystem_Init status=cleaned name=CMaterialSystem::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem_Init(u8* self, s32 mode, void* adapter, void* ctx, void* cb)
{
    g_MatSysInitMode = mode;
    g_MatSysFactoryCb = cb;
    g_MatSysFactoryCtx = ctx;
    if (!CMaterialSystem_ConnectInternal(self, &g_MatSysConnectCb))
        return nullptr;
    if (CMaterialSystem_InitInternal(self) != 1)
        return nullptr;
    *(void**)(self + 0x918) = adapter;
    return &MatSys_CreateInterface;
}

// @decomp va=0x14039dbb0 symbol=Ime_OnUpdateStore status=cleaned name=sub_14039dbb0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Ime_OnUpdateStore(u8* self, void* store)
{
    s32 dummy;
    if (((s32 (*)(void*, s32*))(*(void***)store)[0x48 / 8])(store, &dummy) < 0)
    {
        u8* buf = self + 0x2c8 + (u64)self[0x17e9] * 0x8b8;
        *(u64*)(buf + 0x00) = 0;
        *(u64*)(buf + 0x10) = 0;
        *(u64*)(buf + 0x08) = 0;
        return;
    }
    Ime_UpdateFromStore(self, store);
    u8 idx = self[0x17ec];
    if (idx < 0x20)
    {
        *(u32*)(self + 0x173c + (u64)idx * 4) = 0xd1;
        self[0x17ec]++;
    }
}
} // namespace ag_u16

// --- Merged from filesystem_ops_5.cpp ---
namespace ag_u17 {
// Source Engine: Color correction slot removal and current state query.

extern "C" {
    void ColorCorr_ReleaseSlot(void* slot);            // 0x1403aa690
    void ColorCorr_Refresh();                          // 0x1403aa780
    void ColorCorr_FillEntries(void* self, void* out); // 0x1403aa1d0
}

extern u8 g_ColorCorrMgr[];   // 0x14c199fc0
extern u8 g_ColorCorrSlots[]; // 0x14c19a048

struct ColorCorrEntry44
{
    u8 active;
    u8 pad01[0x2b];
};

struct ColorCorrTable
{
    u8 pad00[0x08];
    s32 handles[32];
};

struct ColorCorrStateOut
{
    s32 activeCount; // +0x00
    s32 field04;     // +0x04
    u8 entries[0x0c];// +0x08
    u8 flag14;       // +0x14
    u8 pad15[3];
    s32 field18;     // +0x18
    s32 field1c;     // +0x1c
    s32 field20;     // +0x20
    s32 field24;     // +0x24
    s32 field28;     // +0x28
};

struct ColorCorrSysState
{
    u64 pad00;
    u8** entries;    // +0x08
    u8 pad10[0x10];
    s32 count;       // +0x20
    u8 pad24[0x08];
    u8 enabled;      // +0x2c
    u8 pad2d[3];
    s32 field30;     // +0x30
    u8 flag34;       // +0x34
    u8 pad35[3];
    s32 field38;     // +0x38
    s32 field3c;     // +0x3c
    s32 field40;     // +0x40
    s32 field44;     // +0x44
    s32 field48;     // +0x48
};

// @decomp va=0x1403aaa40 symbol=ColorCorr_RemoveByHandle status=cleaned name=sub_1403aaa40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ColorCorr_RemoveByHandle(s32 handle)
{
    ColorCorrTable* tbl = (ColorCorrTable*)g_ColorCorrMgr;
    for (s64 i = 0; i != 32; ++i)
    {
        if (tbl->handles[i] == handle)
        {
            ColorCorrEntry44* base = (ColorCorrEntry44*)g_ColorCorrSlots;
            ColorCorrEntry44* entry = &base[i];
            if (entry)
            {
                entry->active = 0;
                ColorCorr_ReleaseSlot(entry);
                s64 idx = entry - base;
                tbl->handles[idx] = 0;
                ColorCorr_Refresh();
            }
            return;
        }
    }
}

// @decomp va=0x1403aa480 symbol=CColorCorrectionSystem_GetCurrent status=cleaned name=CColorCorrectionSystem::GetCurrentColorCorrection subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_GetCurrent(ColorCorrSysState* self, ColorCorrStateOut* out)
{
    s32 active = 0;
    if (self->enabled)
    {
        for (s32 i = 0; i < self->count && i < 3; ++i)
        {
            if (*(float*)(self->entries[i] + 0x1c) <= 0.0f)
                break;
            ++active;
        }
    }
    out->activeCount = active;
    ColorCorr_FillEntries(self, out->entries);
    out->field04 = self->field30;
    out->flag14 = self->flag34;
    out->field18 = self->field38;
    out->field1c = self->field3c;
    out->field20 = self->field40;
    out->field24 = self->field44;
    out->field28 = self->field48;
}
} // namespace ag_u17

// --- Merged from filesystem_ops_6.cpp ---
namespace ag_u18 {
// Source Engine: RPAK Adler-32 rolling checksum.

// @decomp va=0x140368c70 symbol=rpak_adler32 status=cleaned name=rpak_adler32 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 rpak_adler32(const u8* buf, size_t len, u32 adler)
{
    if (!buf)
        return 1;
    u32 s1 = adler & 0xFFFFu;
    u32 s2 = (adler >> 16) & 0xFFFFu;
    size_t k = len % 5552;
    while (len > 0)
    {
        u32 n = 0;
        for (; n + 7 < k; n += 8, buf += 8)
        {
            s1 += buf[0]; s2 += s1;
            s1 += buf[1]; s2 += s1;
            s1 += buf[2]; s2 += s1;
            s1 += buf[3]; s2 += s1;
            s1 += buf[4]; s2 += s1;
            s1 += buf[5]; s2 += s1;
            s1 += buf[6]; s2 += s1;
            s1 += buf[7]; s2 += s1;
        }
        for (; n < k; ++n, ++buf)
        {
            s1 += *buf;
            s2 += s1;
        }
        s1 %= 65521u;
        s2 %= 65521u;
        len -= k;
        k = 5552;
    }
    return (s2 << 16) + s1;
}
} // namespace ag_u18

// --- Merged from filesystem_ops_7.cpp ---
namespace ag_u19 {
// Source Engine: LZHAM Huffman code length generator and 1080p-relative display scaling.

struct HuffSymFreq
{
    u32 freq;   // +0x00
    u16 sym;    // +0x04
    u16 parent; // +0x06
}; // size 8

extern "C" HuffSymFreq* __fastcall LZHAM_SortSyms(u32 numSyms, HuffSymFreq* syms, HuffSymFreq* scratch); // 0x140368da0
extern "C" void __fastcall LZHAM_ComputeCodeLens(u32* lens, u32 numSyms);                                // 0x1403692e0

// @decomp va=0x140369420 symbol=lzham_generate_huffman_codes status=cleaned name=sub_140369420 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool lzham_generate_huffman_codes(
    HuffSymFreq* syms,
    u32 numSyms,
    const u16* freqs,
    u8* codeLens,
    u32* outMaxCodeLen,
    u32* outTotalFreq)
{
    if (numSyms > 1024)
        return false;

    u32 totalFreq = 0;
    u32 numUsed = 0;
    for (u32 i = 0; i < numSyms; ++i)
    {
        u32 f = freqs[i];
        if (!f)
        {
            codeLens[i] = 0;
        }
        else
        {
            totalFreq += f;
            syms[numUsed].sym = static_cast<u16>(i);
            syms[numUsed].parent = 0xffff;
            syms[numUsed].freq = f;
            ++numUsed;
        }
    }

    *outTotalFreq = totalFreq;
    if (numUsed == 1)
    {
        codeLens[syms[0].sym] = 1;
        return true;
    }

    HuffSymFreq* sorted = LZHAM_SortSyms(numUsed, syms, syms + 2049);
    u32 lens[1024];
    u32 maxLen = 0;
    for (u32 i = 0; i < numUsed; ++i)
        lens[i] = sorted[i].freq;

    if (numUsed)
    {
        LZHAM_ComputeCodeLens(lens, numUsed);

        for (u32 i = 0; i < numUsed; ++i)
        {
            u32 l = lens[i];
            maxLen = (l > maxLen) ? l : maxLen;
            codeLens[sorted[i].sym] = static_cast<u8>(l);
        }
    }

    *outMaxCodeLen = maxLen;
    return true;
}

extern void* g_pMatTexMgr;  // 0x14d40b358
extern void* g_pDisplayMgr; // 0x14d40b3b0
extern __m128 g_FourOnes;   // 0x141312bb0

struct TexObjVT
{
    void*(__fastcall* GetHandle)(void*);
};

struct TexMgrVT
{
    void* pad[12];
    void(__fastcall* GetSize)(void*, void*, s32*, s32*); // +0x60
};

struct DisplayMgrVT
{
    void* pad[54];
    void(__fastcall* GetResolution)(void*, s32*, s32*); // +0x1b0
};

// @decomp va=0x140937e40 symbol=CMatScale_ComputeFrom1080p status=cleaned name=sub_140937E40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatScale_ComputeFrom1080p(u8* out, void* texObj)
{
    void* texMgr = g_pMatTexMgr;
    TexMgrVT* mvt = *reinterpret_cast<TexMgrVT**>(texMgr);
    TexObjVT* tvt = *reinterpret_cast<TexObjVT**>(texObj);
    void* handle = tvt->GetHandle(texObj);
    s32 w, h;
    mvt->GetSize(texMgr, handle, &w, &h);
    if (w <= 0 || h <= 0)
        return;

    s32 dispW, dispH;
    DisplayMgrVT* dvt = *reinterpret_cast<DisplayMgrVT**>(g_pDisplayMgr);
    dvt->GetResolution(g_pDisplayMgr, &dispW, &dispH);

    f32 scale = 1080.0f / static_cast<f32>(dispH);
    f32 sx = static_cast<f32>(w) * scale;
    f32 sy = static_cast<f32>(h) * scale;
    __m128 v = _mm_unpacklo_ps(_mm_set_ss(sx), _mm_set_ss(sy));
    v = _mm_movelh_ps(v, v);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 0x08), _mm_castps_si128(v));
    __m128 inv = _mm_div_ps(g_FourOnes, v);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 0x10), _mm_castps_si128(inv));
}
} // namespace ag_u19
