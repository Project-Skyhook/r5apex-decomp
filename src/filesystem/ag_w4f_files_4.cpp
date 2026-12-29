// Source Engine filesystem, allocator, and resource destructor helpers.
#include "tier0/platform.h"
#include <intrin.h>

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


