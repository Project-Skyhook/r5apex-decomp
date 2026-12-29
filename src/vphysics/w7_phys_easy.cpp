#include "tier0/platform.h"

namespace PhysEasyHelpersImpl
{

extern void* g_Cl0; extern void* g_Cl1; extern void* g_Cl2; extern void* g_Cl3; extern void* g_Cl4;
extern void* g_Cl5; extern void* g_Cl6; extern void* g_Cl7; extern void* g_Cl8; extern void* g_Cl9;

struct ImageFmtInfo
{
    u8 pad0[8];
    u8 blockSizeBytes;  // 0x08
    u8 pad9[6];
    u8 flags;           // 0x0F (bit 0 = compressed)
}; // 0x10 bytes

extern ImageFmtInfo g_ImageFmtTable[];

struct CVTFTexture
{
    u8 pad0[0x10];
    int width;          // 0x10
    int height;         // 0x14
    int depth;          // 0x18
    int format;         // 0x1C
    u8 pad20[0x80];
    u64* resList;       // 0xA0
    u8 padA8[0x10];
    int resCount;       // 0xB8
};

struct ClipRect
{
    int prevX; // 0x00
    int prevY; // 0x04
    int pad08; // 0x08
    int pad0C; // 0x0C
    int x0;    // 0x10
    int y0;    // 0x14
    int x1;    // 0x18
    int y1;    // 0x1C
}; // 0x20 bytes

struct MatSurf
{
    u8 pad0[0x18];
    int curOrgX;    // 0x18
    int curOrgY;    // 0x1C
    u8 pad20[0x28];
    int height;     // 0x48
    u8 pad4C[0xA4];
    ClipRect* clip; // 0xF0
    u8 padF8[0x10];
    int clipCount;  // 0x108
};

extern int g_Scissor[4];

struct Hasher
{
    int len;
    u32 mod;
};

extern u32 g_CrcTbl[256];

struct PackedTok
{
    u16 kind;   // 0x00
    u16 type;   // 0x02
    u16 index;  // 0x04
    u16 pad;    // 0x06
};

struct PackedHdr
{
    u16 pad0;
    u16 pad2;
    u16 count;  // 0x04
};

struct PackedTypeInfo
{
    void* defaultVal;   // 0x00
    u8* table;          // 0x08
    u64 pad10;          // 0x10
}; // 0x18 bytes

extern PackedTypeInfo g_PackedTypes[];

struct CVPhysicsPackedParser
{
    void* vtbl;
    PackedHdr* hdr;     // 0x08
    PackedTok* toks;    // 0x10
    u16* strOffs;       // 0x18
    const char* strBuf; // 0x20
    int cursor;         // 0x28
    int curTok;         // 0x2C
};

struct BlockPair
{
    u8 lo;
    u8 hi;
};

// @decomp va=0x1405a0c40 symbol=GetBlockPixel status=cleaned name=VTF::GetBlockPixel subsys=physics
extern "C" BlockPair GetBlockPixel(u8* buf, int fmt, int stride, int x, int y)
{
    int blkBytes = (fmt == 0x0D || fmt == 0x23) ? 8 : 16;
    u8* block = buf + ((y >> 2) * (stride >> 2) + (x >> 2)) * blkBytes;
    int idx = (x & 3) + (y & 3) * 4;
    int shift2 = idx * 2;
    BlockPair out;
    if (fmt == 0x0D)
    {
        out.lo = 0;
        out.hi = (*reinterpret_cast<u32*>(block + 4) >> shift2) & 3;
        return out;
    }
    out.hi = (*reinterpret_cast<u32*>(block + 0x0C) >> shift2) & 3;
    int shift3 = idx * 3;
    out.lo = static_cast<u8>((*reinterpret_cast<s64*>(block + 2) >> shift3) & 7);
    return out;
}

struct AnimDesc
{
    u8 pad0[0x98];
    u8 flags98;     // 0x98
    u8 pad99[0x347];
    int count;      // 0x3E0
    u8 pad3E4[0x1E5C];
    u8* base;       // 0x2240
};

struct AnimGlobals
{
    int offset;     // 0x142387f6c
    int pad;
    int stride;     // 0x142387f74
};

extern AnimGlobals g_AnimGlob;

// @decomp va=0x1405a9fb0 symbol=Anim_GetPtr status=cleaned name=AnimDesc::GetLanePtr subsys=physics
extern "C" u8** Anim_GetPtr(AnimDesc* self, u8** out)
{
    int lane = (self->count <= 0) ? 2 : ((self->flags98 >> 1) & 1);
    *out = nullptr;
    int off = g_AnimGlob.offset;
    if (off < 0)
    {
        u8* base = self->base;
        u32 rel = *reinterpret_cast<u32*>(base + (static_cast<u32>(off) & 0x7FFFFFFFu) + 4);
        *out = base + rel + static_cast<u32>(lane * g_AnimGlob.stride);
    }
    else
    {
        *out = self->base + static_cast<u32>(off) + static_cast<u32>(lane * g_AnimGlob.stride);
    }
    return out;
}

struct HashEntry32
{
    u64 key;
    u64 pad8;
    struct { u8 pad[0x10]; u64 val; }* ptr;
    u64 pad18;
};

struct HashTableBase
{
    u8 pad[0x1000];
    HashEntry32 entries[0x40000];
};

extern HashTableBase g_PhysHash;

struct HashOwner
{
    u8 pad[0xD70];
    u64 key;
};

struct FreeStack
{
    int idx;
    int pad;
    void* buf;
};

struct ConVarStub
{
    u8 pad[0x58];
    const char* val;
};

extern int g_ConVarFlags;
extern ConVarStub* g_pConVar;
extern const char g_szFlagStr[];
extern const char g_szEmpty[];
extern void (*g_fnSetStr)(char*, const char*);

} // namespace PhysEasyHelpersImpl
