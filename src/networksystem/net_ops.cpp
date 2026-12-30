// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdarg.h>
#include <cstring>
#include <windows.h>
#include <cstdlib>
#include <xmmintrin.h>
#include <emmintrin.h>

// --- Merged from net_ops.cpp ---
namespace ag_u0 {
// Source Engine: Network system tick synchronization, connection setup, and user identity updates.

// ---- Shared ConVar / engine wrapper layouts ----
struct NetConVarInner
{
    u8 pad00[0x58];
    const char* strVal; // +0x58
    u8 pad60[0x08];
    float fVal;         // +0x68
    s32 iVal;           // +0x6c
};

struct NetConVarWrap
{
    u8 pad00[0x38];
    s32 flags;             // +0x38
    u8 pad3c[0x0c];
    NetConVarInner* inner; // +0x48
};

// ---- 0x1402d9b40: Net_FlushPendingTicks ----
struct NetTickClient
{
    u8 pad00[0xb0];
    float lastTime;       // +0xb0
    u8 history[0x90];     // +0xb4
    s32 tickInt;          // +0x144
    u8 pad148[0x18];
    u8 isDemo;            // +0x160
    u8 pad161[0x1a3];
    float curTickTime;    // +0x304
    float prevTickTime;   // +0x308
    u8 pad30c[0x189ac];
    u8 useTickInt;        // +0x18cb8
    u8 pad18cb9[3];
    s32 pendingTicks;     // +0x18cbc
    u8 pad18cc0[8];
    float interpAmount;   // +0x18cc8
};

struct NetClockVtbl
{
    u8 pad00[0x128];
    bool (*IsPaused)(void*);
};

struct NetClockObj
{
    NetClockVtbl* vtbl;
};

extern u8 g_netTickCritSec[];     // 0x16073ad28
extern float g_netTickInterval;   // 0x141740d60
extern float g_netClientTime;     // 0x141809db0
extern u8 g_netInterpEnabled;     // 0x14b37d969
extern NetClockObj g_netClockObj; // 0x141741310
extern float g_netInterpOut;      // 0x141809dd0

extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs); // __imp_EnterCriticalSection
    __declspec(dllimport) void LeaveCriticalSection(void* cs); // __imp_LeaveCriticalSection
    void Net_AdvanceHistory(void* h, s32 n);                   // 0x14020d030
}

// @decomp va=0x1402d9b40 symbol=Net_FlushPendingTicks status=cleaned name=sub_1402d9b40 subsys=network
extern "C" DECOMP_NOINLINE void Net_FlushPendingTicks(NetTickClient* self)
{
    EnterCriticalSection(g_netTickCritSec);
    s32 ticks = self->pendingTicks;
    self->pendingTicks = 0;
    LeaveCriticalSection(g_netTickCritSec);
    if (ticks <= 0)
        return;

    Net_AdvanceHistory(self->history, ticks);
    self->prevTickTime = self->curTickTime;
    self->curTickTime = (float)ticks * g_netTickInterval;
    if (self->useTickInt)
        g_netClientTime = (float)self->tickInt * g_netTickInterval;
    else
        g_netClientTime = self->lastTime;

    if (!self->isDemo && g_netInterpEnabled && !g_netClockObj.vtbl->IsPaused(&g_netClockObj))
        g_netInterpOut = self->interpAmount;
    else
        g_netInterpOut = 0.0f;
}

// ---- 0x140333300: Net_StartConnect ----
struct NetEngineVtbl
{
    u8 pad00[0x78];
    void (*SetFloat)(void*, float);
    void (*Cmd)(void*, s32);
};

struct NetEngineObj
{
    NetEngineVtbl* vtbl;
};

struct NetConnFlags
{
    u8 active;  // +0x00 (0x1418512e6)
    u8 busy;    // +0x01 (0x1418512e7)
    u8 pad02[2];
    u8 flag2ea; // +0x04 (0x1418512ea)
};

extern NetConnFlags g_connFlags; // 0x1418512e6
extern NetConVarWrap g_cvConnA;  // 0x14173e0d0
extern NetConVarWrap g_cvConnB;  // 0x141840550
extern u8 g_connBuf[];           // 0x1418510e8
extern s32 g_connField1f8;       // 0x1418511f8
extern s32 g_connState;          // 0x1418600c8
extern u64 g_connToken64;        // 0x1418510f0
extern float g_connTime;         // 0x14185125c
extern u8 g_connMode;            // 0x1418510ec
extern char g_connHost[0x40];    // 0x1418600cc
extern char g_connPass[0x40];    // 0x14186010c
extern s32 g_connCounterA;       // 0x14185fefc
extern s32 g_connCounterB;       // 0x14185ff00
extern NetEngineObj* g_pConnEng; // 0x14173e758

extern "C" {
    void* Net_Memset(void* dst, s32 val, size_t len);        // 0x14119ffd0
    u64 Net_Strtoull(const char* s, char** end, s32 base);   // 0x1411adddc
    char* Net_Strncpy(char* dst, const char* src, size_t n); // 0x1411bd6d0
}

// @decomp va=0x140333300 symbol=Net_StartConnect status=cleaned name=sub_140333300 subsys=network
extern "C" DECOMP_NOINLINE void Net_StartConnect(const char* host)
{
    if (g_connFlags.active && g_connFlags.busy)
        return;

    const char* pass;
    if (g_cvConnA.flags & 0x1000)
        pass = "FCVAR_NEVER_AS_STRING";
    else
        pass = g_cvConnA.inner->strVal ? g_cvConnA.inner->strVal : "";

    Net_Memset(g_connBuf, 0, 0xf3d0);
    g_connField1f8 = 0;
    g_connState = 3;

    const char* tokenStr;
    if (g_cvConnB.flags & 0x1000)
        tokenStr = "FCVAR_NEVER_AS_STRING";
    else
        tokenStr = g_cvConnB.inner->strVal ? g_cvConnB.inner->strVal : "";

    g_connToken64 = Net_Strtoull(tokenStr, nullptr, 0);
    g_connTime = 0.0f;
    g_connMode = 2;
    Net_Strncpy(g_connHost, host, 0x40);
    g_connHost[0x3f] = '\0';
    Net_Strncpy(g_connPass, pass, 0x40);
    g_connPass[0x3f] = '\0';
    g_connCounterA++;
    g_connCounterB++;
    *(s32*)g_connBuf = 0;
    g_connFlags.active = 1;
    g_connFlags.busy = 1;
    g_connFlags.flag2ea = 0;
    g_pConnEng->vtbl->Cmd(g_pConnEng, 0);
}

// ---- 0x14034d450: Net_SyncUserIdentity ----
struct NetUserEngVtbl
{
    u8 pad00[0x70];
    void (*SetString)(void*, const char*);
};

struct NetUserEngObj
{
    NetUserEngVtbl* vtbl;
};

struct NetResetObjVtbl
{
    u8 pad00[0x18];
    void (*SetString)(void*, const char*);
};

struct NetResetObj
{
    u8 pad00[0x40];
    NetResetObjVtbl* vtbl; // +0x40
    u8 pad48[0x08];
    const char* defVal;    // +0x50
};

extern NetConVarWrap g_cvUserIdA;     // 0x141840550
extern NetConVarWrap g_cvUserIdB;     // 0x1418404b0
extern char g_userIdBuf[0x24];        // 0x16710a748
extern char g_userTagBuf[0x18];       // 0x14c18f028
extern NetUserEngObj* g_pUserIdEng;   // 0x1418708e8
extern s32 g_userIdDirtyFlag;         // 0x141845e68
extern NetResetObj* g_pUserResetObj;  // 0x141735468
extern NetConVarInner* g_cvCooldown;  // 0x14173f668
extern float g_userRetryTime;         // 0x141716e58

extern "C" {
    s32 Net_Snprintf(char* dst, size_t sz, const char* fmt, ...); // 0x14047cbe0
    void Net_DisconnectAndClear();                                // 0x140334430
}

// @decomp va=0x14034d450 symbol=Net_SyncUserIdentity status=cleaned name=sub_14034d450 subsys=network
extern "C" DECOMP_NOINLINE void Net_SyncUserIdentity()
{
    const char* idStr;
    if (g_cvUserIdA.flags & 0x1000)
        idStr = "FCVAR_NEVER_AS_STRING";
    else
        idStr = g_cvUserIdA.inner->strVal ? g_cvUserIdA.inner->strVal : "";

    char buf[0x24];
    Net_Snprintf(buf, 0x24, idStr);

    if (strcmp(buf, g_userIdBuf) == 0)
        return;

    Net_Strncpy(g_userIdBuf, buf, 0x24);
    g_userIdBuf[0x23] = '\0';

    const char* tagStr;
    if (g_cvUserIdB.flags & 0x1000)
        tagStr = "FCVAR_NEVER_AS_STRING";
    else
        tagStr = g_cvUserIdB.inner->strVal ? g_cvUserIdB.inner->strVal : "";

    Net_Strncpy(g_userTagBuf, tagStr, 0x18);
    g_userTagBuf[0x17] = '\0';
    g_userIdDirtyFlag = 0;
    g_pUserIdEng->vtbl->SetString(g_pUserIdEng, "");
    g_pUserResetObj->vtbl->SetString(&g_pUserResetObj->vtbl, g_pUserResetObj->defVal);
    g_userRetryTime = -g_cvCooldown->fVal;
    if (strcmp(g_userIdBuf, "0") == 0)
        Net_DisconnectAndClear();
}
} // namespace ag_u0

// --- Merged from net_ops_10.cpp ---
namespace ag_u1 {
// Network server identity match helper.


typedef unsigned short u16;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" {
    extern s32 g_strMatchFlag_34ed30_w2fb3n;
    extern u16 g_strMatchPort_34ed30_w2fb3n;
    extern char g_strMatchName_34ed30_w2fb3n[];
}

// @decomp va=0x14034ed30 size=94 status=cleaned symbol=sub_14034ed30
extern "C" DECOMP_NOINLINE bool sub_14034ed30(const char* name, u16 port, const char* extra) {
    if (g_strMatchFlag_34ed30_w2fb3n >= 1 &&
        g_strMatchPort_34ed30_w2fb3n == port &&
        strcmp(g_strMatchName_34ed30_w2fb3n, name) == 0 &&
        strcmp(g_strMatchName_34ed30_w2fb3n + 0x82, extra) == 0) {
        return true;
    }
    return false;
}
} // namespace ag_u1

// --- Merged from net_ops_11.cpp ---
namespace ag_u2 {
// Network CAutoLock slot release helper.
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

struct Container
{
    byte data[0x48];
};
struct Slot
{
    u16 left, right, parent, color;
    byte data[0x94 - 8];
    int references;
    Container* container;
};
static_assert(sizeof(Slot) == 0xa0, "Network slot layout");
struct NetTable
{
    void* less;
    Slot* slots;
    byte reserved[16];
    u16 root, count, freeHead;
};

extern "C" {
    extern u8 g_sentinel_1634f4390[];                             // 0x1634f4390
    extern NetTable g_tblA_1418744b0;                             // 0x1418744b0
    extern NetTable g_tblB_1418744e0;                             // 0x1418744e0
    extern u8 g_csA_1634f42d8[];                                  // 0x1634f42d8
    extern u8 g_csB_1634f4300[];                                  // 0x1634f4300

    u16 __fastcall sub_14033f5e0(NetTable* tbl, void* key);       // 0x14033f5e0
}

struct CAutoLock {
    CRITICAL_SECTION* m_cs;
    __forceinline CAutoLock(void* cs) : m_cs(static_cast<CRITICAL_SECTION*>(cs)) { EnterCriticalSection(m_cs); }
    __forceinline ~CAutoLock() { LeaveCriticalSection(m_cs); }
};

extern "C" {

// @decomp va=0x14033f180 size=146 status=cleaned symbol=sub_14033f180
void __fastcall sub_14033f180(s32 kind, u8* item) {
    if (!item || item == g_sentinel_1634f4390)
        return;
    NetTable* tbl = (kind == 1) ? &g_tblA_1418744b0 : &g_tblB_1418744e0;
    void* cs = (kind == 1) ? g_csA_1634f42d8 : g_csB_1634f4300;
    CAutoLock lock(cs);
    u16 idx = sub_14033f5e0(tbl, item + 0x38);
    --tbl->slots[idx].references;
}

} // extern "C"

extern "C" Slot* RBTree16_Links160_Net(NetTable*, u16);
extern "C" void NetTableContainer_Destroy(Container*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void UnlinkModelTreeNode_14033F820(NetTable*, u16);

FORCEINLINE u16 First(NetTable* tree, u16 index)
{
    while (RBTree16_Links160_Net(tree, index)->left != 0xffff)
        index = RBTree16_Links160_Net(tree, index)->left;
    return index;
}

FORCEINLINE u16 Next(NetTable* tree, u16 index)
{
    if (RBTree16_Links160_Net(tree, index)->right != 0xffff)
        return First(tree, RBTree16_Links160_Net(tree, index)->right);

    u16 parent = RBTree16_Links160_Net(tree, index)->parent;
    while (RBTree16_Links160_Net(tree, RBTree16_Links160_Net(tree, index)->parent)->right == index)
    {
        index = parent;
        if (parent == 0xffff)
            break;
        parent = RBTree16_Links160_Net(tree, parent)->parent;
    }
    return parent;
}

// @decomp va=0x14033f220 symbol=PurgeUnusedNetSlots_14033F220 status=cleaned name=PurgeUnusedNetSlots subsys=network
extern "C" DECOMP_NOINLINE void PurgeUnusedNetSlots_14033F220(int kind)
{
    NetTable* tree = kind == 1 ? &g_tblA_1418744b0 : &g_tblB_1418744e0;
    void* lock = kind == 1 ? g_csA_1634f42d8 : g_csB_1634f4300;
    CAutoLock guard(lock);
    int next = First(tree, tree->root);
    while (next != 0xffff)
    {
        u16 index = static_cast<u16>(next);
        next = Next(tree, index);
        Slot& slot = tree->slots[index];
        if (!slot.references)
        {
            Container* container = slot.container;
            if (container)
            {
                NetTableContainer_Destroy(container);
                Delete_14117FCF0(container, sizeof(Container));
            }
            if (index != 0xffff)
            {
                UnlinkModelTreeNode_14033F820(tree, index);
                tree->slots[index].left = index;
                tree->slots[index].right = tree->freeHead;
                --tree->count;
                tree->freeHead = index;
            }
        }
    }
}
} // namespace ag_u2

// --- Merged from net_ops_12.cpp ---
namespace ag_u3 {
// Network subsystem studio lock constructor.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef int s32;

struct StudioLockVec {
    u64 m_mem;
    u64 m_alloc;
    u64 m_grow;
    s32 m_size;
    u8 pad1c[4];

    __forceinline StudioLockVec() : m_mem(0), m_alloc(0), m_grow(0), m_size(0) {}
};
static_assert(sizeof(StudioLockVec) == 0x20, "StudioLockVec size");

struct StudioLockList {
    s32 m_count;
    u8 pad04[4];

    __forceinline StudioLockList() { m_count = 0; }
};
static_assert(sizeof(StudioLockList) == 0x08, "StudioLockList size");

struct StudioLockTail {
    u64 m_q00;
    u64 m_q08;
    u64 m_q10;
    u16 m_w18;

    __forceinline StudioLockTail() : m_q00(0), m_q08(0), m_q10(0) {}
};

struct StudioLockObj {
    u8 pad00[0x18];
    StudioLockVec m_vec;      // 0x18
    StudioLockList m_list;    // 0x38
    void* m_head;             // 0x40
    u8 pad48[0x800];
    u64 m_q848;               // 0x848
    u8 pad850[0x20];
    StudioLockTail m_tail;    // 0x870

    __forceinline StudioLockObj(s32 a);
};
static_assert(offsetof(StudioLockObj, m_list) == 0x38, "m_list offset");
static_assert(offsetof(StudioLockObj, m_head) == 0x40, "m_head offset");
static_assert(offsetof(StudioLockObj, m_q848) == 0x848, "m_q848 offset");
static_assert(offsetof(StudioLockObj, m_tail) == 0x870, "m_tail offset");

extern "C" void __fastcall sub_14033d8b0(StudioLockObj* self, s32 a, s32 b, s32 c); // 0x14033d8b0

__forceinline StudioLockObj::StudioLockObj(s32 a) : m_head(&m_list) {
    m_q848 = 0;
    m_tail.m_w18 = 0xffffu;
    sub_14033d8b0(this, a, 0, 0);
}

extern "C" {

// @decomp va=0x14033d840 size=99 status=cleaned symbol=sub_14033d840
StudioLockObj* __fastcall sub_14033d840(StudioLockObj* self, s32 a) {
    return new (self) StudioLockObj(a);
}

} // extern "C"
} // namespace ag_u3

// --- Merged from net_ops_13.cpp ---
namespace ag_u4 {
// Network CVEngineServer client field accessor twin.

namespace AgW2iNetTwins
{
struct ServerClient
{
    u8 pad00[0x358];
    s32 m_nField358;            // +0x358
    u8 pad35c[0x4a4c0 - 0x35c];
};
static_assert(sizeof(ServerClient) == 0x4a4c0, "ServerClient size");

extern "C" extern ServerClient g_ServerClients_16073b200[0x80]; // +0x358 = 0x16073b558

static FORCEINLINE ServerClient* GetClientByEdict(s16 edict)
{
    if (static_cast<u16>(edict - 1) >= 128)
        return nullptr;
    return &g_ServerClients_16073b200[edict - 1];
}
} // namespace AgW2iNetTwins

using namespace AgW2iNetTwins;

extern "C" {

// @decomp va=0x1403155d0 size=46 status=cleaned symbol=CVEngineServer_GetClientField_1403155D0
DECOMP_NOINLINE s32 CVEngineServer_GetClientField_1403155D0(void* /*self*/, s16 edict)
{
    return GetClientByEdict(edict)->m_nField358;
}

} // extern "C"
} // namespace ag_u4

// --- Merged from net_ops_14.cpp ---
namespace ag_u5 {
// Network scrollbar wheel forwarding helper.

namespace AgW2iNetWheel
{
struct ScrollBarVtbl
{
    u8 pad00[0x138];
    bool (*IsVisible)(void* self);
    u8 pad140[0x638];
    void (*SetValue)(void* self, s32 val);
    s32 (*GetValue)(void* self);
};

struct ScrollBar
{
    ScrollBarVtbl* vtbl;
};

struct PanelWithScroll
{
    void** vtbl;
    u8 pad08[0x2a0];
    ScrollBar* m_pScrollBar; // +0x2a8
};
} // namespace AgW2iNetWheel

using namespace AgW2iNetWheel;

extern "C" {

// @decomp va=0x1402c3910 size=82 status=cleaned symbol=Panel_OnMouseWheeled_1402C3910
DECOMP_NOINLINE void Panel_OnMouseWheeled_1402C3910(PanelWithScroll* self, s32 delta)
{
    if (self->m_pScrollBar->vtbl->IsVisible(self->m_pScrollBar))
    {
        s32 cur = self->m_pScrollBar->vtbl->GetValue(self->m_pScrollBar);
        s32 next = cur - delta;
        self->m_pScrollBar->vtbl->SetValue(self->m_pScrollBar, next);
    }
}

} // extern "C"
} // namespace ag_u5

// --- Merged from net_ops_15.cpp ---
namespace ag_u6 {
// Network SIMD sine/cosine polynomial approximation.

// @decomp va=0x1403184d0 symbol=SinCos_1403184D0 status=cleaned name=SinCos_1403184D0 subsys=network
extern "C" DECOMP_NOINLINE void SinCos_1403184D0(float x, float* outSin, float* outCos)
{
    __m128 v = _mm_set1_ps(x);
    __m128 angle = _mm_add_ps(v, _mm_set_ss(1.5707963705062866f));
    __m128i q = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 qf = _mm_cvtepi32_ps(q);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), q);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), q);
    __m128 sel = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), qf));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), qf));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), qf));
    __m128 sq = _mm_mul_ps(angle, angle);

    __m128 c = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), sq);
    c = _mm_add_ps(c, _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, sq), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, sq), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, sq), _mm_set1_ps(1.0f));
    c = _mm_andnot_ps(sel, c);

    __m128 s = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), sq);
    s = _mm_add_ps(s, _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, sq), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(sq, angle)), angle);
    s = _mm_and_ps(s, sel);

    __m128 val = _mm_xor_ps(_mm_or_ps(c, s), _mm_castsi128_ps(sign));
    *outSin = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(val), 0x55)));
    *outCos = _mm_cvtss_f32(val);
}
} // namespace ag_u6

// --- Merged from net_ops_16.cpp ---
namespace ag_u7 {
// Network system exact MD5 buffer hash and temporary message formatter helpers.

namespace AgW2jNetTwins
{
struct MD5Context
{
    u32 buf[4];
    u32 bits[2];
    u8 in[64];
};
static_assert(sizeof(MD5Context) == 0x58, "MD5Context size");

struct BufferSlice
{
    const void* data;
    u8 pad08[0x10];
    u32 len;
};

extern "C"
{
    void MD5_Update_14046E940(void* ctx, const void* buf, u32 len);
    void MD5_Transform_14046E150(u32 state[4], const u8 block[64]);

    extern u8 g_DisableLog_162C61208;
    u64* PrintfOptions_1401B5A00();
    int Vsnprintf_1411ABF48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);
}
} // namespace AgW2jNetTwins

using namespace AgW2jNetTwins;

// @decomp va=0x14035c800 size=246 status=cleaned symbol=MD5_HashSlice_14035C800
extern "C" DECOMP_NOINLINE void MD5_HashSlice_14035C800(const BufferSlice* slice, u64* outHash)
{
    MD5Context ctx;
    ctx.buf[0] = 0x67452301u;
    ctx.buf[1] = 0xefcdab89u;
    ctx.buf[2] = 0x98badcfeu;
    ctx.buf[3] = 0x10325476u;
    ctx.bits[0] = 0;
    ctx.bits[1] = 0;

    MD5_Update_14046E940(&ctx, slice->data, slice->len);

    u32 count = (ctx.bits[0] >> 3) & 0x3f;
    u8* p = ctx.in + count;
    *p++ = 0x80;
    count = 63 - count;
    if (count < 8)
    {
        memset(p, 0, count);
        MD5_Transform_14046E150(ctx.buf, ctx.in);
        memset(ctx.in, 0, 56);
    }
    else
    {
        memset(p, 0, count - 8);
    }
    *reinterpret_cast<u32*>(ctx.in + 56) = ctx.bits[0];
    *reinterpret_cast<u32*>(ctx.in + 60) = ctx.bits[1];
    MD5_Transform_14046E150(ctx.buf, ctx.in);

    u64 digest = *reinterpret_cast<u64*>(ctx.buf);
    *outHash = (digest & 0x0FFFFFFFFFFFFFFFULL) | 0xA000000000000000ULL;
}

// @decomp va=0x140314900 size=114 status=cleaned symbol=FormatTempMsg_140314900
extern "C" DECOMP_NOINLINE void FormatTempMsg_140314900(void*, void*, const char* format, ...)
{
    if (!g_DisableLog_162C61208)
    {
        const char* message = format;
        va_list args;
        va_start(args, format);
        char buffer[4096];
        const auto savedArgs = args;
        const u64 options = *PrintfOptions_1401B5A00() | 1;
        Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
        va_end(args);
    }
}
} // namespace ag_u7

// --- Merged from net_ops_17.cpp ---
namespace ag_u8 {
// Network subsystem client address lookup and slot helper.

namespace AgW2KNetTwins
{
#pragma pack(push, 4)
struct NetAdr
{
    s32 type;
    u64 ip[2];
    u16 port;
    u8 pad;
    u8 scope;

    FORCEINLINE bool Equals(const NetAdr& other) const
    {
        if (other.type != type || scope != other.scope)
            return false;
        if (type == 1)
            return true;
        return type == 2 && port == other.port && !std::memcmp(ip, other.ip, 16);
    }
};
#pragma pack(pop)

struct NetChan
{
    u8 pad00[0x1ab0];
    NetAdr remote;
};

struct ClientSlot
{
    u8 pad00[0x3a0];
    NetChan* chan;
    u8 pad3a8[8];
    s32 state;
    u8 pad3b4[0x1ec];
    u8 isFake;
    u8 pad5a1[0x4a4c0 - 0x5a1];
};
static_assert(sizeof(ClientSlot) == 0x4a4c0, "ClientSlot size");

struct NetServer
{
    u8 pad00[0x3bc];
    s32 maxClients;
    u8 pad3c0[0x40];
    ClientSlot slots[1];
};

// @decomp va=0x140310c20 size=163 status=cleaned symbol=NetServer_FindClientByAdr_140310C20 subsys=network
extern "C" DECOMP_NOINLINE ClientSlot* NetServer_FindClientByAdr_140310C20(NetServer* self, const NetAdr* adr)
{
    for (s32 i = 0; i < self->maxClients; ++i)
    {
        ClientSlot* slot = &self->slots[i];
        if (!slot->isFake && slot->state >= 2 && adr->Equals(slot->chan->remote))
            return slot;
    }
    return nullptr;
}

struct NetSlotObj
{
    u8 pad00[0x0c];
    u16 m_wC;
    u8 pad0E[0x32];
    s32 m_n40;
    s32 m_n44;
};

extern "C" s32 (__stdcall *__imp_NetCall_14C119A88)(s32, u32, void*, s32, u16);

// @decomp va=0x1402f3970 size=51 status=cleaned symbol=NetSlot_CallHelper_1402F3970 subsys=network
extern "C" DECOMP_NOINLINE void NetSlot_CallHelper_1402F3970(NetSlotObj* self, void* arg)
{
    u32 v = self->m_wC;
    self->m_n40 = __imp_NetCall_14C119A88(0x10, v, arg, 0, 0x10);
    self->m_n44 = 0;
}
} // namespace AgW2KNetTwins
} // namespace ag_u8

// --- Merged from net_ops_18.cpp ---
namespace ag_u9 {
// Network Base64 encoder.

namespace AgW2LNetB64
{
extern "C" const char g_b64Alphabet_141301040[];

// @decomp va=0x1403174e0 size=314 status=cleaned symbol=Net_Base64Encode_1403174E0 subsys=network
extern "C" DECOMP_NOINLINE s32 Net_Base64Encode_1403174E0(const u8* src, s32 len, char* dst)
{
    const u8* in = src;
    char* out = dst;
    s32 rem = len;

    if (len >= 3)
    {
        s64 groups = static_cast<u32>(len) / 3;
        rem = len - static_cast<s32>(groups * 3);
        do
        {
            out[0] = g_b64Alphabet_141301040[in[0] >> 2];
            out[1] = g_b64Alphabet_141301040[((in[0] & 0x03) << 4) | (in[1] >> 4)];
            out[2] = g_b64Alphabet_141301040[((in[1] & 0x0f) << 2) | (in[2] >> 6)];
            out[3] = g_b64Alphabet_141301040[in[2] & 0x3f];
            in += 3;
            out += 4;
        } while (--groups != 0);
    }

    if (rem == 2)
    {
        out[0] = g_b64Alphabet_141301040[in[0] >> 2];
        out[1] = g_b64Alphabet_141301040[((in[0] & 0x03) << 4) | (in[1] >> 4)];
        u64 idx = (in[1] & 0x0f);
        out[3] = '=';
        out[2] = g_b64Alphabet_141301040[idx << 2];
        out += 4;
    }
    else if (rem == 1)
    {
        out[0] = g_b64Alphabet_141301040[in[0] >> 2];
        u64 idx = (in[0] & 0x03);
        out[2] = '=';
        out[3] = '=';
        out[1] = g_b64Alphabet_141301040[idx << 4];
        out += 4;
    }

    return static_cast<s32>(out - dst);
}
} // namespace AgW2LNetB64
} // namespace ag_u9

// --- Merged from net_ops_19.cpp ---
namespace ag_u10 {
// Network slot histogram rollover.

namespace AgW2LNetStats
{
struct SlotState
{
    u32 poolIdx;   // +0x00 (0x14C01BB80)
    u32 typeMask;  // +0x04 (0x14C01BB84)
    u32 cursor;    // +0x08 (0x14C01BB88)
    u32 avail;     // +0x0C (0x14C01BB8C)
};

extern "C" SlotState g_slotState_14C01BB80;
extern "C" u8 g_slotCounts_14C03F100[13];
extern "C" u8 g_slotPrev_14C03F11A[13];
extern "C" u8 g_slotCurr_14C03F127[13];

static FORCEINLINE void RollSlotHistogram()
{
    for (u32 i = 0; i < 13; ++i)
    {
        g_slotPrev_14C03F11A[i] = g_slotCurr_14C03F127[i];
        if (g_slotState_14C01BB80.typeMask & (1u << i))
        {
            g_slotCounts_14C03F100[i]++;
        }
    }
    g_slotState_14C01BB80.poolIdx ^= 1u;
    g_slotState_14C01BB80.typeMask = 0;
    g_slotState_14C01BB80.cursor = 0;
    g_slotState_14C01BB80.avail = 0x22ef;
}

extern "C" byte g_StageMask_14C03F147;
extern "C" byte g_StageCount_14C03F146;
extern "C" void (*g_StageCallbacks_14C03F148[])(byte);

// @decomp va=0x1402fe3f0 symbol=Net_AdvanceSlots_1402FE3F0 status=cleaned name=sub_1402fe3f0 subsys=network
extern "C" DECOMP_NOINLINE void Net_AdvanceSlots_1402FE3F0()
{
    if (!g_StageMask_14C03F147)
        return;

    const volatile byte& active = g_StageMask_14C03F147;
    for (byte i = 0; i < g_StageCount_14C03F146; ++i)
    {
        if (active & (1u << i))
            g_StageCallbacks_14C03F148[i](i);
    }
    RollSlotHistogram();
}

// @decomp va=0x1402fe5f0 size=397 status=cleaned symbol=Net_RollSlotHistogram_1402FE5F0 subsys=network
extern "C" DECOMP_NOINLINE void Net_RollSlotHistogram_1402FE5F0()
{
    RollSlotHistogram();
}
} // namespace AgW2LNetStats
} // namespace ag_u10

// --- Merged from net_ops_2.cpp ---
namespace ag_u11 {
// Source Engine: networking initialization, matchmaking filter, and hibernation state updates.

// =========================================================================
// 0x1405b9d10 (282 B) - CHLClient::Init
// =========================================================================
struct CPUInfo_s4i
{
    u8 pad00[0x04];
    u8 flags; // +0x04
};

struct IRegObjVtbl_s4i
{
    u8 pad00[0x50];
    void (*Register)(void*, void*, s32); // +0x50
};
struct IRegObj_s4i { IRegObjVtbl_s4i* vtbl; };

struct IPredObjVtbl_s4i
{
    u8 pad00[0xa8];
    void (*SetCallback)(void*, void*); // +0xa8
};
struct IPredObj_s4i { IPredObjVtbl_s4i* vtbl; };

struct IHookObjVtbl_s4i
{
    u8 pad00[0x140];
    void (*AddHook)(void*, void*); // +0x140
};
struct IHookObj_s4i { IHookObjVtbl_s4i* vtbl; };

extern u8 g_bMathInit_s4i;          // 0x14d403a2a
extern void* g_pCvar_s4i;           // 0x14d40b300
extern void* g_defaultCvar_s4i;     // 0x141f0ec60
extern void* g_pGameGlobals_s4i;    // 0x14171f448
extern s32 g_nInitCount_s4i;        // 0x14d40b2d4
extern IRegObj_s4i* g_pRegObj_s4i;  // 0x14d40b2f8
extern u8 g_bRegDone_s4i;           // 0x168590dfe
extern void* g_regItems_s4i[4];     // 0x14d4eb6c0
extern IPredObj_s4i* g_pPredObj_s4i;// 0x14d40b378
extern u64 g_predCallbackData_s4i;  // 0x14c1df2f0
extern IHookObj_s4i* g_pHookObj_s4i;// 0x14d40b330

extern "C" {
    CPUInfo_s4i* GetCPUInfo_s4i();                  // 0x140463890
    void Error_SSE_s4i(const char* fmt, ...);       // 0x140464c60
    void MathLib_Init_s4i(float a, float b);        // 0x1404271f0
    void RandomSeed_s4i(s32 seed);                  // 0x140430db0
    void Client_HookFn_s4i();                       // 0x1405b9cf0
    void Thread_SetMode_s4i(s32 mode, s32 arg);     // 0x14046f2a0
}

// @decomp va=0x1405b9d10 symbol=CHLClient__Init status=cleaned name=CHLClient__Init subsys=network
extern "C" DECOMP_NOINLINE s32 CHLClient__Init(void* self, void* factory, void* globals)
{
    if (!g_bMathInit_s4i)
    {
        if ((GetCPUInfo_s4i()->flags & 0x18) != 0x18)
            Error_SSE_s4i("SSE and SSE2 are required.");
        g_bMathInit_s4i = 1;
        MathLib_Init_s4i(2.2f, 2.2f);
        RandomSeed_s4i(0x31415926);
    }

    g_pGameGlobals_s4i = globals;
    if (!g_pCvar_s4i)
        g_pCvar_s4i = &g_defaultCvar_s4i;
    g_nInitCount_s4i++;

    if (g_pRegObj_s4i && !g_bRegDone_s4i)
    {
        for (s32 i = 0; i < 4; ++i)
            g_pRegObj_s4i->vtbl->Register(g_pRegObj_s4i, g_regItems_s4i[i], i);
        g_bRegDone_s4i = 1;
    }

    g_predCallbackData_s4i = 4;
    g_pPredObj_s4i->vtbl->SetCallback(g_pPredObj_s4i, &g_predCallbackData_s4i);
    g_pHookObj_s4i->vtbl->AddHook(g_pHookObj_s4i, (void*)&Client_HookFn_s4i);
    Thread_SetMode_s4i(8, 0);
    return 1;
}

// =========================================================================
// 0x1402477b0 (249 B) - Matchmaking_RemoveRejectedServer
// =========================================================================
struct NetConVar_s4i
{
    u8 pad00[0x6c];
    s32 value; // +0x6c
};

struct NetAdrMatch_s4i
{
    s32 type;   // +0x00
    u8 ip[16];  // +0x04
    u16 port;   // +0x14
    u8 pad16;
    u8 flag;    // +0x17
};

#pragma pack(push, 1)
struct RejectedEntry_s4i
{
    u8 active;          // +0x00
    u8 pad01[3];
    NetAdrMatch_s4i adr;// +0x04
    u8 pad1c[0x34];
}; // size 0x50

struct MatchSession_s4i
{
    u8 active;                  // +0x00
    u8 pad01[0xf513];
    RejectedEntry_s4i list[10]; // +0xf514
    s32 count;                  // +0xf834
    u8 padf838[0x08];
}; // size 0xf840
#pragma pack(pop)

extern MatchSession_s4i g_matchSessions_s4i[0x82];  // 0x162c612e8
extern NetConVar_s4i* g_matchDebugVar_s4i;          // 0x141735178

extern "C" {
    void Match_LogRemoved_s4i(const NetAdrMatch_s4i* adr);  // 0x140264300
    void Match_DumpRejected_s4i(MatchSession_s4i* sess);    // 0x1402476e0
}

static inline bool NetAdr_Eq_s4i(const NetAdrMatch_s4i* a, const NetAdrMatch_s4i* b)
{
    if (b->type != a->type)
        return false;
    if (a->flag != b->flag)
        return false;
    if (a->type == 1)
        return true;
    if (a->type != 2)
        return false;
    if (a->port != b->port)
        return false;
    if (memcmp(a->ip, b->ip, 16) != 0)
        return false;
    return true;
}

// @decomp va=0x1402477b0 symbol=Matchmaking_RemoveRejectedServer status=cleaned name=Matchmaking_RemoveRejectedServer subsys=network
extern "C" DECOMP_NOINLINE void Matchmaking_RemoveRejectedServer(const NetAdrMatch_s4i* adr)
{
    MatchSession_s4i* found = nullptr;
    for (u32 i = 0; i < 0x82; ++i)
    {
        if (g_matchSessions_s4i[i].active)
        {
            found = &g_matchSessions_s4i[i];
            break;
        }
    }
    if (!found)
        return;

    for (s32 i = 0; i < found->count; ++i)
    {
        if (found->list[i].active && NetAdr_Eq_s4i(adr, &found->list[i].adr))
        {
            if (i >= 0)
            {
                Match_LogRemoved_s4i(adr);
                found->list[i].active = 0;
                if (g_matchDebugVar_s4i->value != 0)
                    Match_DumpRejected_s4i(found);
            }
            return;
        }
    }
}

// =========================================================================
// 0x140312a90 (319 B) - Update server hibernation state
// =========================================================================
struct ClientHib_s4i
{
    u8 pad00[0x3b0];
    s32 nSignonState;   // +0x3b0
    u8 pad3b4[0x1ec];
    u8 bIsBot;          // +0x5a0
    u8 pad5a1[0x49f1f];
}; // size 0x4a4c0

struct EngineHibVtbl_s4i
{
    u8 pad00[0x28];
    void (*Flush)(void*, s32);           // +0x28
    u8 pad30[0xa8];
    void (*SetHibernating)(void*, bool); // +0xd8
};
struct EngineHibObj_s4i { EngineHibVtbl_s4i* vtbl; };

extern u8 g_bCanHibernate_s4i;                  // 0x162c61208
extern u8 g_bHibFlag_s4i;                       // 0x14b3cb767
extern u8 g_bHibFlush_s4i;                      // 0x1634de419
extern bool g_bHibernating_s4i;                 // 0x1634f13e0
extern s32 g_nHibMaxClients_s4i;                // 0x16073b1bc
extern s32 g_nServerState_s4i;                  // 0x141736124
extern ClientHib_s4i g_hibClients_s4i[];        // 0x16073b200
extern NetConVar_s4i* g_sv_hibernate_when_empty_s4i; // 0x141844438
extern u8 g_hibObj_s4i[1];                      // 0x16073ae00
extern u8 g_hibArg_s4i[1];                      // 0x16073ae15
extern EngineHibObj_s4i* g_pEngineHib_s4i;      // 0x141732048

extern "C" {
    void Client_Disconnect_s4i(ClientHib_s4i* c, s32 reason, const char* msg); // 0x1403049c0
    void Hib_Notify_s4i(void* obj, void* arg);                                 // 0x140312bd0
}

// @decomp va=0x140312a90 symbol=SV_UpdateHibernation status=cleaned name=sub_140312a90 subsys=network
extern "C" DECOMP_NOINLINE void SV_UpdateHibernation()
{
    if (!g_bCanHibernate_s4i)
        return;

    bool hasHuman = false;
    for (s32 i = 0; i < g_nHibMaxClients_s4i; ++i)
    {
        if (g_hibClients_s4i[i].nSignonState >= 2 && !g_hibClients_s4i[i].bIsBot)
        {
            hasHuman = true;
            break;
        }
    }

    bool shouldHibernate = (g_sv_hibernate_when_empty_s4i->value != 0) && !hasHuman;
    if (g_bHibernating_s4i == shouldHibernate)
        return;

    g_bHibernating_s4i = shouldHibernate;
    if (shouldHibernate)
    {
        ClientHib_s4i* c = g_hibClients_s4i;
        for (s32 i = 0; i < g_nHibMaxClients_s4i; ++i, ++c)
        {
            if (c->bIsBot && c->nSignonState >= 2)
                Client_Disconnect_s4i(c, 2, "Punting bot, server is hibernating");
        }
        if (g_bHibFlag_s4i)
            g_nServerState_s4i = 6;
        Hib_Notify_s4i(g_hibObj_s4i, g_hibArg_s4i);
    }

    if (g_bHibFlush_s4i)
        g_pEngineHib_s4i->vtbl->Flush(g_pEngineHib_s4i, 0);
    g_pEngineHib_s4i->vtbl->SetHibernating(g_pEngineHib_s4i, g_bHibernating_s4i);
}
} // namespace ag_u11

// --- Merged from net_ops_20.cpp ---
namespace ag_u12 {
// Source Engine: Network server entity and map index helpers.

// =============================================================================
// 0x140313e20 CVEngineServer::vfunc_8
// =============================================================================
extern void* g_pNetworkMapObj; // 0x1634f13d8

// @decomp va=0x140313e20 symbol=CVEngineServer_vfunc_8 status=cleaned name=CVEngineServer::vfunc_8 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CVEngineServer_vfunc_8(void* /*self*/)
{
    s32 idx;
    if (!g_pNetworkMapObj)
    {
        idx = -1;
    }
    else
    {
        typedef s32 (__fastcall* GetIdxFn)(void*);
        idx = (*(GetIdxFn**)g_pNetworkMapObj)[0x48 / 8](g_pNetworkMapObj);
        if (idx == 0xffff)
            idx = -1;
    }
    return idx != -1;
}

// =============================================================================
// 0x140314150 CVEngineServer::vfunc_20
// =============================================================================
extern s32 g_MaxEdictSeen;   // 0x1634423c4
extern void* g_pEdictSystem; // 0x14b37de78
extern u8 g_ServerObj[];     // 0x16073ae00

// @decomp va=0x140314150 symbol=CVEngineServer_vfunc_20 status=cleaned name=CVEngineServer::vfunc_20 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CVEngineServer_vfunc_20(void* /*self*/, s16 edictIdx)
{
    if ((u16)(edictIdx - 1) <= 0x80)
        return;
    if (g_MaxEdictSeen >= edictIdx)
        g_MaxEdictSeen = edictIdx;
    typedef void (__fastcall* OnFreeFn)(void*);
    (*(OnFreeFn**)g_pEdictSystem)[0x10 / 8](g_pEdictSystem);
    s64 i = (s64)edictIdx;
    *(u16*)(g_ServerObj + i * 2 + 0x2d07600) = 0;
    *(u16*)(g_ServerObj + i * 2 + 0x2d17600) += 1;
}
} // namespace ag_u12

// --- Merged from net_ops_21.cpp ---
namespace ag_u13 {
// Source Engine: Network bytecode VM, serialization, key comparison, and command dispatch helpers.

// =============================================================================
// 0x1402f3230 - Bytecode dispatch loop
// =============================================================================
struct BytecodeCursor
{
    u8* ptr;          // +0x00
    u8  pad08[0x6498];
    u64 stateA;       // +0x64a0
    u64 stateB;       // +0x64a8
};

struct BytecodeStream
{
    u8  pad00[0x10];
    u8* start;        // +0x10
};

struct BytecodeVM
{
    BytecodeStream* stream; // +0x00
    u64 savedA;             // +0x08
    u64 savedB;             // +0x10
    BytecodeCursor* cursor; // +0x18
};

typedef void (__fastcall *BytecodeOpFn)(BytecodeVM* vm);
extern const BytecodeOpFn g_BytecodeOps[256]; // 0x141300a00

// @decomp va=0x1402f3230 symbol=BytecodeVM_Run status=cleaned name=sub_1402f3230 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall BytecodeVM_Run(BytecodeVM* vm, s32 length)
{
    struct Vec2f { float x, y; };
    BytecodeCursor* cursor = vm->cursor;
    Vec2f one = { 1.0f, 1.0f };
    cursor->stateA = *(u64*)&one;
    Vec2f one2 = { 1.0f, 1.0f };
    cursor->stateB = *(u64*)&one2;

    BytecodeCursor* cur = vm->cursor;
    u8* end = vm->stream->start + length;
    u8* p = cur->ptr;
    do
    {
        u8 op = *p++;
        cur->ptr = p;
        g_BytecodeOps[op](vm);
        p = cur->ptr;
    } while (p != end);

    cursor->stateA = vm->savedA;
    cursor->stateB = vm->savedB;
}

// =============================================================================
// 0x140339320 - Write length-prefixed 4-byte-aligned string to dword buffer
// =============================================================================
struct DwordStreamBuf
{
    u32* data;     // +0x00
    u32  pad08;    // +0x08
    u32  cursor;   // +0x0c
};

// @decomp va=0x140339320 symbol=NetBuf_WriteAlignedString status=cleaned name=sub_140339320 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall NetBuf_WriteAlignedString(
    void* /*a1*/, const char** pStr, void* /*a3*/, DwordStreamBuf* buf,
    void* /*a5*/, s32* outIsEmpty)
{
    const char* s = *pStr;
    size_t len = strlen(s);
    u32 nWords = ((u32)len + 3u) >> 2;
    buf->data[buf->cursor] = (u32)len;
    buf->cursor += 1;
    buf->data[buf->cursor - 1 + nWords] = 0;
    memcpy(buf->data + buf->cursor, s, (u32)len);
    buf->cursor += nWords;
    *outIsEmpty = (**pStr == '\0');
}

// =============================================================================
// 0x1402c3f00 - Compare (u64, s16) composite key less-than
// =============================================================================
struct CompositeKey10
{
    u64 hi;
    s16 lo;
};

// @decomp va=0x1402c3f00 symbol=CompositeKey_Less status=cleaned name=sub_1402c3f00 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CompositeKey_Less(const CompositeKey10* a, const CompositeKey10* b)
{
    return (a->hi < b->hi) || (a->hi == b->hi && a->lo < b->lo);
}

// =============================================================================
// 0x1402eca90 - Fibonacci-hash pointer into table by width mode
// =============================================================================
// @decomp va=0x1402eca90 symbol=PtrTable_StoreByWidth status=cleaned name=sub_1402eca90 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall PtrTable_StoreByWidth(
    const u64* keyPtr, void* table, s32 mode, u32 base)
{
    u32 shift = (mode == 2) ? 27u : 28u;
    u32 mask = (mode == 2) ? 0x1fffu : 0xfffu;
    u32 idx = (u32)((*keyPtr * 0xcf1bbcdcbbULL) >> shift) & mask;
    switch (mode)
    {
    case 0:
        ((u64*)table)[idx] = (u64)keyPtr;
        break;
    case 1:
        ((u32*)table)[idx] = (u32)(uintptr_t)keyPtr - base;
        break;
    case 2:
        ((u16*)table)[idx] = (u16)((uintptr_t)keyPtr - base);
        break;
    }
}

// =============================================================================
// 0x1402dbd40 - Dispatch command buffer entries (external table)
// =============================================================================
struct CmdBufHdr2db
{
    u32 count;
    struct Entry { u8 maskIdx; u8 fnIdx; u16 wordLen; } entries[1];
};

struct CmdCtx2db
{
    u8 pad00[0x20];
    u32* masks; // +0x20
};

struct CmdArg2db
{
    u8  pad00[0x54];
    u32 flags; // +0x54
};

typedef void (__fastcall *CmdDispatchFn2db)(CmdCtx2db* ctx, CmdArg2db* arg, const void* data);
extern const CmdDispatchFn2db g_CmdDispatchTable2db[]; // 0x1413007a0

// @decomp va=0x1402dbd40 symbol=CmdBuf_DispatchExt status=cleaned name=sub_1402dbd40 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CmdBuf_DispatchExt(
    CmdCtx2db* ctx, CmdArg2db* arg, const CmdBufHdr2db* buf)
{
    u32* masks = ctx->masks;
    u32 off = (buf->count + 1) * 4;
    for (u32 i = 0; i < buf->count; ++i)
    {
        const CmdBufHdr2db::Entry* e = &buf->entries[i];
        if (arg->flags & masks[e->maskIdx])
            g_CmdDispatchTable2db[e->fnIdx](ctx, arg, (const u8*)buf + off);
        off += (u32)e->wordLen * 4;
    }
}

// =============================================================================
// 0x1402db1a0 - Dispatch command buffer entries (member table)
// =============================================================================
struct CmdCtx2dbB
{
    struct Vtbl { u8 pad00[0x20]; u32* masks; }* vtbl;
    u8  pad08[0x18];
    u32 flags; // +0x20
    u8  pad24[0x22c];
    void (__fastcall **funcs)(CmdCtx2dbB* ctx, const void* data); // +0x250
};

// @decomp va=0x1402db1a0 symbol=CmdBuf_DispatchMember status=cleaned name=sub_1402db1a0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CmdBuf_DispatchMember(
    CmdCtx2dbB* ctx, const CmdBufHdr2db* buf)
{
    u32* masks = ctx->vtbl->masks;
    u32 off = (buf->count + 1) * 4;
    for (u32 i = 0; i < buf->count; ++i)
    {
        const CmdBufHdr2db::Entry* e = &buf->entries[i];
        if (ctx->flags & masks[e->maskIdx])
            ctx->funcs[e->fnIdx](ctx, (const u8*)buf + off);
        off += (u32)e->wordLen * 4;
    }
}
} // namespace ag_u13

// --- Merged from net_ops_22.cpp ---
namespace ag_u14 {
// Source Engine: Network server visibility and console cleanup helpers.

// =============================================================================
// 0x14030da40 - Update client entity visibility bit and dirty flag
// =============================================================================
struct ConVarIntN3 { u8 pad00[0x6c]; s32 value; };
struct ClientVisSlot30d
{
    u8  pad00[0x71c];
    u8  flag71c; // +0x71c
    u8  pad71d[0x93];
    s32 state;   // +0x7b0
    u8  pad7b4[0x204];
    s32 team;    // +0x9b8
    u8  pad9bc[0x4a4c0 - 0x9bc];
};
struct ServerVis30d
{
    u8  pad00[0x3bc];
    s32 maxClients; // +0x3bc
    u8  pad3c0[0x252643c - 0x3c0];
    u8  flags[64];  // +0x252643c
};
extern ConVarIntN3* g_pVisConVar30d; // 0x141841cb8
extern u8 g_VisDirty30d;             // 0x14b37ca62

// @decomp va=0x14030da40 symbol=Server_UpdateVisFlag status=cleaned name=sub_14030da40 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall Server_UpdateVisFlag(ServerVis30d* self, s32 team)
{
    u8 prev = self->flags[team];
    u8 next = 1;
    if (g_pVisConVar30d->value != 0)
    {
        s32 maxC = self->maxClients;
        for (s32 i = 0; i < maxC; ++i)
        {
            ClientVisSlot30d* c = (ClientVisSlot30d*)((u8*)self + (s64)i * 0x4a4c0);
            if (c->state >= 2 && c->team == team && c->flag71c == 0)
            {
                next = 0;
                break;
            }
        }
    }
    self->flags[team] = next;
    if (next != prev)
    {
        if (!g_VisDirty30d)
            g_VisDirty30d = 1;
    }
}

// =============================================================================
// 0x1402daaa0 - Clear NetConsole items and close sockets
// =============================================================================
extern "C" __declspec(dllimport) int __stdcall closesocket(u64 socket);
struct NetConsoleItem2da { u64 socket; u8 data[0x18]; void* ctx; };
struct NetConsoleCb2da { u64 pad00; u64 pad08; void (__fastcall* OnClose)(void* self, u64 socket, void* data, void* ctx); };
struct NetConsoleList2da { NetConsoleCb2da** cb; NetConsoleItem2da* items; u8 pad10[0x10]; s32 count; };

// @decomp va=0x1402daaa0 symbol=NetConsole_ClearItems status=cleaned name=sub_1402daaa0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall NetConsole_ClearItems(NetConsoleList2da* self)
{
    s64 n = (s64)self->count;
    for (s64 i = 0; i < n; ++i)
    {
        NetConsoleItem2da* it = &self->items[i];
        if (self->cb)
            (*self->cb)->OnClose(self->cb, it->socket, it->data, it->ctx);
        closesocket(it->socket);
    }
    self->count = 0;
}
} // namespace ag_u14

// --- Merged from net_ops_23.cpp ---
namespace ag_u15 {
// Network: BSP point-leafnum lookup.

extern u8* g_BspNodes_w6e;     // 0x141744e00
extern u8* g_BspPlanes_w6e;    // 0x141744e10
extern __m128 g_BspXyzMask_w6e; // 0x141320000

// @decomp va=0x1403163f0 symbol=CVEngineServer_PointLeafnum_w6e status=cleaned name=CVEngineServer::vfunc_75 subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall CVEngineServer_PointLeafnum_w6e(void* self, const float* point)
{
    (void)self;
    __m128 p = _mm_castsi128_ps(_mm_lddqu_si128((const __m128i*)point));
    u8* nodes = g_BspNodes_w6e;
    __m128 pv = _mm_and_ps(g_BspXyzMask_w6e, p);
    s32 idx = *(s32*)nodes;
    s32 nodeIdx = 0;
    if (idx != -1)
    {
        u8* planes = g_BspPlanes_w6e;
        __m128 vZero = _mm_setzero_ps();
        u8* cur = nodes;
        do
        {
            __m128 plane = _mm_loadu_ps((const float*)(planes + (u64)(u32)idx * 16));
            __m128 prod = _mm_mul_ps(plane, pv);
            __m128 t1 = _mm_add_ps(_mm_shuffle_ps(prod, prod, 0xb1), prod);
            __m128 dot = _mm_add_ps(_mm_shuffle_ps(t1, t1, 0x1b), t1);
            s32 side = _mm_movemask_ps(_mm_cmplt_ss(_mm_set_ss(dot.m128_f32[0]), vZero));
            nodeIdx = side + *(s32*)(cur + 4);
            cur = nodes + (u64)(u32)nodeIdx * 8;
            idx = *(s32*)cur;
        } while (idx != -1);
    }
    return *(s32*)(nodes + (u64)(u32)nodeIdx * 8 + 4);
}
} // namespace ag_u15

// --- Merged from net_ops_3.cpp ---
namespace ag_u16 {
// Source Engine: Network helpers (string table delta processing, HTTP response buffer write callback,
// store authentication JSON parser, recursive net group value setter, and snapshot pool teardown).

// =============================================================================
// 0x14028e300: CClientState__ProcessUpdateStringTable (247 B)
// =============================================================================
struct BfRead_28e300
{
    u64 pad0[2];
    s64 nDataBits;  // +0x10
    u32 bitsAvail;  // +0x18
    u32 pad1c;
    u32 pad20;
    s32 nBitsInBuf; // +0x24
    u32* pDataIn;   // +0x28
    u64 pad30;
    u32* pData;     // +0x38
};

struct SVCUpdateStringTable_28e300
{
    u8 pad0[0x20];
    s32 tableId;           // 0x20
    s32 numChangedEntries; // 0x24
    s32 lengthBits;        // 0x28
    u32 pad2c;
    BfRead_28e300 dataIn;  // 0x30
};

struct INetworkStringTable_28e300
{
    struct Vtbl
    {
        void* pad[18];
        void (*ParseUpdate)(INetworkStringTable_28e300*, BfRead_28e300*, s32); // +0x90
    }* vtbl;
};

struct INetworkStringTableContainer_28e300
{
    struct Vtbl
    {
        void* pad[4];
        INetworkStringTable_28e300* (*GetTable)(INetworkStringTableContainer_28e300*, s32); // +0x20
    }* vtbl;
};

struct CClientState_28e300
{
    u8 pad0[0x88];
    s32 signonState; // 0x88
    u8 pad1[0x2a4];
    INetworkStringTableContainer_28e300* stringTableContainer; // 0x330
};

static FORCEINLINE s64 BfGetNumBitsRead_28e300(const BfRead_28e300* br)
{
    if (!br->pData)
        return 0;
    s64 pos = ((s64)(br->bitsAvail & 3) + (br->pDataIn - br->pData) * 4 - 4) * 8 + (32 - br->nBitsInBuf);
    if (pos >= br->nDataBits)
        return br->nDataBits;
    return pos;
}

// Applies a delta update message to a client string table and verifies the exact bit count consumed.
// @decomp va=0x14028e300 symbol=CClientState_ProcessUpdateStringTable status=cleaned name=CClientState__ProcessUpdateStringTable subsys=network
extern "C" DECOMP_NOINLINE bool CClientState_ProcessUpdateStringTable(
    CClientState_28e300* self, SVCUpdateStringTable_28e300* msg)
{
    if (self->signonState < 2)
        return false;

    s64 startBit = BfGetNumBitsRead_28e300(&msg->dataIn);
    if (self->stringTableContainer)
    {
        INetworkStringTable_28e300* table = self->stringTableContainer->vtbl->GetTable(
            self->stringTableContainer, msg->tableId);
        table->vtbl->ParseUpdate(table, &msg->dataIn, msg->numChangedEntries);
    }
    s64 endBit = BfGetNumBitsRead_28e300(&msg->dataIn);
    return ((s32)endBit - (s32)startBit) == msg->lengthBits;
}

// =============================================================================
// 0x14032a9c0: CurlWriteCallback (205 B)
// =============================================================================
struct CurlBuf_32a9c0
{
    u8 pad0[0x20];
    char* data;   // 0x20
    s32 capacity; // 0x28
    s32 length;   // 0x2c
};

struct CurlState_32a9c0
{
    u8 pad0[0x08];
    CurlBuf_32a9c0* buf;
};

struct CurlGlobals_32a9c0
{
    u8 pad0[0x6c];
    s32 err;
};

extern CurlGlobals_32a9c0* g_pCurlGlobals_32a9c0; // 0x141871248
extern "C" {
    char* Curl_Realloc_461330(char* ptr, size_t size); // 0x140461330
    void Error_464c60(const char* fmt, ...);           // 0x140464c60
}

// Appends received HTTP payload bytes into a dynamically grown null-terminated response buffer.
// @decomp va=0x14032a9c0 symbol=CurlWriteCallback status=cleaned name=sub_14032a9c0 subsys=network
extern "C" DECOMP_NOINLINE size_t CurlWriteCallback(
    const void* ptr, size_t size, size_t nmemb, CurlState_32a9c0* state)
{
    size_t realsize = size * nmemb;
    CurlBuf_32a9c0* buf = state->buf;
    s32 err = g_pCurlGlobals_32a9c0->err;
    size_t add = err ? 0 : realsize;
    size_t newCap = (size_t)(s64)buf->capacity + add;
    char* newPtr = Curl_Realloc_461330(buf->data, newCap);
    if (!newPtr || err)
    {
        Error_464c60("CURL: not enough memory (realloc returned NULL) - tried to allocate %zu bytes\n", newCap);
        return 0;
    }
    state->buf->data = newPtr;
    state->buf->capacity = (s32)newCap;
    CurlBuf_32a9c0* b = state->buf;
    std::memcpy(b->data + b->length, ptr, realsize);
    state->buf->length += (s32)realsize;
    state->buf->data[state->buf->length] = (char)err;
    return realsize;
}

// =============================================================================
// 0x14032f300: Store_ParseAuthResponse (244 B)
// =============================================================================
extern char g_storeUri_32f300[0x800]; // 0x1634f379c
extern u8 g_hasOnlineAccess_32f300;   // 0x1634f1696
extern "C" bool Json_GetString_32f220(void* obj, const char* key, char* outBuf, s32 maxLen); // 0x14032f220

// Extracts store URI, auth token, online access flag, and positive expiry from a JSON auth payload.
// @decomp va=0x14032f300 symbol=Store_ParseAuthResponse status=cleaned name=sub_14032f300 subsys=network
extern "C" DECOMP_NOINLINE bool Store_ParseAuthResponse(void* obj, char* outToken, s32* outExpiry)
{
    if (!Json_GetString_32f220(obj, "storeUri", g_storeUri_32f300, 0x800))
        return false;
    if (!Json_GetString_32f220(obj, "token", outToken, 0x400))
        return false;
    char onlineBuf[8];
    if (!Json_GetString_32f220(obj, "hasOnlineAccess", onlineBuf, 8))
        return false;
    g_hasOnlineAccess_32f300 = (std::strcmp(onlineBuf, "0") != 0);
    char expiryBuf[0x40];
    if (!Json_GetString_32f220(obj, "expiry", expiryBuf, 0x40))
        return false;
    s32 expiry = std::atoi(expiryBuf);
    *outExpiry = expiry;
    return expiry > 0;
}

// =============================================================================
// 0x14033e070: NetGroup_SetValue (261 B)
// =============================================================================
struct NetEntryDesc_33e070
{
    u8 pad0[0xc8];
    s32 val;      // 0xc8
    u8 padcc[0x8c];
    s32 hasExtra; // 0x158
    u32 pad15c;
    u16 extraId;  // 0x160
};

struct NetSubList_33e070
{
    s32 startIdx; // 0x00
    u8 pad04[0x64];
    u8* entries;  // 0x68
    u8 pad70[0x10];
    s32 count;    // 0x80
};

struct NetGroup_33e070
{
    u8 pad0[0x08];
    NetEntryDesc_33e070* primary; // 0x08
    NetSubList_33e070* list;      // 0x10
};

struct INetDict_33e070
{
    struct Vtbl
    {
        void* pad0[13];
        void* (*GetItem)(INetDict_33e070*, u16, s32); // +0x68
        void* pad1[24];
        NetSubList_33e070* (*FindSub)(INetDict_33e070*, NetEntryDesc_33e070*, u16); // +0x130
    }* vtbl;
};

extern INetDict_33e070* g_pNetDict_33e070; // 0x14d40b328
extern "C" {
    NetEntryDesc_33e070* NetGroup_GetDesc_33dac0(NetGroup_33e070* g, s32 idx); // 0x14033dac0
    void NetItem_SetVal_33d790(void* item, s32 val);                           // 0x14033d790
}

// Updates a network group's primary value and propagates it to all child descriptors and sub-items.
// @decomp va=0x14033e070 symbol=NetGroup_SetValue status=cleaned name=sub_14033e070 subsys=network
extern "C" DECOMP_NOINLINE void NetGroup_SetValue(NetGroup_33e070* self, s32 val)
{
    self->primary->val = val;
    if (!self->list)
        return;

    for (s32 i = 1; i < self->list->count; ++i)
    {
        NetEntryDesc_33e070* d = NetGroup_GetDesc_33dac0(self, i);
        d->val = val;
        if (d->hasExtra)
        {
            NetSubList_33e070* sub = g_pNetDict_33e070->vtbl->FindSub(g_pNetDict_33e070, d, d->extraId);
            for (s32 j = sub->startIdx; j < sub->count; ++j)
            {
                u16 id = *(u16*)(sub->entries + (s64)j * 0xf0);
                void* item = g_pNetDict_33e070->vtbl->GetItem(g_pNetDict_33e070, id, 0);
                NetItem_SetVal_33d790(item, val);
            }
        }
    }
}

// =============================================================================
// 0x14030aa40: SnapshotPool_Free (385 B)
// =============================================================================
struct NetPoolAlloc_30aa40
{
    void* f00;
    void (*Free)(NetPoolAlloc_30aa40*, void*); // +0x08
};

extern NetPoolAlloc_30aa40 g_poolAlloc_30aa40; // 0x14171c180

struct SnapEntry40_30aa40
{
    u64 f00;
    u64 f08;
    u64 f10;
    u64 f18;
};
static_assert(sizeof(SnapEntry40_30aa40) == 0x20, "SnapEntry40_30aa40");

struct SnapEntryC0_30aa40
{
    u8 data[0x20000];
    void* ptr;
    u8 pad20008[0x38];
    s32 size;
    u8 pad20044[0x3c];
};
static_assert(sizeof(SnapEntryC0_30aa40) == 0x20080, "SnapEntryC0_30aa40");

struct SnapEntry100_30aa40
{
    u8 data[0x10000];
    void* ptr;
    u8 pad10008[0x38];
};
static_assert(sizeof(SnapEntry100_30aa40) == 0x10040, "SnapEntry100_30aa40");

struct SnapshotPool_30aa40
{
    s32 count;                   // 0x00
    s32 pad04;                   // 0x04
    u64 f08;                     // 0x08
    u8 pad10[0x30];
    SnapEntry40_30aa40* arr40;   // 0x40
    u8 pad48[0x38];
    void* ptr80;                 // 0x80
    u8 pad88[0x38];
    SnapEntryC0_30aa40* arrc0;   // 0xc0
    u8 padc8[0x38];
    SnapEntry100_30aa40* arr100; // 0x100
};

// Releases all per-slot snapshot allocations and resets the pool structure to empty.
// @decomp va=0x14030aa40 symbol=SnapshotPool_Free status=cleaned name=SnapshotPool_Free subsys=network
extern "C" DECOMP_NOINLINE void SnapshotPool_Free(SnapshotPool_30aa40* pool)
{
    if (pool->count > 0)
    {
        for (s32 i = 0; i < pool->count; ++i)
        {
            if (pool->arrc0[i].ptr)
                g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arrc0[i].ptr);
            pool->arrc0[i].size = 0;
        }
        for (s32 i = 0; i < pool->count; ++i)
        {
            if (pool->arr100[i].ptr)
                g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arr100[i].ptr);
        }
        for (s32 i = 0; i < pool->count; ++i)
        {
            u64 off = (u64)i * sizeof(SnapEntry40_30aa40);
            *(u64*)(off + (u8*)pool->arr40 + 8) = 0;
            *(u64*)(off + (u8*)pool->arr40 + 16) = 0;
            *(u64*)(off + (u8*)pool->arr40 + 24) = 0;
        }
        if (pool->arr40)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arr40);
        if (pool->ptr80)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->ptr80);
        if (pool->arrc0)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arrc0);
        if (pool->arr100)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arr100);
    }
    pool->count = 0;
    pool->pad04 = 0;
    pool->f08 = 0;
    pool->arr40 = nullptr;
    pool->ptr80 = nullptr;
    pool->arrc0 = nullptr;
    pool->arr100 = nullptr;
}
} // namespace ag_u16

// --- Merged from net_ops_4.cpp ---
namespace ag_u17 {
// Source Engine: Network subsystem helpers (default request send, bracketed item
// notification, threshold callback flush, ref-counted assignment, and handle recreation).

// =============================================================================
// 0x1403262c0: Zero-init struct and dispatch (49 B)
// =============================================================================
struct NetReq_3262c0
{
    u8 pad0[0x50];
    u32 version;   // +0x50
    u8 pad54[0x28];
};
static_assert(sizeof(NetReq_3262c0) == 0x7c, "NetReq_3262c0");

extern "C" void NetReq_Send_325e40(NetReq_3262c0* req); // 0x140325e40

// Sends a zero-initialized versioned request packet.
// @decomp va=0x1403262c0 symbol=NetReq_SendDefault status=cleaned name=sub_1403262c0 subsys=network
extern "C" DECOMP_NOINLINE void NetReq_SendDefault()
{
    NetReq_3262c0 req;
    std::memset(&req, 0, sizeof(req));
    req.version = 0x3020005u;
    NetReq_Send_325e40(&req);
}

// =============================================================================
// 0x1402bb070: Notify item by index between begin/end brackets (78 B)
// =============================================================================
struct IBracketMgr_2bb070
{
    struct Vtbl
    {
        void* pad[0x1a8 / 8];
        void (*Begin)(IBracketMgr_2bb070*); // +0x1a8
        void (*End)(IBracketMgr_2bb070*);   // +0x1b0
    }* vtbl;
};

struct IItemTarget_2bb070
{
    struct Vtbl
    {
        void* pad[0xb0 / 8];
        void (*Notify)(IItemTarget_2bb070*); // +0xb0
    }* vtbl;
};

struct IItemRegistry_2bb070
{
    struct Vtbl
    {
        void* pad0;
        IItemTarget_2bb070* (*GetByIndex)(IItemRegistry_2bb070*, s32 idx); // +0x08
    }* vtbl;
};

extern IBracketMgr_2bb070* g_pBracketMgr_2bb070;   // 0x14b37c3c0
extern IItemRegistry_2bb070* g_pItemReg_2bb070;    // 0x14b37bca8

// Calls Notify on the indexed item surrounded by manager Begin/End calls.
// @decomp va=0x1402bb070 symbol=Net_NotifyItemBracketed status=cleaned name=sub_1402bb070 subsys=network
extern "C" DECOMP_NOINLINE void Net_NotifyItemBracketed(s32 idx)
{
    g_pBracketMgr_2bb070->vtbl->Begin(g_pBracketMgr_2bb070);
    IItemTarget_2bb070* item = g_pItemReg_2bb070->vtbl->GetByIndex(g_pItemReg_2bb070, idx);
    if (item)
        item->vtbl->Notify(item);
    g_pBracketMgr_2bb070->vtbl->End(g_pBracketMgr_2bb070);
}

// =============================================================================
// 0x1402e44a0: Conditional callback invoker (93 B)
// =============================================================================
struct CallbackBox_2e44a0
{
    u8 pad0[0x258];
    void (*fn0)(CallbackBox_2e44a0*); // +0x258
    void (*fn1)(CallbackBox_2e44a0*); // +0x260
    void (*fn2)(CallbackBox_2e44a0*); // +0x268
    void (*fn3)(CallbackBox_2e44a0*); // +0x270
    u8 pad278[0x74];
    u32 cnt0; // +0x2ec
    u32 cnt1; // +0x2f0
    u32 cnt2; // +0x2f4
    u32 cnt3; // +0x2f8
};

// Invokes each slot callback whose counter meets or exceeds its threshold.
// @decomp va=0x1402e44a0 symbol=CallbackBox_Flush status=cleaned name=sub_1402e44a0 subsys=network
extern "C" DECOMP_NOINLINE void CallbackBox_Flush(CallbackBox_2e44a0* self)
{
    if (self->cnt0 >= 0x17)
        self->fn0(self);
    if (self->cnt1 >= 0x17)
        self->fn1(self);
    if (self->cnt2 >= 0x29)
        self->fn2(self);
    if (self->cnt3 >= 0x19)
        self->fn3(self);
}

// =============================================================================
// 0x14032c440: Ref-counted interface pointer assignment (101 B)
// =============================================================================
struct IRefObj_32c440
{
    struct Vtbl
    {
        void* pad0[0x60 / 8];
        void (*AddRef)(IRefObj_32c440*);   // +0x60
        void (*Release)(IRefObj_32c440*);  // +0x68
        void* pad1[(0x160 - 0x70) / 8];
        bool (*IsSpecial)(IRefObj_32c440*); // +0x160
    }* vtbl;
};

struct RefHolder_32c440
{
    IRefObj_32c440* ptr; // +0x00
    u8 isSpecial;        // +0x08
};

extern void* g_pSystem_32c440; // 0x14d40b378

// Replaces the held interface pointer, updating reference counts and cached special flag.
// @decomp va=0x14032c440 symbol=RefHolder_Assign status=cleaned name=sub_14032c440 subsys=network
extern "C" DECOMP_NOINLINE void RefHolder_Assign(RefHolder_32c440* self, IRefObj_32c440* next)
{
    if (self->ptr == next)
        return;

    if (self->ptr && g_pSystem_32c440)
    {
        if (!self->isSpecial)
            self->ptr->vtbl->Release(self->ptr);
        self->ptr = nullptr;
    }

    self->ptr = next;
    if (next)
    {
        next->vtbl->AddRef(next);
        self->isSpecial = self->ptr->vtbl->IsSpecial(self->ptr);
    }
}

// =============================================================================
// 0x14032c590: Recreate engine-managed interface handle (162 B)
// =============================================================================
struct IManagedObj_32c590
{
    struct Vtbl
    {
        void* pad0[0x78 / 8];
        void (*Close)(IManagedObj_32c590*, s32 flags); // +0x78
        void* pad1[(0xf0 - 0x80) / 8];
        void (*Destroy)(IManagedObj_32c590*);          // +0xf0
    }* vtbl;
};

struct IObjFactory_32c590
{
    struct Vtbl
    {
        void* pad[0x388 / 8];
        IManagedObj_32c590* (*Create)(
            IObjFactory_32c590*, const char* name, s32 a, s32 b, s32 c, s32 d, s32 e); // +0x388
    }* vtbl;
};

extern IObjFactory_32c590* g_pObjFactory_32c590; // 0x14d40b378

// Closes and destroys any existing managed object before creating a replacement instance.
// @decomp va=0x14032c590 symbol=ManagedObj_Recreate status=cleaned name=sub_14032c590 subsys=network
extern "C" DECOMP_NOINLINE void ManagedObj_Recreate(
    IManagedObj_32c590** slot, const char* name, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    IManagedObj_32c590* cur = *slot;
    IObjFactory_32c590* factory = g_pObjFactory_32c590;
    if (cur && factory)
    {
        cur->vtbl->Close(cur, -1);
        (*slot)->vtbl->Destroy(*slot);
        factory = g_pObjFactory_32c590;
        *slot = nullptr;
    }
    *slot = factory->vtbl->Create(factory, name, a, b, c, d, e);
}
} // namespace ag_u17

// --- Merged from net_ops_5.cpp ---
namespace ag_u18 {
// Source Engine: Network list traversal, registry integer read, opcode
// dispatch loop, and reference-counted handle wrappers.

extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* lock); // 0x1412969c0
    __declspec(dllimport) void LeaveCriticalSection(void* lock); // 0x1412969b0
    __declspec(dllimport) s32 RegQueryValueExA(
        void* hKey, const char* name, u32* reserved, u32* type, void* data, u32* size); // 0x141296060
}

extern u8 g_NetListLock;      // 0x16073acf8
extern void* g_RefMgr_32c520; // 0x14d40b378

struct NetListNode
{
    u8 pad00[0x48];
    NetListNode* next; // +0x48
};

struct NetListOwner
{
    u64 pad00;
    NetListNode* head; // +0x08
};

// @decomp va=0x1402cfab0 symbol=NetList_GetTail status=cleaned name=sub_1402cfab0 subsys=network
extern "C" DECOMP_NOINLINE NetListNode* NetList_GetTail(NetListOwner* self)
{
    EnterCriticalSection(&g_NetListLock);
    NetListNode* cur = self->head;
    if (cur)
    {
        while (cur->next)
            cur = cur->next;
    }
    LeaveCriticalSection(&g_NetListLock);
    return cur;
}

struct CRegistryObj
{
    u64 pad00;
    u8 valid;   // +0x08
    u8 pad09[0x07];
    void* hKey; // +0x10
};

// @decomp va=0x140336560 symbol=CRegistry_ReadInt status=cleaned name=CRegistry::ReadInt subsys=network
extern "C" DECOMP_NOINLINE s32 CRegistry_ReadInt(CRegistryObj* self, const char* key, s32 defaultVal)
{
    if (!self->valid)
        return defaultVal;
    s32 val;
    u32 type;
    u32 size = 4;
    if (RegQueryValueExA(self->hKey, key, nullptr, &type, &val, &size) != 0)
        return defaultVal;
    if (type != 4)
        return defaultVal;
    return val;
}

struct NetDispatchIter
{
    u8** streamPtr; // +0x00
    u64 pad08;
    u8* endBase;    // +0x10
};

struct NetDispatcher
{
    NetDispatchIter* iter; // +0x00
    u8 pad08[0x10];
    u8** curPtr;           // +0x18
};

extern void (*g_NetOpcodeTable[256])(NetDispatcher*, u32); // 0x141300a00

// @decomp va=0x1402f31d0 symbol=NetDispatcher_Run status=cleaned name=sub_1402f31d0 subsys=network
extern "C" DECOMP_NOINLINE void NetDispatcher_Run(NetDispatcher* self, s32 len)
{
    u8* end = self->iter->endBase + len;
    u8** cur = self->curPtr;
    do
    {
        u8 op = *(*cur)++;
        g_NetOpcodeTable[op](self, op);
    } while (*cur != end);
}

struct NetRefObj
{
    void* ptr; // +0x00
};

// @decomp va=0x14032c520 symbol=NetRef_Assign status=cleaned name=sub_14032c520 subsys=network
extern "C" DECOMP_NOINLINE void NetRef_Assign(NetRefObj* self, void* next)
{
    void* cur = self->ptr;
    if (cur == next)
        return;
    if (cur && g_RefMgr_32c520)
    {
        ((void (*)(void*, s32))(*(void***)cur)[0x78 / 8])(cur, -1);
        void* p = self->ptr;
        ((void (*)(void*))(*(void***)p)[0xf0 / 8])(p);
        self->ptr = nullptr;
    }
    self->ptr = next;
    if (next)
        ((void (*)(void*, s32))(*(void***)next)[0x70 / 8])(next, -1);
}

struct NetScopedRef
{
    void* ptr; // +0x00
    u8 flag;   // +0x08
};

// @decomp va=0x14032c4b0 symbol=NetScopedRef_Assign status=cleaned name=sub_14032c4b0 subsys=network
extern "C" DECOMP_NOINLINE void NetScopedRef_Assign(NetScopedRef* self, const NetScopedRef* other)
{
    void* cur = self->ptr;
    void* nxt = other->ptr;
    if (cur == nxt)
        return;
    if (cur && g_RefMgr_32c520)
    {
        if (!self->flag)
            ((void (*)(void*))(*(void***)cur)[0x68 / 8])(cur);
        self->ptr = nullptr;
        nxt = other->ptr;
    }
    self->ptr = nxt;
    if (nxt)
    {
        ((void (*)(void*))(*(void***)nxt)[0x60 / 8])(nxt);
        void* p = self->ptr;
        self->flag = ((bool (*)(void*))(*(void***)p)[0x160 / 8])(p);
    }
}

// @decomp va=0x14032c3c0 symbol=NetScopedRef_Create status=cleaned name=sub_14032c3c0 subsys=network
extern "C" DECOMP_NOINLINE void NetScopedRef_Create(NetScopedRef* self, void* arg1, s32 unused, void* arg3)
{
    (void)unused;
    void* cur = self->ptr;
    void* mgr = g_RefMgr_32c520;
    if (cur && mgr)
    {
        if (!self->flag)
        {
            ((void (*)(void*))(*(void***)cur)[0x68 / 8])(cur);
            mgr = g_RefMgr_32c520;
        }
        self->ptr = nullptr;
    }
    void* created = ((void* (*)(void*, void*, s32, void*))(*(void***)mgr)[0x328 / 8])(mgr, arg1, 0, arg3);
    self->ptr = created;
    self->flag = ((bool (*)(void*))(*(void***)created)[0x160 / 8])(created);
}
} // namespace ag_u18

// --- Merged from net_ops_6.cpp ---
namespace ag_u19 {
// Source Engine: Network server client queries, fast list removal,
// triangle vertex extraction, SIMD cross product, and key dispatch.

extern "C" {
    u32 strtoul_11ade6c(const char* s, char** end, s32 radix);        // 0x1411ade6c
    void* EngineCmd_Strncpy(char* dst, const char* src, s64 maxLen);  // 0x1411bd6d0
    void Net_DispatchKey(void* arg);                                  // 0x1402be6f0
}

extern u8 g_NetClients[];             // 0x16073b200
extern u8 g_NetClientsBase[];         // 0x16073ae00
extern const char g_ServerMapName[];  // 0x14b37b780
extern const char g_NetEmptyStr[];    // 0x141324120

struct NetVec40
{
    u8 bytes[0x28];
};

struct NetVec40List
{
    NetVec40* items; // +0x00
    u8 pad08[0x10];
    s32 count;       // +0x18
};

struct NetTriEdge
{
    u8 pad00[0x30];
    u16 v0;   // +0x30
    u16 v1;   // +0x32
    u16 flag; // +0x34
    u8 pad36[0x0a];
};

// @decomp va=0x140340b20 symbol=Net_ParseHexExt status=cleaned name=sub_140340b20 subsys=network
extern "C" DECOMP_NOINLINE u32 Net_ParseHexExt(const char* path)
{
    const char* ext = nullptr;
    const char* p = path;
    while (*p)
    {
        if (*p == '.')
            ext = p;
        else if (*p == '\\' || *p == '/')
            ext = nullptr;
        ++p;
    }
    const char* start = ext ? ext : p;
    return strtoul_11ade6c(start + 1, nullptr, 16);
}

// @decomp va=0x140314bd0 symbol=CVEngineServer_GetMapName status=cleaned name=CVEngineServer::vfunc_40 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_GetMapName(void* self, char* dst, s32 maxLen)
{
    (void)self;
    if (!dst)
        return;
    s64 n = maxLen;
    EngineCmd_Strncpy(dst, g_ServerMapName, n);
    if (n > 0)
        dst[n - 1] = 0;
}

// @decomp va=0x140315cc0 symbol=CVEngineServer_GetClientName status=cleaned name=CVEngineServer::vfunc_183 subsys=network
extern "C" DECOMP_NOINLINE const char* CVEngineServer_GetClientName(void* self, s32 idx)
{
    (void)self;
    u8* cl = g_NetClients + (s64)idx * 0x4a4c0;
    if (cl && *(s32*)(cl + 0x3b0) >= 2)
        return (const char*)(cl + 0x1861c);
    return g_NetEmptyStr;
}

// @decomp va=0x140316a40 symbol=NetVec40List_FastRemove status=cleaned name=sub_140316a40 subsys=network
extern "C" DECOMP_NOINLINE void NetVec40List_FastRemove(NetVec40List* self, s32 idx)
{
    s32 n = self->count;
    if (n <= 0)
        return;
    if (idx != n - 1)
        self->items[idx] = self->items[n - 1];
    self->count--;
}

// @decomp va=0x140314980 symbol=CVEngineServer_SetClientWord status=cleaned name=CVEngineServer::vfunc_34 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_SetClientWord(void* self, s16 idx, u16 val)
{
    (void)self;
    u16* pVal;
    s32* pCnt;
    if ((u16)(idx - 1) >= 0x80)
    {
        pCnt = (s32*)0x4a4a8;
        pVal = (u16*)0x4a420;
    }
    else
    {
        s64 off = (s64)(idx - 1) * 0x4a4c0;
        pVal = (u16*)(g_NetClientsBase + 0x4a820 + off);
        pCnt = (s32*)(g_NetClientsBase + 0x4a8a8 + off);
    }
    if (*pVal != val)
    {
        (*pCnt)++;
        *pVal = val;
    }
}

// @decomp va=0x1402ef150 symbol=Net_ExtractTriVerts status=cleaned name=sub_1402ef150 subsys=network
extern "C" DECOMP_NOINLINE void Net_ExtractTriVerts(const u8* base, const NetTriEdge* edge, u32* out)
{
    const NetTriEdge* e0 = (const NetTriEdge*)(base + (u64)edge->v0 * 0x40);
    const NetTriEdge* e1 = (const NetTriEdge*)(base + (u64)edge->v1 * 0x40);
    if (e0->flag == 1)
    {
        out[0] = edge->v0;
        out[1] = e1->v0;
        out[2] = e1->v1;
    }
    else
    {
        out[0] = e0->v0;
        out[1] = e0->v1;
        out[2] = edge->v1;
    }
}

// @decomp va=0x14030ca50 symbol=NetMsg_Reset28 status=cleaned name=sub_14030ca50 subsys=network
extern "C" DECOMP_NOINLINE u8* NetMsg_Reset28(u8* self)
{
    *(u64*)(self + 0x08) = 0;
    *(u64*)(self + 0x10) = 0;
    *(u16*)(self + 0x18) = 0;
    self[0x1b] = 0;
    *(u32*)(self + 0x04) = 2;
    return self;
}

// @decomp va=0x1402dac70 symbol=Net_CrossVec4 status=cleaned name=sub_1402dac70 subsys=network
extern "C" DECOMP_NOINLINE __m128 Net_CrossVec4(const __m128* a, const __m128* b)
{
    __m128 ayzx = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*a), 0x09));
    __m128 azxy = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*a), 0x12));
    __m128 byzx = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*b), 0x09));
    __m128 bzxy = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(*b), 0x12));
    return _mm_sub_ps(_mm_mul_ps(bzxy, ayzx), _mm_mul_ps(byzx, azxy));
}

// @decomp va=0x1402be900 symbol=Net_DispatchEntry2be900 status=cleaned name=sub_1402be900 subsys=network
extern "C" DECOMP_NOINLINE void Net_DispatchEntry2be900(const u8* self)
{
    struct Msg { const char* name; const char* def; s32 a; s32 b; u8 c; u8 d; u8 pad[6]; };
    Msg m;
    m.def = g_NetEmptyStr;
    m.a = 0;
    m.b = 1;
    m.c = 0;
    s64 off = *(const s64*)(self + 8);
    m.name = off ? (const char*)(self + 0x10 + off) : g_NetEmptyStr;
    m.d = 1;
    if (m.name)
        Net_DispatchKey(&m);
}
} // namespace ag_u19
