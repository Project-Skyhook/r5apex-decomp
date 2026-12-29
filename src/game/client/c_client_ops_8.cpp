// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdarg.h>
#include <string.h>

// --- Merged from c_client_ops_71.cpp ---
namespace ag_u0 {
// Exact client_entities matches (wave 6I): switch lookup, formatting helper,
// focus item copy, player dispatch forwarder, and RUI topology allocator.

struct Vec3_w6ie { f32 x, y, z; };

struct CopyBlk_936_w6ie
{
    u8 data[0xD8];
};

struct RuiTopo_720_w6ie
{
    u32 handle;
    u16 refCount;
    u8 b6;
    u8 b7;
    s32 d8;
    Vec3_w6ie org;
    Vec3_w6ie axisX;
    Vec3_w6ie axisY;
    u8 pad30[0x70];
};

namespace
{
extern "C" {
    s32 (*g_pfnGetKeyCode_77f)(s32);

    void* sub_1401b5a00();
    int sub_1411abf48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);
    extern char g_buf_5c3_w6ie[0x400];

    extern u8* g_pState_936_w6ie;
    void sub_14078e990(u8 a, u64 b);
    extern void* g_pUI_936_w6ie;

    bool sub_1408df6f0(void* player, void* a, void* b, void* c, void* e);
    void sub_1408ddb70(const char* fmt, ...);

    extern u32 g_topoCap_720_w6ie;
    extern u32 g_topoFreeHead_720_w6ie;
    extern u32 g_topoFreeTail_720_w6ie;
    extern u32 g_topoStride_720_w6ie;
    extern u8* g_topoFreeList_720_w6ie;
    extern u32 g_topoAllocCount_720_w6ie;
    extern RuiTopo_720_w6ie g_topos_720_w6ie[];
    extern u8 g_topoFlags_720_w6ie[];
}

static __forceinline int VsnPrintf_w6ie(char* buf, size_t maxLen, const char* fmt, va_list ap)
{
    u64* opts = static_cast<u64*>(sub_1401b5a00());
    int n = sub_1411abf48(*opts | 1, buf, maxLen, fmt, nullptr, ap);
    return (n < 0) ? -1 : n;
}
} // namespace

// @decomp va=0x14077f710 size=352 status=cleaned symbol=IsValidKeyCode_77f710
extern "C" DECOMP_NOINLINE bool IsValidKeyCode_77f710()
{
    switch (g_pfnGetKeyCode_77f(0x10))
    {
    case 6: case 8: case 14: case 21: case 25: case 35:
    case 59: case 61: case 68: case 70: case 75: case 77:
    case 84: case 88: case 94: case 98: case 108: case 109:
    case 110: case 118: case 140: case 141: case 143: case 145:
    case 147: case 152: case 158: case 163: case 176: case 177:
    case 191: case 193: case 200: case 212: case 214: case 217:
    case 221: case 223: case 235: case 242: case 253:
    case 0x10d: case 0x10e: case 0x10f:
    case 0x4ca2: case 0x974941:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x1405c3720 size=124 status=cleaned symbol=FormatMsg_5c3720
extern "C" DECOMP_NOINLINE const char* FormatMsg_5c3720(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int n = VsnPrintf_w6ie(g_buf_5c3_w6ie, sizeof(g_buf_5c3_w6ie), fmt, args);
    va_end(args);
    if (static_cast<u32>(n) > 0x3FFu)
        g_buf_5c3_w6ie[0x3FF] = '\0';
    return g_buf_5c3_w6ie;
}

// @decomp va=0x1409362a0 size=270 status=cleaned symbol=SetFocusItem_9362a0
extern "C" DECOMP_NOINLINE void SetFocusItem_9362a0(u8* self, const CopyBlk_936_w6ie* item)
{
    u8* dst = self + 0x360;
    if (*dst != 0 && *reinterpret_cast<u64*>(self + 0x400) == *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(item) + 0xA0))
        return;
    *reinterpret_cast<CopyBlk_936_w6ie*>(dst) = *item;
    *reinterpret_cast<u32*>(self + 0x358) = 0;
    self[0x35C] = (*reinterpret_cast<u32*>(g_pState_936_w6ie + 0x6C) != 0);
    memset(self + 0x438, 0, 0x360);
    if (self[0x35D] != 0)
        sub_14078e990(self[0x3CC], *reinterpret_cast<u64*>(self + 0x400));
    using Fn = void (*)(void*, const char*);
    reinterpret_cast<Fn>((*reinterpret_cast<void***>(g_pUI_936_w6ie))[0x338 / 8])(g_pUI_936_w6ie, "UI_Menu_Focus");
}

// @decomp va=0x1408df680 size=105 status=cleaned symbol=CallOnPlayer_8df680
extern "C" DECOMP_NOINLINE bool CallOnPlayer_8df680(void* ent, void* a, void* b, void* c, void* e)
{
    if (ent)
    {
        using Fn = void* (*)(void*);
        void* player = reinterpret_cast<Fn>((*reinterpret_cast<void***>(ent))[0x550 / 8])(ent);
        if (player)
            return sub_1408df6f0(player, a, b, c, e);
    }
    sub_1408ddb70("No player given");
    return false;
}

// @decomp va=0x140720b40 size=363 status=cleaned symbol=AllocRuiTopo_720b40
extern "C" DECOMP_NOINLINE RuiTopo_720_w6ie* AllocRuiTopo_720b40(const Vec3_w6ie* org, const Vec3_w6ie* axisX, const Vec3_w6ie* axisY)
{
    u32 cap = g_topoCap_720_w6ie;
    unsigned long bitIdx;
    u32 bits;
    if (_BitScanReverse(&bitIdx, cap - 1))
        bits = bitIdx + 1;
    else
        bits = 0;
    u32 mask = (1u << (bits + 1)) - 1;
    u32 head = g_topoFreeHead_720_w6ie;
    if (head != cap)
    {
        u32 raw = *reinterpret_cast<u32*>(g_topoFreeList_720_w6ie + static_cast<u32>(head * g_topoStride_720_w6ie));
        u32 handle = (raw & ~mask) | head;
        u32 next = raw & mask;
        g_topoFreeHead_720_w6ie = next;
        if (next == cap)
            g_topoFreeTail_720_w6ie = cap;
        ++g_topoAllocCount_720_w6ie;
        if (handle != static_cast<u32>(-1))
        {
            u32 idx = handle & 0xFFu;
            RuiTopo_720_w6ie* topo = &g_topos_720_w6ie[idx];
            topo->handle = handle;
            topo->b6 = 0;
            topo->refCount = 1;
            topo->org = *org;
            topo->axisX = *axisX;
            topo->axisY = *axisY;
            topo->d8 = -1;
            topo->b7 = 0;
            u64* bitsA = reinterpret_cast<u64*>(g_topoFlags_720_w6ie + 0x2EC40);
            u64* bitsB = reinterpret_cast<u64*>(g_topoFlags_720_w6ie + 0x2EC20);
            bitsA[idx >> 6] |= (1ULL << (idx & 63));
            bitsB[idx >> 6] |= (1ULL << (idx & 63));
            return topo;
        }
    }
    sub_1408ddb70("Couldn't allocate a client RUI topology; %u already exist.", 0x100);
    return nullptr;
}
} // namespace ag_u0

// --- Merged from c_client_ops_72.cpp ---
namespace ag_u1 {
// Exact-matched client-only entity flag helper (wave 6J).

namespace AgW6jClientOnly
{
struct CState617
{
    u8 pad00[0x6C];
    s32 m_n6C;
};

struct CEnt617
{
    struct Vtbl
    {
        void* pad00[0x328 / 8];
        void (*Fn328)(CEnt617*);
        void* pad330[(0x550 - 0x330) / 8];
        void (*Fn550)(CEnt617*);
    }* vtbl;
    u8 pad08[0x3E4];
    u32 m_fFlags;
    u8 pad3F0[0x130];
    u8 m_bClientOnly;
};

extern "C"
{
    void Warning_1408DDB70(const char* fmt, ...);
    extern CState617* g_State_142302C88;
}

static FORCEINLINE bool IsClientOnly_617(CEnt617* self)
{
    if (!self)
    {
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return self->m_bClientOnly != 0;
}
} // namespace AgW6jClientOnly

using namespace AgW6jClientOnly;

// @decomp va=0x140617cd0 symbol=SetClientOnlyFlag_617CD0 status=cleaned name=sub_140617cd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientOnlyFlag_617CD0(CEnt617* self)
{
    if (!IsClientOnly_617(self))
    {
        Warning_1408DDB70("You can only change client only entities on the client.\n");
        return;
    }
    if ((self->m_fFlags & 0x20u) == 0 || g_State_142302C88->m_n6C == 0)
    {
        self->m_fFlags |= 0x20u;
        self->vtbl->Fn550(self);
        self->vtbl->Fn328(self);
    }
}
} // namespace ag_u1
