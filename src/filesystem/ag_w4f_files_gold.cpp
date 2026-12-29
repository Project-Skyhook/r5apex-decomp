// Source Engine filesystem, material subrect, zip, and buffer helpers.
#include "tier0/platform.h"
#include <intrin.h>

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




