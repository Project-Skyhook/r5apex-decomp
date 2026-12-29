// Source Engine filesystem, color correction, zip, and string/buffer leaf helpers.
#include "tier0/platform.h"
#include <cstring>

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




