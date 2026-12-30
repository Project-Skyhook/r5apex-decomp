// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cfloat>
#include "tier0/memalloc.h"
#include <cstdarg>
#include <cstring>
#include <emmintrin.h>
#include <intrin.h>
#include <string.h>
#include <float.h>
#include <math.h>

// --- Merged from fc3_compare_overlay_slots.cpp ---
namespace src_m0 {
namespace
{
struct LayerData
{
    byte pad00[0x14];
    float f14[3];
    byte pad20[0x18];
    float f38[3];
    byte pad44[0x18];
    float f5c[3];
    byte pad68[0x3c];
    uint32 uA4[3];
    byte padB0[0x18];
    float fC8[3];
    byte padD4[0x18];
    uint32 uEC[3];
};

struct LayerArray
{
    byte pad00[0x88];
    byte* m_pData;
};

struct OverlayChange
{
    uint32 m_bChanged;
    byte pad[0x14];
};
static_assert(sizeof(OverlayChange) == 0x18, "OverlayChange size");

struct AnimOverlayOwner
{
    byte pad00[0xd8];
    LayerArray* m_pCurLayers;   // +0xd8
    LayerArray* m_pPrevLayers;  // +0xe0
    byte padE8[0x1218];
    int32 m_nLayerCount;        // +0x1300
    byte pad1304[0x18];
    OverlayChange m_changes[9]; // +0x131c
};

extern "C" void Overlay_OnChanged_1407D7E40(AnimOverlayOwner* self, uint32 mask);

static FORCEINLINE int DiffSlot(AnimOverlayOwner* self, int64 off, int lane)
{
    byte* prev = self->m_pPrevLayers->m_pData;
    byte* cur = self->m_pCurLayers->m_pData;
    int64 idx = off + lane * 4;
    uint32 flags = 0;

    if (*reinterpret_cast<uint32*>(cur + idx - 0x24) != *reinterpret_cast<uint32*>(prev + idx - 0x24) ||
        (*reinterpret_cast<float*>(cur + idx) == 0.0f) != (*reinterpret_cast<float*>(prev + idx) == 0.0f))
    {
        flags = 0x30;
    }

    if (*reinterpret_cast<float*>(cur + idx - 0xb4) != *reinterpret_cast<float*>(prev + idx - 0xb4) ||
        *reinterpret_cast<float*>(cur + idx - 0x90) != *reinterpret_cast<float*>(prev + idx - 0x90) ||
        *reinterpret_cast<float*>(cur + idx - 0x6c) != *reinterpret_cast<float*>(prev + idx - 0x6c))
    {
        flags |= 8;
    }

    if (*reinterpret_cast<uint32*>(cur + idx + 0x24) != *reinterpret_cast<uint32*>(prev + idx + 0x24))
        flags |= 0x10;

    return flags != 0;
}
}

// @decomp va=0x140602170 symbol=AnimOverlay_CheckChanges_140602170 status=cleaned name=sub_140602170 subsys=client_entities
extern "C" DECOMP_NOINLINE void AnimOverlay_CheckChanges_140602170(AnimOverlayOwner* self)
{
    int slot = 0;
    for (int64 off = 0xc8; off < 0xec; off += 0x0c)
    {
        self->m_changes[slot + 0].m_bChanged = DiffSlot(self, off, 0);
        self->m_changes[slot + 1].m_bChanged = DiffSlot(self, off, 1);
        self->m_changes[slot + 2].m_bChanged = DiffSlot(self, off, 2);
        slot += 3;
    }

    uint32 any = 0;
    for (int i = 0; i < self->m_nLayerCount; ++i)
    {
        uint32 c = self->m_changes[i].m_bChanged;
        if (c)
            any |= c;
    }
    if (any != 0)
        Overlay_OnChanged_1407D7E40(self, any);
}
} // namespace src_m0

// --- Merged from fc3_divide_proxy_bind.cpp ---
namespace src_m1 {
// Material proxy: divides srcVar1 components by srcVar2 components, guarding zero divisors.

namespace
{
struct IMaterial
{
    struct VTable
    {
        void* pad0[0x358 / 8];
        int (*GetInt)(IMaterial*, u16 handle);
        float (*GetFloat)(IMaterial*, u16 handle);
        void* pad1;
        void (*GetVec2)(IMaterial*, u16 handle, float* out);
        void (*GetVec3)(IMaterial*, u16 handle, float* out);
        void (*GetVec4)(IMaterial*, u16 handle, float* out);
    }* vtable;
};

struct CDivideProxy
{
    void* vtable;
    IMaterial* m_pMaterial; // +0x08
    byte pad_10[8];
    int m_nResultComp;      // +0x18
    int pad_1c;
    u16 m_hSrcVar1;         // +0x20
    u16 m_hSrcVar2;         // +0x22
    u32 m_nSrcVar1Type;     // +0x24
    u32 m_nSrcVar2Type;     // +0x28
};

extern "C" void SetProxyValue_1406E7A50(CDivideProxy* self, float val);
extern "C" void SetProxyVec_1406E7C30(CDivideProxy* self, float x, float y, float z, float w);
static FORCEINLINE void ReadVar(IMaterial* mat, u16 h, u32 type, float out[4])
{
    switch (type)
    {
    case 0:
    {
        float v = static_cast<float>(mat->vtable->GetInt(mat, h));
        out[0] = out[1] = out[2] = out[3] = v;
        break;
    }
    case 1:
    {
        float v = mat->vtable->GetFloat(mat, h);
        out[0] = out[1] = out[2] = out[3] = v;
        break;
    }
    case 2:
        mat->vtable->GetVec2(mat, h, out);
        out[2] = out[3] = 0.0f;
        break;
    case 3:
        mat->vtable->GetVec3(mat, h, out);
        out[3] = 0.0f;
        break;
    case 4:
        mat->vtable->GetVec4(mat, h, out);
        break;
    }
}
}

// @decomp va=0x1407078d0 symbol=CDivideProxy_OnBind_1407078D0 status=cleaned name=CDivideProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CDivideProxy_OnBind_1407078D0(CDivideProxy* self)
{
    float src1[4];
    float src2[4];
    ReadVar(self->m_pMaterial, self->m_hSrcVar1, self->m_nSrcVar1Type, src1);
    ReadVar(self->m_pMaterial, self->m_hSrcVar2, self->m_nSrcVar2Type, src2);

    for (int i = 0; i < 4; ++i)
    {
        float denom = src2[i] != 0.0f ? src2[i] : FLT_MIN;
        src1[i] /= denom;
    }

    if (self->m_nResultComp >= 0)
        SetProxyValue_1406E7A50(self, src1[0]);
    else
        SetProxyVec_1406E7C30(self, src1[0], src1[1], src1[2], src1[3]);
}
} // namespace src_m1

// --- Merged from fc3_msgchars_add.cpp ---
namespace src_m2 {
// Message chars panel: formats and inserts a timed text entry into the free list.

namespace
{
struct MessageNode
{
    MessageNode* m_pNext; // +0x00
    int m_nX;             // +0x08
    int m_nY;             // +0x0c
    byte m_clr[4];        // +0x10
    byte pad_14[4];
    char* m_pszText;      // +0x18
    u32 m_hFont;          // +0x20
    float m_flDieTime;    // +0x24
    int m_nId;            // +0x28
};

struct VGuiSurface
{
    struct VTable
    {
        void* pad[0x638 / 8];
        int (*GetTextWidth)(VGuiSurface*, u32 font, const char* text);
    }* vtable;
};

struct GlobalVars
{
    byte pad[0x10];
    float curtime;
};

struct CMessageCharsPanel
{
    struct VTable
    {
        void* pad[0x130 / 8];
        void (*SetVisible)(CMessageCharsPanel*, bool visible);
    }* vtable;
    byte pad_08[0x270];
    u32 m_hDefaultFont;     // +0x278
    byte pad_27c[0xc004];
    MessageNode* m_pActive; // +0xc280
    MessageNode* m_pFree;   // +0xc288
};

extern "C" u64* FormatOptions_1401B5A00();
extern "C" int V_vsnprintf_1411ABF48(u64 opts, char* buf, size_t maxLen, const char* fmt, void* locale, va_list args);
extern "C" void V_strncpy_1411BD6D0(char* dst, const char* src, size_t maxLen);
extern "C" GlobalVars* g_pGlobals_14171F448;
extern "C" VGuiSurface* g_pVGuiSurface_14D40B360;
}

// @decomp va=0x14074e430 symbol=CMessageCharsPanel_AddMessage_14074E430 status=cleaned name=CMessageCharsPanel::vfunc_239 subsys=client_entities
extern "C" DECOMP_NOINLINE int CMessageCharsPanel_AddMessage_14074E430(
    CMessageCharsPanel* self,
    float duration,
    u32 font,
    int x,
    int y,
    byte r,
    byte g,
    byte b,
    byte a,
    int id,
    const char* fmt,
    ...)
{
    char text[1024];
    va_list args;
    va_start(args, fmt);
    V_vsnprintf_1411ABF48(*FormatOptions_1401B5A00() | 1, text, sizeof(text), fmt, nullptr, args);
    va_end(args);
    text[1023] = '\0';

    MessageNode* node = self->m_pFree;
    if (node)
    {
        self->m_pFree = node->m_pNext;
        node->m_pNext = self->m_pActive;
        self->m_pActive = node;

        *reinterpret_cast<u64*>(&node->m_nX) = 0;
        node->m_nY = y;
        node->m_pszText = nullptr;
        node->m_hFont = 0;
        node->m_nX = x;
        node->m_clr[0] = r;
        node->m_clr[1] = g;
        node->m_clr[2] = b;
        node->m_clr[3] = a;
        node->m_nId = id;

        size_t len = strlen(text);
        char* dst = static_cast<char*>(MemAlloc_Get()->AllocImpl(len + 1));
        node->m_pszText = dst;
        V_strncpy_1411BD6D0(dst, text, sizeof(node->m_pszText));
        dst[sizeof(node->m_pszText) - 1] = '\0';

        if (duration != 0.0f)
            node->m_flDieTime = duration + g_pGlobals_14171F448->curtime;
        else
            node->m_flDieTime = 0.0f;

        self->vtable->SetVisible(self, true);

        if (!font)
            font = self->m_hDefaultFont;

        node->m_hFont = font;
        return x + g_pVGuiSurface_14D40B360->vtable->GetTextWidth(g_pVGuiSurface_14D40B360, font, text);
    }
    return x;
}
} // namespace src_m2

// --- Merged from zqce_get_fade_weight_89d640.cpp ---
namespace src_m3 {
// Client entity distance fade weight calculation.

static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

static __forceinline float FastCosf(float x)
{
    return _mm_cvtss_f32(FastSinCos(x));
}

static __forceinline float FastSinf(float x)
{
    __m128 sc = FastSinCos(x);
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

extern "C" float* g_Time_14171F448;


struct Fade
{
    byte pad[8];
    int flags;
    float endTime;
    float duration;
    float remaining;
};

// @decomp va=0x14089d640 symbol=GetFadeWeight_14089D640 status=cleaned name=sub_14089d640 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetFadeWeight_14089D640(const Fade* fade)
{
    float now = g_Time_14171F448[10];
    bool paused = fade->remaining > 0.0f;
    float time = paused ? fade->remaining : fade->endTime - now;
    if (now >= fade->endTime && !paused)
        return 0.0f;
    float weight = float((fade->flags >> 7) & 255) / 255.0f;
    if (time > fade->duration)
        return weight;
    return (1.0f - FastCosf(time / fade->duration * 3.14159274f)) * 0.5f * weight;
}
} // namespace src_m3

// --- Merged from zqce_particle_visibility.cpp ---
namespace src_m4 {
// Client particles: queries pixel visibility for a particle system.

namespace ClientParticleVisibility
{
struct Vector { float x, y, z; };
struct Visibility
{
    Vector position;
    float size, aspect, fade;
    bool valid, screenSpace, depth, enabled;
};
extern "C" float PixelVisibility_14064A2B0(void*, const Visibility*, void*);

// @decomp va=0x14083fd90 symbol=QueryPixelVisibility_14083FD90 status=cleaned name=C_ParticleSystemQuery::QueryPixelVisibility subsys=client_entities
extern "C" DECOMP_NOINLINE float QueryPixelVisibility_14083FD90(void*, void* handle, void* query, const Vector& position,
                                                              float size, bool screenSpace, bool depth)
{
    if (screenSpace)
        size /= 200.f;
    Visibility params;
    params.position.x = position.x;
    params.position.y = position.y;
    params.position.z = position.z;
    params.size = size;
    params.aspect = 1.f;
    params.fade = 0.0625f;
    params.valid = true;
    params.screenSpace = screenSpace;
    params.depth = depth;
    params.enabled = true;
    float visibility = PixelVisibility_14064A2B0(handle, &params, query);
    return visibility < 0.f ? 0.f : visibility;
}
}
} // namespace src_m4

// --- Merged from zqce_timer.cpp ---
namespace src_m5 {
// Client entities: resets a client timer record with a new key.

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[(crc & size_t(255)) ^ size_t(value)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer)
{
    size_t length = 8;
    u32 crc = ~u32(0);
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return ~crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return ~crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}

extern "C" int g_Reset_14D4D96E4;
struct ClientTimer
{
    byte pad[12];
    bool active;
    float phase;
    byte reserved[12];
    u64 key;
};

// @decomp va=0x14086d740 symbol=ResetClientTimer_14086D740 status=cleaned name=ResetClientTimer subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetClientTimer_14086D740(ClientTimer* timer, u64 key)
{
    timer->key = key;
    timer->active = false;
    u32 hash = HashKey(&key);
    g_Reset_14D4D96E4 = 0;
    timer->phase = float((hash % 60) * 0.2 / 60.0);
}
} // namespace src_m5

// --- Merged from zqce_vector_90d3c0.cpp ---
namespace src_m6 {
// Grow a vector of 76-byte client records.


struct VectorAllocatorClient76
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocatorClient76* g_pMemAlloc;
extern "C" VectorAllocatorClient76* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);
extern "C" const char g_OomMsg_59ad90[];

static FORCEINLINE VectorAllocatorClient76* MemAllocClient76()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageClient76
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)MemAllocClient76()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)MemAllocClient76()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorClient76
{
    UtlStorageClient76<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

// @decomp va=0x14090D3C0 symbol=Vector_AddTail76_90d3c0 status=cleaned name=sub_14090d3c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Vector_AddTail76_90d3c0(UtlVectorClient76<76>* __restrict self, s32 num)
{
    self->AddMultipleToTail(num);
}
} // namespace src_m6

// --- Merged from zqsclient_depth_sort.cpp ---
namespace src_m7 {
namespace
{
struct Point
{
    float x, y, z;

    FORCEINLINE void Copy(const Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct Record
{
    u64 key;
    float depth;
    Point position;
    int index, serial;
    byte flags;

    FORCEINLINE Record& operator=(const Record& other)
    {
        key = other.key;
        depth = other.depth;
        position.Copy(other.position);
        index = other.index;
        serial = other.serial;
        flags = other.flags;
        return *this;
    }
};

static FORCEINLINE void Exchange(Record& first, Record& second)
{
    const Record previous = second;
    second = first;
    first = previous;
}
}

// @decomp va=0x1409035e0 symbol=SortThreeDepthRecords_1409035E0 status=cleaned name=SortThreeDepthRecords subsys=client_entities
extern "C" DECOMP_NOINLINE void SortThreeDepthRecords_1409035E0(Record* a, Record* b, Record* c)
{
    if (a->depth > b->depth)
        Exchange(*a, *b);
    if (b->depth > c->depth)
    {
        Exchange(*b, *c);
        if (a->depth > b->depth)
            Exchange(*a, *b);
    }
}
} // namespace src_m7

// --- Merged from zqsl_gridvalue.cpp ---
namespace src_m8 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Setting
{
    byte pad[0x58];
    const char* text;
    u64 capacity;
    float number;
};
struct Variable
{
    void* methods;
    struct Slot { Setting* data; u64 extra; } slots[4];
};
struct String
{
    const char* data;
    u64 capacity, grow, length;
    FORCEINLINE const char* Get() const
    {
        const char* text = "";
        if (length)
            text = data;
        return text;
    }
};
struct Option { String label, value; u64 flags; };
struct Grid
{
    byte pad[0x150];
    Object* listeners[2];
    byte gap[0x4a8 - 0x160];
    int selected;
    byte pad2[0x518 - 0x4ac];
    Variable* variable;
    String name;
    byte player;
    byte padding[7];
    Option* options;
    u64 capacity, grow;
    int count;
};
extern "C" byte g_Empty_1423323C0[];
extern "C" int g_Slot_14D4DCF8C;
extern "C" Object* g_Engine_14D415040;
extern "C" double Number_1411B2F0C(const char*);
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" void Select_140948CB0(Grid*, int);
}

// @decomp va=0x1409495a0 symbol=GridReadValue_1409495A0 status=cleaned name=GridButton::ReadValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GridReadValue_1409495A0(Grid* self)
{
    auto* variable = self->variable;
    if (variable && variable->methods != g_Empty_1423323C0)
    {
        auto* data = variable->slots[g_Slot_14D4DCF8C].data;
        const char* text = data->text;
        float number = data->number;
        self->selected = 0;
        float best = FLT_MAX;
        for (int i = 0; i < self->count; ++i)
        {
            if (!strcmp(self->options[i].value.Get(), text))
            {
                self->selected = i;
                break;
            }
            float value = float(Number_1411B2F0C(self->options[i].value.Get()));
            if (number != 0 || value != 0)
            {
                float error = float(fabs(double(value - number)));
                if (error < best)
                {
                    best = error;
                    self->selected = i;
                }
            }
            else if (!number && !value && Find_14119E548(self->options[i].value.Get(), text))
            {
                best = 0;
                self->selected = i;
            }
        }
    }
    if (!self->name.length || _mm_cvtsi128_si64(_mm_cvtsi64_si128(self->name.length)) == 1 || Call<0x260, bool>(g_Engine_14D415040))
        return;
    auto* text = Call<0x310, const char*>(g_Engine_14D415040, self->player, self->name.Get(), true);
    if (!text)
        return Select_140948CB0(self, 0);
    for (int i = 0; i < self->count; ++i)
    {
        if (!strcmp(self->options[i].value.Get(), text))
        {
            if (self->selected != i)
            {
                self->selected = i;
                for (int j = 0; j < 2; ++j)
                    if (self->listeners[j])
                        Call<8, void>(self->listeners[j], 3);
            }
            return;
        }
    }
}
} // namespace src_m8

// --- Merged from zqsl_mixedtext.cpp ---
namespace src_m9 {
namespace
{
struct Color { float r, g, b; };
struct Node
{
    char text[256];
    int kind;
    Color color;
    Node* next;
};
struct Allocator
{
    struct Methods
    {
        void* pad;
        void* (*Allocate)(Allocator*, u64);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Init_140462930();
extern "C" void StrList_PushSlice(Node**, const char*, int, int);
extern "C" void PushButton_1409A2A70(Node**, const char*, int, int, void*);

}

// @decomp va=0x1409a2c30 symbol=ParseMixedText_1409A2C30 status=cleaned name=MixedFontMessage::ParseText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Node** ParseMixedText_1409A2C30(Node** head, const char* text, void* context, const char** args, int count)
{
    *head = nullptr;
    int length = int(strlen(text));
    if (length)
    {
        int end = length - 1;
        int arg = count - 1;
        int i = end;
        while (i >= 0)
        {
            int current = i;
            if (text[i] == ']')
            {
                StrList_PushSlice(head, text, i + 1, end);
                int last = --i;
                while (i >= 0 && text[i] != '[')
                    --i;
                if (i < 0)
                    return head;
                PushButton_1409A2A70(head, text, i + 1, last, context);
                end = i - 1;
                i = end;
            }
            else if (text[i] == '%')
            {
                int start = current;
                --i;
                if (text[start + 1] == 's' && unsigned(text[start + 2] - '0') <= 9)
                {
                    if (arg < 0)
                        return head;
                    const char* value = args[arg--];
                    auto n = strlen(value);
                    StrList_PushSlice(head, text, start + 3, end);
                    StrList_PushSlice(head, value, 0, int(n) - 1);
                    end = i;
                    continue;
                }
                else
                {
                    while (i >= 0 && text[i] != '%')
                        --i;
                    if (i < 0)
                        return head;
                    StrList_PushSlice(head, text, i, end);
                    end = i - 1;
                    i = end;
                }
            }
            else if (text[i] == '^')
            {
                int start = current + 1;
                float channels[4];
                channels[0] = 255.0f;
                channels[1] = 255.0f;
                channels[2] = 255.0f;
                for (int component = 0; component < 4; ++component)
                {
                    int high;
                    char highDigit = text[start];
                    if (highDigit >= '0' && highDigit <= '9')
                        high = highDigit - '0';
                    else if (highDigit >= 'A' && highDigit <= 'F')
                        high = highDigit - 'A' + 10;
                    else if (highDigit >= 'a' && highDigit <= 'f')
                        high = highDigit - 'a' + 10;
                    else
                        break;
                    channels[component] = float(high << 4);
                    ++start;
                    int low;
                    _ReadWriteBarrier();
                    char lowDigit = text[start];
                    if (lowDigit >= '0' && lowDigit <= '9')
                        low = lowDigit - '0';
                    else if (lowDigit >= 'A' && lowDigit <= 'F')
                        low = lowDigit - 'A' + 10;
                    else if (lowDigit >= 'a' && lowDigit <= 'f')
                        low = lowDigit - 'a' + 10;
                    else
                        break;
                    channels[component] += float(low);
                    ++start;
                }
                Color color{channels[0] / 255.0f, channels[1] / 255.0f, channels[2] / 255.0f};
                StrList_PushSlice(head, text, start, end);
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = Init_140462930();
                auto* node = static_cast<Node*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, sizeof(Node)));
                node->next = *head;
                *head = node;
                node->color = color;
                node->kind = 2;
                strncpy(node->text, "`", 2);
                node->text[1] = 0;
                end = --i;
            }
            else
                --i;
        }
        if (end >= 0)
            StrList_PushSlice(head, text, 0, end);
        return head;
    }
    return head;
}
} // namespace src_m9

// --- Merged from zqsl_poseentries.cpp ---
namespace src_m10 {
namespace
{
struct Text
{
    int line;
    float time, r, g, b;
    bool fixed;
};
struct Engine
{
    struct Methods
    {
        byte pad[0x658];
        void (*Print)(Engine*, Text*, const char*, ...);
    } *methods;
};
struct Variable { byte pad[0x68]; float value; };
struct Entry
{
    unsigned type : 2;
    float weight, age;
    byte pad[0xd8 - 12];
    char lines[4][256];
};
struct List
{
    int state, first;
    u64 unused;
    Entry* entries;
    u64 capacity, grow;
    int count;
};
extern "C" Variable *g_Time_14232FAB8, *g_Weight_14232FA18;
extern "C" Engine* g_Engine_14D415040;
FORCEINLINE float Ratio(float value, float max)
{
    float result;
    if (max > 0)
        result = value / max;
    else
        result = value > 0 ? 1.0f : 0.0f;
    _ReadWriteBarrier();
    return result;
}
}

// @decomp va=0x1409105e0 symbol=DrawEntries_1409105E0 status=cleaned name=CPoseDebuggerImpl::DrawEntries subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawEntries_1409105E0(List* list, int& line)
{
    Text text = {};
    _mm_storeu_ps(&text.time, _mm_setr_ps(-1,1,1,1));
    text.fixed = true;
    float time = g_Time_14232FAB8->value;
    float weight = g_Weight_14232FA18->value;
    for (int i = list->first; i < list->count; ++i)
    {
        auto& entry = list->entries[i];
        switch (entry.type & 3)
        {
        case 3:
            text.r = 1;
            text.g = 1;
            text.b = 1;
            if (entry.age > time)
                break;
        case 1:
            if (time > 0)
            {
                text.r = entry.age / time;
                text.g = 1;
                text.b = entry.age / time;
            }
            else
            {
                text.r = Ratio(entry.age, 0);
                text.g = 1;
                text.b = Ratio(entry.age, 0);
            }
            break;
        case 0:
        case 2:
            text.r = Ratio(entry.weight, weight);
            text.g = text.b = 0;
            break;
        }
        text.line = ++line;
        g_Engine_14D415040->methods->Print(g_Engine_14D415040, &text, "%s", entry.lines[0]);
        for (int j = 1; j < 4 && entry.lines[j][0]; ++j)
        {
            text.line = ++line;
            g_Engine_14D415040->methods->Print(g_Engine_14D415040, &text, "%s", entry.lines[j]);
        }
    }
    list->first = list->count;
}
} // namespace src_m10

// --- Merged from zqsl_pull.cpp ---
namespace src_m11 {
namespace
{
static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Engine
{
    struct Methods
    {
        byte pad[0x2b0];
        const char* (*GetOption)(Engine*, const char*);
    }* methods;
};
struct alignas(16) Entry
{
    char name[32];
    float values[4];
};
extern "C" Entry g_Classes_14D4E6FC0[];
extern "C" int g_Count_14D4EB6B8;
extern "C" bool g_Loaded_14D4E6F5B;
extern "C" Engine* g_Engine_14D415040;
extern "C" FileSystem* g_FS_14D40B390;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Copy_1401F9C10(char*, const char*, size_t);
extern "C" bool AllowOverrides_14083B680();
extern "C" bool SkipComment_14047DD40(Buffer*);
extern "C" double ParseNumber_1411B2848(const char*, char**);

static FORCEINLINE float Option(const char* name)
{
    const char* value = g_Engine_14D415040->methods->GetOption(g_Engine_14D415040, name);
    return (float)(value ? ParseNumber_1411B2848(value, nullptr) : -1.0);
}

static FORCEINLINE void CopyClass(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 32)
        {
            output[i - 1] = 0;
            char* last = output + 30;
            u32 continuation = 0;
            while ((static_cast<u8>(last[-static_cast<size_t>(continuation)]) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}

static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE bool CheckLine(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    ptrdiff_t pos = b->get;
    u64 end;
    _addcarry_u64(0, size, pos, &end);
    if (b->maxPut < (s64)end)
    {
        b->error |= 2;
        return false;
    }
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(pos - b->offset)) + size;
    if (pos < b->offset || b->capacity < (s64)offset)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, b->get, capacity, &base);
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos < b->offset || pos + 1 > b->capacity + b->offset)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

template<bool Direct>
static FORCEINLINE void ReadLineBytes(Buffer* b, void* output, ptrdiff_t size)
{
    if (size > 0 && CheckLine(b, size))
    {
        memcpy(output, (Direct ? b->data - b->offset : Cursor(b->data - b->offset)) + b->get, size);
        b->get += size;
    }
}

template<bool Direct = false>
static FORCEINLINE void GetLine(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
    {
        ReadLineBytes<Direct>(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        ReadLineBytes<Direct>(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE const byte* Step(const byte* p, u64 offset)
{
    u64 next;
    _addcarry_u64(0, reinterpret_cast<u64>(p), offset, &next);
    return reinterpret_cast<const byte*>(next);
}

template<bool Advance>
static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (Advance) lhs = Cursor(Step(lhs, 1));
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (Advance) lhs = Cursor(lhs);
            if (!Advance) rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[Advance ? 0 : 1];
        right = rhs[1];
        lhs = Cursor(Step(lhs, Advance ? 1 : 2));
        rhs = Step(rhs, 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (Advance) lhs = Cursor(lhs);
            if (!Advance) rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE void SkipSpaces(Buffer* b)
{
    if ((b->flags & 1) && !b->error)
    {
        while (CheckGet(b, 1))
        {
            int ch = Cursor(b->data - b->offset)[b->get];
            if (ch < 9 || (ch > 13 && ch != 32))
                break;
            ++b->get;
        }
    }
}
}

// @decomp va=0x1408e1150 symbol=LoadPullClasses_1408E1150 status=cleaned name=LoadPullClasses subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadPullClasses_1408E1150()
{
    Copy_1401F9C10(g_Classes_14D4E6FC0[0].name, "none", 32);
    _mm_store_ps(g_Classes_14D4E6FC0[0].values, _mm_setzero_ps());
    const char* filename = "cfg/aimassist/adspull_classes.txt";
    alignas(16) Buffer buffer;
    buffer.grow = 0;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    auto* methods = fs->table;
    g_Count_14D4EB6B8 = 1;
    if (!methods->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
        Error_140464C60("Couldn't load aimassist adspull classfile '%s'\n", filename);
    float preciseInner = Option("ads_precise_innerScale");
    float preciseOuter = Option("ads_precise_outerScale");
    float broadInner = Option("ads_broad_innerScale");
    float broadOuter = Option("ads_broad_outerScale");
    char line[260];
    for (;;)
    {
        do
        {
            SkipSpaces(&buffer);
        } while (SkipComment_14047DD40(&buffer));
        GetLine(&buffer, line, sizeof(line));

        if (!*line)
            break;

        char name[260];
        float a, b, c, d;
        if (Scan_1401DBD60(line, "\"%255[^\"]\" %f %f %f %f", name, &a, &b, &c, &d) != 5)
            Error_140464C60("Error parsing line in '%s': %s\n", filename, line);
        if (AllowOverrides_14083B680())
        {
            if (!strcmp(name, "broad"))
            {
                if (broadInner > -1) a = broadInner;
                if (broadOuter > -1) b = broadOuter;
            }
            else if (!strcmp(name, "precise"))
            {
                if (preciseInner > -1) a = preciseInner;
                if (preciseOuter > -1) b = preciseOuter;
            }
        }
        size_t length = strlen(name);
        if (length > 31)
            Error_140464C60("Classname '%s' is too long (%zu of %zu chars) for this entry in '%s': %s\n", name, length, size_t(31), filename, line);
        if (a < 0)
            Error_140464C60("Innerscale of '%.1f' is invalid for this entry in '%s': %s\n", a, filename, line);
        if (b < 0)
            Error_140464C60("Outerscale of '%.1f' is invalid for this entry in '%s': %s\n", b, filename, line);
        if (a > b)
            Error_140464C60("Innerscale of '%.1f' is larger than outerScale of '%.1f' for this entry in '%s': %s\n", a, b, filename, line);
        if (c < 0)
            Error_140464C60("Innerscale of '%.1f' is invalid for this entry in '%s': %s\n", c, filename, line);
        if (d < 0)
            Error_140464C60("Outerscale of '%.1f' is invalid for this entry in '%s': %s\n", d, filename, line);
        if (c > d)
            Error_140464C60("Innerscale of '%.1f' is larger than outerScale of '%.1f' for this entry in '%s': %s\n", c, d, filename, line);
        if (!CompareType<true>((const byte*)"none", (const byte*)name))
        {
            if (a != 0)
                Error_140464C60("Innerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", a, "none", filename, line);
            if (b != 0)
                Error_140464C60("Outerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", b, "none", filename, line);
            if (c != 0)
                Error_140464C60("Innerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", c, "none", filename, line);
            if (d != 0)
                Error_140464C60("Outerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", d, "none", filename, line);
            continue;
        }
        for (int i = 0; i < g_Count_14D4EB6B8; ++i)
            if (!CompareType<false>((const byte*)g_Classes_14D4E6FC0[i].name, (const byte*)name))
                Error_140464C60("File '%s' has duplicate entries for classname '%s'.", filename, name);
        Entry& entry = g_Classes_14D4E6FC0[g_Count_14D4EB6B8];
        CopyClass(entry.name, name);
        entry.values[0] = a;
        entry.values[1] = b;
        entry.values[2] = c;
        entry.values[3] = d;
        ++g_Count_14D4EB6B8;
    }
    g_Loaded_14D4E6F5B = true;
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}

struct CurvePoint
{
    int type;
    float x, y;
};
struct ResponseCurve
{
    int transform;
    int count;
    CurvePoint points[20];
};

// @decomp va=0x1405b18a0 symbol=LoadResponseCurve_1405B18A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadResponseCurve_1405B18A0(const char* filename, ResponseCurve* curve)
{
    curve->transform = 0;
    curve->count = 0;
    alignas(16) Buffer buffer;
    _mm_store_si128(reinterpret_cast<__m128i*>(&buffer.data), _mm_setzero_si128());
    buffer.grow = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    auto* methods = fs->table;
    bool success;
    if (!methods->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
        goto failed;
    char line[260];
    for (;;)
    {
        do
        {
            SkipSpaces(&buffer);
        } while (SkipComment_14047DD40(&buffer));
        GetLine<true>(&buffer, line, sizeof(line));
        if (!*line)
            break;

        byte transform[260];
        if (Scan_1401DBD60(line, "TRANSFORM: %255s", transform) == 1)
        {
            if (!CompareType<true>((const byte*)"linear", transform))
                curve->transform = 0;
            else if (!CompareType<true>((const byte*)"squared", transform))
                curve->transform = 1;
            else if (!CompareType<true>((const byte*)"cubed", transform))
                curve->transform = 2;
            else if (!CompareType<true>((const byte*)"quad", transform))
                curve->transform = 3;
            else
                goto failed;
            continue;
        }

        byte name[260];
        float x, y;
        if (Scan_1401DBD60(line, "%255s %f %f", name, &x, &y) != 3)
            goto failed;
        int type = 0;
        if (CompareType<true>((const byte*)"LINEAR", name) && !CompareType<true>((const byte*)"FLAT", name))
            type = 1;
        if (curve->count >= 20)
            goto failed;
        auto& point = curve->points[curve->count];
        point.type = type;
        point.x = x;
        point.y = y;
        if (point.x < 0 || point.x > 1 || point.y < 0 || point.y > 1)
            goto failed;
        if (curve->count > 0 && curve->points[curve->count - 1].x > point.x)
            goto failed;
        ++curve->count;
    }
    success = true;
    goto done;

failed:
    success = false;
    curve->count = 1;
    curve->transform = 0;
    curve->points[0].x = 1;
    curve->points[0].y = 1;
    curve->points[0].type = 0;
done:
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
    return success;
}
} // namespace src_m11

// --- Merged from zqsl_slidervalue.cpp ---
namespace src_m12 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Variable
{
    struct Slot { Object* data; u64 extra; };
    union { void* methods; Slot slots[4]; };
};
struct Slider
{
    byte pad[0x150];
    Object* listeners[2];
    byte gap[0x2d3 - 0x160];
    bool silent;
    byte gap2[0x2e8 - 0x2d4];
    Object* track;
    byte pad2[32];
    bool inverted;
    byte gap3[7];
    float minimum, maximum, value, step;
    bool snap;
    byte pad3[7];
    Variable* variable;
    u64 reserved;
    const char* name;
    u64 capacity, grow, length;
};
extern "C" byte empty_1423323C0[];
extern "C" int slot_14D4DCF8C;
extern "C" Object* g_Surface_14D40B3B0;
extern "C" Object* g_Engine_14D415040;
extern "C" size_t FormatCount_32(char*, const char*, ...);
extern "C" void SetFloat_140938730(void*, Object*, const char*, float);
extern "C" void Hud_SliderText_14094FF80(Slider*, float);
}

// @decomp va=0x14094dd90 symbol=SetSliderValue_14094DD90 status=cleaned name=HudSlider::SetValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetSliderValue_14094DD90(Slider* self, float value, bool force)
{
    if (self->snap && self->step != 0)
        value = float(int(value / self->step + 0.5)) * self->step;
    float maximum = self->maximum;
    float upper;
    if (value < maximum)
    {
        upper = value;
        _ReadWriteBarrier();
    }
    else
        upper = maximum;
    value = upper > self->minimum
        ? (value < maximum ? value : maximum) : self->minimum;
    if (!force)
    {
        if (value == self->value)
            return;
        if (!self->silent)
            Call<0x338, void>(g_Surface_14D40B3B0, "UI_Menu_Accept");
    }
    bool changed = self->value != value;
    if (changed)
    {
        if (!force && self->length && _mm_cvtsi128_si64(_mm_cvtsi64_si128(self->length)) != 1)
        {
            char text[32];
            FormatCount_32(text, "%f", value);
            const char* name = "";
            if (self->length) name = self->name;
            Call<0x278, void>(g_Engine_14D415040, name, text);
        }
        else
            self->value = value;
    }
    float progress = (self->value - self->minimum) / (self->maximum - self->minimum);
    if (self->inverted)
        progress = 1.0f - progress;
    if (self->track)
    {
        if (Call<0x630, bool>(self->track))
            Call<0x778, void>(self->track, progress);
        else if (Call<0x658, bool>(self->track))
            SetFloat_140938730(reinterpret_cast<byte*>(self->track) + 0x280, self->track, "progress", progress);
    }
    Variable* variable = self->variable;
    if (variable && variable->methods != empty_1423323C0)
        Call<0x10, void>(variable->slots[slot_14D4DCF8C].data, self->value);
    Hud_SliderText_14094FF80(self, progress);
    if (changed)
    {
        for (int i = 0; i < 2; ++i)
            if (self->listeners[i])
                Call<8, void>(self->listeners[i], 3);
    }
}
} // namespace src_m12

// --- Merged from zqsp_getvalue.cpp ---
namespace src_m13 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Variable
{
    const char* name;
    unsigned group;
    int type, index, timer;
    float low, high;
    byte tail[24];
};
struct Clock
{
    byte pad[16];
    float current;
};
extern "C" Clock* Globals_14171F448;
extern "C" Variable Variables_1685A01A0[];
extern "C" Object* Resolve_14088B0F0(void*, Variable*);
extern "C" float Evaluate_140889800(Variable*, int, int, float, float);
}

// @decomp va=0x14088b250 symbol=GetValue_14088B250 status=cleaned name=GetValue subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetValue_14088B250(void* self, int index, float* out)
{
    Variable* var = &Variables_1685A01A0[index];
    if (!var->name || var->group >= 5)
        return false;

    Object* obj = Resolve_14088B0F0(self, var);
    if (!obj)
        return false;

    switch (var->type)
    {
    case 0:
        *out = Call<0x748, bool>(obj, var->index) ? 1.f : 0.f;
        break;
    case 1:
    {
        int value = Call<0x750, u16>(obj, var->index);
        *out = float(unsigned(value) >= 512 ? int(value) - 1024 : int(value));
        break;
    }
    case 2:
        *out = float(Call<0x750, u16>(obj, var->index));
        break;
    case 3:
        *out = float(Call<0x758, unsigned>(obj, var->index));
        break;
    case 4:
    {
        int value = Call<0x750, u16>(obj, var->index);
        *out = var->low + (var->high - var->low) / 1023.f * value;
        break;
    }
    case 5:
    {
        float time = Call<0x760, float>(obj, var->timer);
        int end = Call<0x750, u16>(obj, var->index + 1);
        int start = Call<0x750, u16>(obj, var->index);
        float current = Globals_14171F448->current;
        *out = Evaluate_140889800(var, _mm_cvtsi128_si32(_mm_cvtsi32_si128(start)), end, time, current);
        break;
    }
    case 6:
        *out = Call<0x760, float>(obj, var->index);
        break;
    case 7:
        return false;
    }
    return true;
}
} // namespace src_m13

// --- Merged from zqsp_impactfx.cpp ---
namespace src_m14 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Vector { float x, y, z; };
struct Player { byte pad[0x3f0]; int team; };
struct Slot { Player* player; unsigned serial; byte pad[20]; };
struct Effect;
extern "C" void SetPoint_1406E83E0(Effect*, int, const Vector*, const Vector*, Object*);
extern "C" void SetControl_1405A8B20(Effect*, int, const Vector*);
union Handle { int value; struct { u16 index; volatile u16 serial; }; };
extern "C" Handle Handle_14172E9CC;
extern "C" Slot Entities_141F33F58[];
extern "C" bool Ready_14D474E09;
extern "C" void Prepare_14073B5D0();
extern "C" bool Friendly_14082D9C0(int, int);
extern "C" Vector Ally_1647B57A8;
extern "C" Vector Enemy_16453B168;
extern "C" Vector Neutral_16447F7D0;

static FORCEINLINE Player* Local()
{
    if (Handle_14172E9CC.value == -1)
        return nullptr;
    Slot& slot = Entities_141F33F58[Handle_14172E9CC.index];
    return slot.serial == Handle_14172E9CC.serial ? slot.player : nullptr;
}

static FORCEINLINE void Copy(Vector& target, const Vector& value)
{
    target.x = value.x;
    target.y = value.y;
    target.z = value.z;
}
}

// @decomp va=0x1406e85e0 symbol=SetupImpactEffect_1406E85E0 status=cleaned name=SetupImpactEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void SetupImpactEffect_1406E85E0(Effect* effect, Object* entity,
    const Vector* direction, const Vector* normal, const Vector* point, float scale)
{
    SetPoint_1406E83E0(effect, 0, point, normal, entity);
    float dot = normal->x * direction->x + normal->y * direction->y + normal->z * direction->z;
    float strength = dot * -2.f;
    Vector control{normal->x * strength + direction->x, normal->y * strength + direction->y,
                   normal->z * strength + direction->z};
    SetPoint_1406E83E0(effect, 1, point, &control, entity);
    control.x = direction->x * -1.f;
    control.y = direction->y * -1.f;
    control.z = direction->z * -1.f;
    SetPoint_1406E83E0(effect, 2, point, &control, entity);
    control.x = scale;
    control.y = scale;
    control.z = scale;
    SetControl_1405A8B20(effect, 3, &control);

    Vector color;
    if (!entity || !Call<0x88, bool>(entity, &color))
    {
        Player* player = Local();
        if (player && entity)
        {
            if (!Ready_14D474E09)
            {
                Prepare_14073B5D0();
                Ready_14D474E09 = true;
            }
            int team = Call<0x2c0, int>(entity);
            if (team >= 2)
            {
                if (Friendly_14082D9C0(team, player->team))
                    Copy(color, Ally_1647B57A8);
                else
                    Copy(color, Enemy_16453B168);
            }
            else
                Copy(color, Neutral_16447F7D0);
        }
        else
            Copy(color, Neutral_16447F7D0);
    }
    SetControl_1405A8B20(effect, 4, &color);
}
} // namespace src_m14

// --- Merged from zqsp_loadmovie.cpp ---
namespace src_m15 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Subtitles
{
    void** methods;
    byte pad[0x284 - 8];
    float time;
    byte spare[0x41c - 0x288];
    bool ready;
};
struct Movie
{
    byte pad[0x2d4];
    u16 handle;
    void* material;
    int height, width;
    byte data[0x40c - 0x2e8];
    char sound[64];
    float u, v, started;
    byte gap[0x474 - 0x458];
    bool loop;
    byte spare[2];
    bool centered, extra, playing, captions;
    int frame;
    Subtitles* subtitles;
};
struct Variable { byte pad[0x6c]; int value; };
struct Clock { double realtime; };
struct Display { byte pad[12]; float pixelAspect, correction; };
extern "C"
{
extern Object* Allocator_14D40B538;
extern Object* Player_14C119A68;
extern Object* Video_14D40B2F0;
extern Object* System_14D40B378;
extern Variable* Option_1422E01B8;
extern Variable* Subtitles_1422E0EE8;
extern Variable* Force_160695998;
extern Clock* Globals_14171F448;
Object* InitMemory_140462930();
int Format_14047CBE0(char*, int, const char*, ...);
int Width_1404C8C90(Movie*);
int Height_1404C8D40(Movie*);
Subtitles* Init_1407465E0(void*, Movie*, const char*, int, bool);
double Time_140466C00();
}

static FORCEINLINE int CaptionSetting()
{
    auto setting = _mm_cvtsi64_si128((s64)Subtitles_1422E0EE8);
    return reinterpret_cast<Variable*>(_mm_cvtsi128_si64(setting))->value;
}
}

// @decomp va=0x140750ff0 symbol=LoadMovie_140750FF0 status=cleaned name=MoviePanel::Load subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadMovie_140750FF0(Movie* self, const char* file)
{
    if (!file || !*file)
        return false;
    if (self->handle != 0xffff)
    {
        Call<0x48, void>(Player_14C119A68, self->handle);
        self->handle = 0xffff;
        self->material = nullptr;
    }

    int flags = (self->loop ? 1 : 0) | (self->sound[0] ? 8 : 0);
    if ((Option_1422E01B8->value && self->centered) || self->extra)
        flags |= 2;
    char name[260];
    Format_14047CBE0(name, 260, "VideoBIKMaterial%i", Call<0x200, int>(Video_14D40B2F0));
    self->handle = Call<0x40, u16>(Player_14C119A68, name, file, "GAME", flags);
    if (self->handle == 0xffff)
        return false;
    Object* player = Player_14C119A68;
    self->playing = true;
    self->frame = 0;
    int width, height;
    Call<0x130, void>(player, self->handle, &width, &height);
    Call<0x128, void>(Player_14C119A68, self->handle, &self->u, &self->v);
    void* texture = Call<0x120, void*>(Player_14C119A68, self->handle);
    Object* system = System_14D40B378;
    self->material = texture;
    Display* display = Call<0x1d8, Display*>(system);
    float screen = float(Width_1404C8C90(self)) / Height_1404C8D40(self) * display->pixelAspect;
    float movie = float(width) / height;
    int drawHeight;
    if (movie > screen)
    {
        self->width = Width_1404C8C90(self);
        drawHeight = int(Width_1404C8C90(self) / display->correction / movie);
        self->height = drawHeight;
    }
    else
    {
        self->width = screen > movie ? int(Height_1404C8D40(self) * movie * display->correction) : Width_1404C8C90(self);
        drawHeight = Height_1404C8D40(self);
        self->height = drawHeight;
    }

    if (!self->centered && (self->captions || CaptionSetting() || Force_160695998->value > 0))
    {
        if (self->subtitles)
            Call<0x128, void>(self->subtitles, 1);
        Object* allocator = Allocator_14D40B538;
        if (!allocator)
            Allocator_14D40B538 = allocator = InitMemory_140462930();
        void* memory = Call<8, void*>(allocator, sizeof(Subtitles));
        Subtitles* subtitles = memory ? Init_1407465E0(memory, self, file, drawHeight, self->captions) : nullptr;
        self->subtitles = subtitles;
        if (subtitles->ready)
            subtitles->time = float(Time_140466C00());
    }
    self->started = float(Globals_14171F448->realtime);
    return true;
}
} // namespace src_m15

// --- Merged from zqsp_moviepaint.cpp ---
namespace src_m16 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" Object* Manager_14D40B358;
extern "C" Object* Video_14D40B2F0;
struct Panel
{
    void** methods;
    byte pad[0x2e0 - 8];
    float u0, v0, u1, v1;
    int reserved;
    int width, height;
    byte spare;
    bool centered;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        auto** ops = m->methods;
        using SizeFn = void (*)(Object*, void*, int*, int*);
        reinterpret_cast<SizeFn>(ops[0x60 / 8])(m, Call<0, void*>(this), &w, &h);
    }

};
extern "C" void Update_14092C890(Panel*, u16);
extern "C" void Draw_14092CC40(void*, float, float, float, float, float, float, float, float);
extern "C" void Execute_1409507E0(void*);
struct Queue
{
    void* methods;
    byte* buffer;
    unsigned offset;
};
struct Command
{
    decltype(&Draw_14092CC40) fn;
    void* texture;
    float x0, y0, x1, y1, u0, v0, u1, v1;
};
extern "C" int (*Queued_14C1DF2F8)();
extern "C" Queue* (*Reserve_14C1DF318)(void (*)(void*), unsigned, int);
extern "C" void (*Commit_14C1DF328)(unsigned);
}

// @decomp va=0x14092cea0 symbol=PaintMovie_14092CEA0 status=cleaned name=PaintMovie subsys=client_entities
extern "C" DECOMP_NOINLINE bool PaintMovie_14092CEA0(Panel* self, u16 movie)
{
    if (movie == 0xffff)
        return false;
    if (self->u1 == 0.f || self->v1 == 0.f)
        Update_14092C890(self, movie);
    if (!Video_14D40B2F0)
        return false;
    if (Call<0x118, bool>(Video_14D40B2F0, movie) && !Call<0xe8, bool>(Video_14D40B2F0, movie))
        return false;
    if (Video_14D40B2F0)
    {
        int y = 0;
        int w1, h1, w2, h2;
        self->GetSize(w1, h1);
        int width = w1;
        self->GetSize(w2, h2);
        int height = h2;
        if (self->centered && (self->width != width || self->height != height))
        {
            y = (height - self->height) / 2;
            Call<0x70, void>(Surface_14D40B3B0, 0, 0, 0, 255);
            Call<0x80, void>(Surface_14D40B3B0, 0, 0, width, height);
        }

        void* texture = Call<0x120, void*>(Video_14D40B2F0, movie);
        float x0 = 0.f;
        float x1 = float(self->width - 1);
        float y0 = float(y);
        float y1 = float(y + self->height - 1);
        float u0 = self->u0, v0 = self->v0;
        float u1 = self->u1 - 1.f / width, v1 = self->v1 - 1.f / height;
        if (Queued_14C1DF2F8())
        {
            Queue* queue = Reserve_14C1DF318(Execute_1409507E0, sizeof(Command), 7);
            Command* cmd = reinterpret_cast<Command*>(queue->buffer + queue->offset);
            cmd->fn = Draw_14092CC40;
            cmd->texture = texture;
            cmd->x0 = x0;
            cmd->y0 = y0;
            cmd->x1 = x1;
            cmd->y1 = y1;
            cmd->u0 = u0;
            cmd->v0 = v0;
            cmd->u1 = u1;
            cmd->v1 = v1;
            Commit_14C1DF328(sizeof(Command));
        }
        else
            Draw_14092CC40(texture, x0, y0, x1, y1, u0, v0, u1, v1);
        return true;
    }
    return false;
}
} // namespace src_m16

// --- Merged from zqsp_rumble.cpp ---
namespace src_m17 {
// Client entities: initializes the table of controller rumble waveform patterns.

namespace ClientRumble
{
struct Wave
{
    float frequency, scale;
    bool first;
    float high, low;

    FORCEINLINE Wave(bool left, float level, float rate = 1.0f)
        : frequency(rate), scale(1.0f), first(left), high(level), low(0.0f) {}
};

struct Pattern
{
    float first[30], second[30];
    int count;
};

extern "C" Pattern Patterns_16447AE5C[29];
extern "C" bool Initialized_16447CA04;

struct Motor
{
    byte reserved[8];
    int state;
    bool active;
    byte pad[7];
};
extern "C" Motor Motors_16447AE20[3];

static DECOMP_NOINLINE void FillChannels_1406C6290(Pattern* output, const Wave& wave)
{
    for (int i = 0; i < 30; ++i)
    {
        if (wave.first)
            output->first[i] = wave.high;
        else
            output->second[i] = wave.high;
    }
}
extern "C" void BuildSquareWave_1406C60B0(Pattern*, const Wave&);
static DECOMP_NOINLINE void BuildSawtooth_1406C5E80(Pattern* output, const Wave& wave)
{
    int period = int(30.0f / wave.frequency);
    float step = (wave.high - wave.low) / period;
    float value = wave.low;
    for (int i = 0; i < 30; ++i)
    {
        if (wave.first)
            output->first[i] = value;
        else
            output->second[i] = value;
        value += step;
        if (value > wave.high)
            value = wave.low;
    }
}

extern "C" void FadeChannels_1406C5CE0(Pattern*);
}
using namespace ClientRumble;

// @decomp va=0x1406c65a0 symbol=InitRumblePatterns status=cleaned name=InitRumblePatterns subsys=client_entities
extern "C" DECOMP_NOINLINE void InitRumblePatterns()
{
    Initialized_16447CA04 = true;
    for (int i = 0; i < 3; ++i)
    {
        Motors_16447AE20[i].active = false;
        Motors_16447AE20[i].state = 0;
    }
    auto& patterns = Patterns_16447AE5C;
    for (int i = 0; i < 29; ++i)
        patterns[i].count = 30;

    FillChannels_1406C6290(&patterns[11], Wave(false, 0.15f));
    FillChannels_1406C6290(&patterns[1], Wave(false, 0.6f));
    patterns[1].count = 1;

    FillChannels_1406C6290(&patterns[3], Wave(true, 0.1f));
    FillChannels_1406C6290(&patterns[3], Wave(false, 0.3f));
    patterns[3].count = 1;

    FillChannels_1406C6290(&patterns[4], Wave(true, 0.5f));
    FillChannels_1406C6290(&patterns[4], Wave(false, 0.3f));
    patterns[4].count = 1;

    FillChannels_1406C6290(&patterns[7], Wave(true, 0.5f));
    for (int i = 0; i < 5; ++i)
        patterns[7].first[i] *= i * 0.2f;
    FillChannels_1406C6290(&patterns[7], Wave(false, 0.7f));
    patterns[7].count = 7;

    for (int i = 0; i < 5; ++i)
        patterns[7].second[i] *= i * 0.2f;
    FillChannels_1406C6290(&patterns[2], Wave(true, 0.75f));
    FillChannels_1406C6290(&patterns[2], Wave(false, 0.75f));
    patterns[2].count = 2;

    FillChannels_1406C6290(&patterns[5], Wave(true, 0.7f));
    FillChannels_1406C6290(&patterns[5], Wave(false, 0.7f));
    patterns[5].count = 3;

    FillChannels_1406C6290(&patterns[6], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[6], Wave(false, 1.0f));
    patterns[6].count = 3;

    FillChannels_1406C6290(&patterns[8], Wave(false, 0.3f));
    FadeChannels_1406C5CE0(&patterns[8]);
    patterns[8].count = 6;

    FillChannels_1406C6290(&patterns[20], Wave(false, 0.25f));
    patterns[20].count = 4;

    FillChannels_1406C6290(&patterns[22], Wave(true, 0.2f));
    BuildSquareWave_1406C60B0(&patterns[22], Wave(false, 0.25f, 6.0f));
    FillChannels_1406C6290(&patterns[9], Wave(false, 0.35f));
    FadeChannels_1406C5CE0(&patterns[9]);
    patterns[9].count = 4;

    FillChannels_1406C6290(&patterns[10], Wave(false, 0.4f));
    BuildSawtooth_1406C5E80(&patterns[10], Wave(true, 0.5f, 12.0f));
    FillChannels_1406C6290(&patterns[12], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[13], Wave(false, 1.0f));
    FillChannels_1406C6290(&patterns[14], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[14], Wave(false, 1.0f));
    FillChannels_1406C6290(&patterns[18], Wave(false, 0.5f));
    FillChannels_1406C6290(&patterns[18], Wave(true, 0.5f));
    patterns[18].count = 3;

    FillChannels_1406C6290(&patterns[19], Wave(false, 0.3f));
    FillChannels_1406C6290(&patterns[19], Wave(true, 0.3f));
    patterns[19].count = 2;

    FillChannels_1406C6290(&patterns[25], Wave(true, 0.3f));
    patterns[25].count = 2;

    FillChannels_1406C6290(&patterns[26], Wave(false, 0.3f));
    patterns[26].count = 2;

    FillChannels_1406C6290(&patterns[28], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[28], Wave(false, 1.0f));
    BuildSquareWave_1406C60B0(&patterns[27], Wave(true, 0.25f, 4.0f));
    BuildSquareWave_1406C60B0(&patterns[27], Wave(false, 0.25f, 4.0f));
    patterns[27].count = 6;
}
} // namespace src_m17

// --- Merged from zqui_draw_pips.cpp ---
namespace src_m18 {
// Client UI: draws loading progress pips with optional partial fill.

namespace
{
struct Rect
{
    int left, top, right, bottom;
    float uv[4];
    int texture;
    float angle;
};
struct Color { byte r, g, b, a; };
struct Surface
{
    struct Methods
    {
        void* slots[13];
        void (*SetColor)(Surface*, Color);
        void* pad[29];
        void (*SetTexture)(Surface*, int);
        void* pad2[138];
        void (*DrawRect)(Surface*, Rect*);
    }* methods;
};
struct LoadingProgress
{
    byte reserved[0x768];
    int texture;
    int unused;
    float fraction;
    byte pad[0x5c];
    int x, y, count, spacing, width, height;
};
struct Variable
{
    byte reserved[0x6c];
    int value;
};
extern "C" Variable* g_AllowPartial_1423328C8;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x14094cfc0 symbol=DrawProgress_14094CFC0 status=cleaned name=DrawProgress subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DrawProgress_14094CFC0(LoadingProgress* self)
{
    float value = self->fraction;
    float progress = value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
    if (progress >= 0.97f && !g_AllowPartial_1423328C8->value)
        progress = 1;
    g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, self->texture);
    Rect rect;
    rect.top = self->y;
    rect.bottom = self->y + self->height;
    rect.uv[0] = rect.uv[1] = 0;
    rect.uv[2] = rect.uv[3] = 1;
    rect.texture = -1;
    rect.angle = 0;
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, Color{255, 255, 255, 255});
    int x = self->x;
    for (int i = 0; i < self->count; ++i)
    {
        rect.left = x;
        rect.right = x + self->width;
        rect.uv[0] = 0;
        rect.uv[2] = 0.5f;
        g_Surface_14D40B3B0->methods->DrawRect(g_Surface_14D40B3B0, &rect);
        x += self->spacing + self->width;
    }
    int filled = int(self->count * progress);
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, Color{255, 255, 255, 255});
    x = self->x;
    for (int i = 0; i < filled; ++i)
    {
        rect.left = x;
        rect.right = x + self->width;
        rect.uv[0] = 0.5f;
        rect.uv[2] = 1;
        g_Surface_14D40B3B0->methods->DrawRect(g_Surface_14D40B3B0, &rect);
        x += self->spacing + self->width;
    }
}
} // namespace src_m18

// --- Merged from zqui_hud_drawcell.cpp ---
namespace src_m19 {
namespace
{
struct Setting { byte pad[0x68]; float value; };
struct Globals { byte pad[16]; float time; };
struct Offset { float x, y; };
struct Panel
{
    byte pad[0x1490];
    float amounts[5];
    float alpha[5];
    bool fixedAlpha[5];
    byte gap[3];
    float size[5];
    bool fixedSize[5];
    byte spare[3];
    Offset offsets[5];
};
extern "C" Setting* duration_142334F88;
extern "C" Setting* pulse_142336888;
extern "C" Setting* expand_1423363F8;
extern "C" Setting* boost_142334B48;
extern "C" Globals* globals_14171F448;
extern "C" float Pow_1411C57C0(float, float);
extern "C" void Draw_1409682C0(void*, int, int, float, float, float, float);
static FORCEINLINE float Clamp(float n)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(n), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}
}

// @decomp va=0x1409683E0 symbol=Hud_DrawCell_1409683E0 status=cleaned name=HudPanel::DrawCell subsys=hud_and_rui
extern "C" void Hud_DrawCell_1409683E0(void* target, Panel* self, int index, int column, int row, float start, float progress, float delay, float weight, float base)
{
    float alpha = Clamp(progress * 5.0f) * weight;
    if (self->fixedAlpha[index])
        alpha = self->alpha[index];
    double left = 1.0 - progress;
    int dx = 1 - column;
    int dy = 2 - row;
    double amount = left >= 0.0 ? left > 1.0 ? 1.0 : left : 0.0;
    float curve = Pow_1411C57C0(float(amount), 6.0f);
    float x = float(dx * curve * 0.5 + 0.5) + self->offsets[index].x;
    float y = float(dy * curve * 0.5 + 0.5) + self->offsets[index].y;
    float remaining = duration_142334F88->value - delay + start - globals_14171F448->time;
    float size = float(Clamp(remaining) * pulse_142336888->value + expand_1423363F8->value * left);
    size += Clamp(self->amounts[index] / 1000.0f) * boost_142334B48->value;
    size += base;
    if (self->fixedSize[index])
        size = self->size[index];
    Draw_1409682C0(target, column, row, 1.0f - alpha, size, x, y);
}
} // namespace src_m19

// --- Merged from zqui_hud_scale.cpp ---
namespace src_m20 {
namespace
{
struct Vector3 { float x, y, z; };
struct Range { float start, end; };
struct Element
{
    byte pad[0x40];
    Element* parent;
    byte gap[0x60];
    unsigned flags;
    byte reserved[20];
    Range cone, focus, distance;
    Range coneScale, focusScale, distanceScale;
    byte spare[44];
    bool spatial;
};
extern "C" void Origin_140983DB0(Element*, Vector3*);
static FORCEINLINE float Lerp(const Range& range, float t)
{
    return range.start + (range.end - range.start) * t;
}
static FORCEINLINE float Square(float n) { return n * n; }
}

// @decomp va=0x140984160 symbol=Hud_Scale_140984160 status=cleaned name=HudElement::ComputeScale subsys=hud_and_rui
extern "C" float Hud_Scale_140984160(Element* self, const Vector3* eye, const Vector3* forward, float blend)
{
    if (!self->spatial && (!self->parent || !self->parent->spatial))
        return Lerp(self->coneScale, 1.0f - blend);

    Vector3 pos;
    Origin_140983DB0(self, &pos);
    float x = pos.x - eye->x, y = pos.y - eye->y, z = pos.z - eye->z;
    float dot = y * forward->y + x * forward->x + z * forward->z;
    float lengthSquared = y * y + x * x + z * z;
    float cosineSquared = dot * dot / lengthSquared;
    float scale = 1.0f;
    if (self->flags & 2)
    {
        float t = 1.0f;
        if (blend != 0.0f)
        {
            float low = Square(self->cone.start), high = Square(self->cone.end);
            if (cosineSquared > low && dot > 0.0f)
            {
                t = high > cosineSquared ? (cosineSquared - high) / (low - high) : 0.0f;
                t = t * blend + (1.0f - blend);
            }
            scale = Lerp(self->coneScale, t);
        }
    }
    if (self->flags & 4)
    {
        float t = 1.0f;
        float low = Square(self->focus.start), high = Square(self->focus.end);
        if (cosineSquared > low && dot > 0.0f)
        {
            if (high > cosineSquared)
                t = (cosineSquared - low) / (high - low);
        }
        else
            t = 0.0f;
        scale *= Lerp(self->focusScale, t);
    }
    if (self->flags & 8)
    {
        float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared)));
        float a = self->distance.start, b = self->distance.end;
        float fade;
        float end = self->distanceScale.end;
        float start = self->distanceScale.start;
        if (a == b)
            fade = distance - b >= 0 ? end : start;
        else
        {
            float fraction = (distance - a) / (b - a);
            fade = Lerp({start, end}, _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps()), _mm_set_ss(1.0f))));
        }
        scale *= fade;
    }
    return scale;
}
} // namespace src_m20

// --- Merged from zqui_hud_timer.cpp ---
namespace src_m21 {
namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    const char* arg = *args;
    SetText_1404FEE10(label->text, token, &arg, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Clock {
    byte pad[16];
    float now;
};
extern "C" Clock* clock_14171F448;
extern "C" __declspec(noalias) float Floor_141201848(float);
struct String;
extern "C" void Grow_1401C8320(String*, s64);
struct String {
    char* data;
    s64 capacity, grow, length;
    FORCEINLINE const char* Get()
    {
        if (!length)
        {
            length = 1;
            _ReadWriteBarrier();
            if (capacity < 1)
                Grow_1401C8320(this, 1 - capacity);
            if (capacity < 1)
                length = capacity;
            data[0] = 0;
        }
        return data;
    }
};
struct Hud {
    byte pad[32];
    Label* label;
    byte space[8];
    String token;
    float start, end, from, to, last;
};
static FORCEINLINE float Remap(float t, float start, float end, float from, float to)
{
    if (start == end)
        return t - end >= 0 ? to : from;
    float f = (t - start) / (end - start);
    f = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(f), _mm_setzero_ps()), _mm_set_ss(1)));
    return from + (to - from) * f;
}
}

// @decomp va=0x1409729a0 symbol=Hud_Timer_1409729A0 status=cleaned name=HudAutoText::UpdateTimer subsys=hud_and_rui
extern "C" void Hud_Timer_1409729A0(Hud* self)
{
    float value = Remap(clock_14171F448->now, self->start, self->end, self->from, self->to);
    value = Floor_141201848(value * 10 + 0.5f) / 10;
    if (self->last == FLT_MAX || value != self->last)
    {
        auto token = self->token.Get();
        char text[32];
        Format_14047CBE0(text, sizeof(text), "%.1f", value);
        const char* arg = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)text)));
        Update(self->label, token, &arg, 1);
        self->last = value;
    }
}
} // namespace src_m21
