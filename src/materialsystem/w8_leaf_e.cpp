#include "tier0/platform.h"
#include <intrin.h>

namespace W8LeafE
{

// --- 0x140400c70 ---
struct SlotBlock
{
    u32 vals[8];            // +0x00..+0x1C
    u32 flags20;            // +0x20
    u8 flags24;             // +0x24
    u8 pad25;
    u16 bits26;             // +0x26
};

// --- 0x140436280 ---
extern "C" char g_PathBuf_16a184820[];

// --- 0x1403ccd10 ---
struct RTEntry
{
    u8 pad00[0x4E];
    u16 bits4E;             // +0x4E
    u8 pad50[0x08];
};
static_assert(sizeof(RTEntry) == 0x58, "RTEntry size");

struct TexHandles
{
    int count;              // +0x00
    u8 pad04[0x0C];
    u16* handles;           // +0x10
    u8 pad18[0x08];
    void* extra20;          // +0x20
};

extern "C" s16 g_RTIndexBias_141322f68;
extern "C" RTEntry** g_RTTable_167200588;

// --- 0x14041b460 ---
extern "C" u64 g_MaskTable_1413626d0[];

// --- 0x1403ddbd0 ---
struct DescEntry
{
    u8 pad00[0x02];
    u16 offset;             // +0x02
    u8 kind;                // +0x04
    u8 pad05;
};
static_assert(sizeof(DescEntry) == 0x06, "DescEntry size");

struct MatrixHolder
{
    DescEntry* descs;       // +0x00
    u8* bases[1];           // +0x08
};

struct Mat4x4
{
    float m[4][4];
};

extern "C" Mat4x4 g_TmpMats_1699ef290[];

// --- 0x1403d5890 ---
struct TextureCtor
{
    void* vtbl;             // +0x00
    u16 handle08;           // +0x08
    u8 pad0A[0x0A];
    u64 q14;                // +0x14
    long lock1C;            // +0x1C
    long lock20;            // +0x20
    u32 d24;                // +0x24
    u32 d28;                // +0x28
    u16 w2C;                // +0x2C
    u16 pad2E;
    u32 d30;                // +0x30
    u32 d34;                // +0x34
    u32 d38;                // +0x38
    u16 w3C;                // +0x3C
    u64 q3E;                // +0x3E
    u8 pad46[0x02];
    u64 q48;                // +0x48
    u64 q50;                // +0x50
    u64 q58;                // +0x58
    u64 q60;                // +0x60
    u64 q68;                // +0x68
    u64 q70;                // +0x70
    u64 q78;                // +0x78
    u64 q80;                // +0x80
    u32 d88;                // +0x88
};

extern "C" void g_TexVtbl_14135c9a0();

} // namespace W8LeafE
using namespace W8LeafE;

// Maps a typed DXGI_FORMAT enum value to its typeless base format ID (or 0 if unsupported).
// @decomp va=0x140410cb0 symbol=MapFormatBase_140410cb0 status=cleaned name=MapFormatToTypelessBase subsys=rendering
extern "C" DECOMP_NOINLINE int MapFormatBase_140410cb0(int fmt)
{
    if (static_cast<u32>(fmt - 1) <= 3u) return 1;
    if (static_cast<u32>(fmt - 9) <= 5u) return 9;
    if (static_cast<u32>(fmt - 0x0F) <= 3u) return 0x0F;
    if (static_cast<u32>(fmt - 0x17) <= 2u) return 0x17;
    if (fmt == 0x1A) return fmt;
    if (static_cast<u32>(fmt - 0x1B) <= 5u) return 0x1B;
    if (static_cast<u32>(fmt - 0x21) <= 5u) return 0x21;
    if (static_cast<u32>(fmt - 0x27) <= 4u) return 0x27;
    if (fmt == 0x2D) return 0x2C;
    if (static_cast<u32>(fmt - 0x30) <= 4u) return 0x30;
    if (static_cast<u32>(fmt - 0x35) <= 6u) return 0x35;
    if (fmt == 0x37) return 0x35;
    if (static_cast<u32>(fmt - 0x3C) <= 4u) return 0x3C;
    if (fmt == 0x41) return fmt;
    if (static_cast<u32>(fmt - 0x46) <= 0x0Eu) return fmt;
    if (static_cast<u32>(fmt - 0x5E) <= 5u) return fmt;
    return 0;
}

