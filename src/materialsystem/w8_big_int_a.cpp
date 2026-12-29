#include "tier0/platform.h"
#include <algorithm>

namespace W8BigIntA
{

// --- 0x1404180c0 ---
struct HandleNode
{
    u8 pad00[0x12];
    u16 val12;          // +0x12
    u8 pad14[0x06];
    u16 next1A;         // +0x1A
    u8 pad1C[0x04];
};
static_assert(sizeof(HandleNode) == 0x20, "HandleNode size");

struct HandleMeta
{
    s32 mask : 27;
    s32 shift : 5;
};

struct HandleTable
{
    HandleNode** pages; // +0x00
    u32 pad08;          // +0x08
    HandleMeta meta;    // +0x0C
    u16 head;           // +0x10
    u8 pad12[0x16];     // total 0x28

    FORCEINLINE HandleNode* Get(u32 h) const
    {
        return &pages[h >> meta.shift][h & meta.mask];
    }
};
static_assert(sizeof(HandleTable) == 0x28, "HandleTable size");

extern "C" HandleTable g_HandleTables_163f15200[6];

// --- 0x140443280 ---
struct SortItem
{
    u8 pad00[0x10];
    int key10;          // +0x10
    u32 key14;          // +0x14
};

struct SortCtx
{
    u8 pad00[0x0C];
    int base0C;         // +0x0C
    u8 pad10[0x85E];
    u16 wrap86E;        // +0x86E
};

struct SortPred
{
    const SortCtx* ctx;
    bool operator()(const SortItem* a, const SortItem* b) const
    {
        int ka = a->key10;
        int kb = b->key10;
        if (ka != kb)
        {
            int da = ka - ctx->base0C;
            if (da < 0)
                da += ctx->wrap86E;
            int db = kb - ctx->base0C;
            if (db < 0)
                db += ctx->wrap86E;
            return static_cast<u32>(da) < static_cast<u32>(db);
        }
        return a->key14 < b->key14;
    }
};

// --- 0x140416c50 ---
extern "C" u16 g_HashT0_14130a980[16];
extern "C" u16 g_HashT1_14130a9a0[16];
extern "C" u16 g_HashT2_14130a9c0[16];
extern "C" u16 g_HashT3_14130a9e0[16];
extern "C" u8 g_HashSlots_163f103d0[1024];
extern "C" u64 g_HashKeys_163f0f3d0[256];

static FORCEINLINE u64 HashStep16(u64 h)
{
    return g_HashT0_14130a980[(h >> 12) & 0xF] ^
           g_HashT1_14130a9a0[(h >> 8) & 0xF] ^
           g_HashT2_14130a9c0[(h >> 4) & 0xF] ^
           g_HashT3_14130a9e0[h & 0xF];
}

// --- 0x14042a080 ---
struct BlockCipherCtx
{
    u32 pad00;
    int rounds04;       // +0x04
    const u32* keys08;  // +0x08
};

extern "C" u32 g_SBox_167210bc0[4][1024];

static FORCEINLINE u32 CipherRound(u32 x, u32 k0, u32 k1, u32 mask)
{
    u32 a = (((x >> 16) & 0x3FFu) | (((x >> 14) | (x << 18)) & 0xFFC00u));
    u32 b = ((x & 0x3FFu) | ((x & 0x3FF00u) << 2));
    u32 ra = k0 ^ a;
    u32 rb = k1 ^ b;
    u32 d = (a ^ b) & mask;
    ra ^= d;
    rb ^= d;
    return g_SBox_167210bc0[0][ra >> 10] |
           g_SBox_167210bc0[1][ra & 0x3FFu] |
           g_SBox_167210bc0[2][rb >> 10] |
           g_SBox_167210bc0[3][rb & 0x3FFu];
}

} // namespace W8BigIntA
using namespace W8BigIntA;

// Open-addressed 1024-slot hash lookup mapping a 64-bit key to an index in g_HashKeys (or 0xFF if absent).
// @decomp va=0x140416c50 symbol=HashLookup64_140416c50 status=cleaned name=HashLookup64 subsys=rendering
extern "C" DECOMP_NOINLINE u8 HashLookup64_140416c50(u64 key, u64* outSlot)
{
    u64 h = HashStep16((key >> 48) ^ 0x9FCAu);
    h = HashStep16(h ^ static_cast<u16>(key >> 32));
    h = HashStep16(h ^ static_cast<u16>(key >> 16));
    h ^= static_cast<u16>(key);
    u64 slot = (h ^ (h >> 8)) & 0x3FFu;
    u8 idx = g_HashSlots_163f103d0[slot];
    while (idx != 0xFF)
    {
        if (g_HashKeys_163f0f3d0[idx] == key)
            return idx;
        slot = (slot + 1) & 0x3FFu;
        idx = g_HashSlots_163f103d0[slot];
    }
    if (outSlot)
        *outSlot = slot;
    return 0xFF;
}

