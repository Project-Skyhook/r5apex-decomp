// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

// Server rope key values and entity change notifications.
struct RopeEntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" RopeEntityList* g_Global_14D4EC368;
extern "C" u8 g_Global_1657893A8[];

extern "C" int sub_140466D30(const char* a, const char* b);
extern "C" const char* sub_14047BDA0(void* pool, const char* str);
extern "C" bool sub_1408DDC70(const char* fmt, ...);
extern "C" bool sub_140B5B2E0(u8* self, const char* key, const char* value);
extern "C" void sub_140D00790(u8* self);
extern "C" int sub_1411ADD80(const char* str);
extern "C" double sub_1411B2F0C(const char* str);

namespace
{
static DECOMP_NOINLINE const char* GetFileExtension_1403407C0(const char* path)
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
    return ext ? ext : p;
}

struct CRopeKeyframeLayout
{
    u8 pad0[0x58];
    short m_nEdictIndex; // 0x58
    u8 pad5A[0x230 - 0x5A];
    unsigned int m_iEFlags; // 0x230
    u8 pad234[0x450 - 0x234];
    Vector m_vecAbsOrigin; // 0x450
    u8 pad45C[0xB10 - 0x45C];
    int m_RopeFlags; // 0xB10
    u8 padB14[0xB2C - 0xB14];
    int m_nSegments; // 0xB2C
    u8 padB30[0xB38 - 0xB30];
    const char* m_iszMaterialName; // 0xB38
    u8 padB40[0xB5C - 0xB40];
    int m_fLockedPoints; // 0xB5C
    u8 padB60[0xB70 - 0xB60];
    float m_ropeZiplineAutoDetachDistance; // 0xB70
    bool m_ziplineSagEnable; // 0xB74
    u8 padB75[0xB78 - 0xB75];
    float m_ziplineSagHeight; // 0xB78
};

static FORCEINLINE void NetworkStateChanged(CRopeKeyframeLayout* self)
{
    short slot = self->m_nEdictIndex;
    if (slot != -1)
        _InterlockedOr16(g_Global_14D4EC368->flags + slot + 32, 0x200);
}

template <typename T>
static FORCEINLINE void SetNetworkVar(CRopeKeyframeLayout* self, T& field, T val)
{
    if (field != val)
    {
        NetworkStateChanged(self);
        field = val;
    }
}

static FORCEINLINE void SetRopeFlags(CRopeKeyframeLayout* self, int cur, int next)
{
    if (cur != next)
    {
        NetworkStateChanged(self);
        self->m_RopeFlags = next;
    }
}

static FORCEINLINE const char* AllocPooledString(const char* str)
{
    if (str && *str)
    {
        const char* pooled = sub_14047BDA0(g_Global_1657893A8, str);
        if (pooled && *pooled)
            return pooled;
    }
    return nullptr;
}

extern "C" const char kCableMaterial_1414016E8[]; // cable/cable

static FORCEINLINE const char* MakePooledLiteral(const char* s)
{
    return (s && *s) ? s : nullptr;
}

static FORCEINLINE const Vector& GetAbsOrigin(CRopeKeyframeLayout* self)
{
    if (static_cast<u8>(self->m_iEFlags >> 11) & 1)
        sub_140D00790(reinterpret_cast<u8*>(self));
    return self->m_vecAbsOrigin;
}

static FORCEINLINE void V_strncpy_utf8(char* dest, const char* src, int maxLen)
{
    size_t i = 0;
    char current = *src;
    *dest = current;
    if (current)
    {
        const size_t delta = reinterpret_cast<size_t>(src) - reinterpret_cast<size_t>(dest);
        do
        {
            if (++i == static_cast<size_t>(maxLen))
            {
                dest[maxLen - 1] = 0;
                char* last = dest + maxLen - 2;
                u32 count = 0;
                while ((static_cast<u8>(*(last - count)) & 0xC0) == 0x80)
                    ++count;
                char* lead = last - count;
                if (count != ((0xE5000000u >> ((static_cast<u8>(*lead) >> 3) & 0x1E)) & 3))
                    *lead = 0;
                break;
            }
            char* out = dest + i;
            current = *reinterpret_cast<const char*>(reinterpret_cast<size_t>(PointerOps::ThroughSimd(out)) + delta);
            *PointerOps::ThroughSimd(out) = current;
        } while (current);
    }
}
}

// @decomp va=0x140e05630 symbol=CRopeKeyframe_KeyValue_140E05630 status=cleaned name=CRopeKeyframe::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CRopeKeyframe_KeyValue_140E05630(u8* selfPtr, const char* key, const char* value)
{
    CRopeKeyframeLayout* self = reinterpret_cast<CRopeKeyframeLayout*>(selfPtr);
    if (!sub_140466D30(key, "Subdiv") && sub_1411ADD80(value) > 15)
    {
        sub_1408DDC70(
            "RopeKeyframe at (%g %g %g) has Subdiv %s which is greater than 15.",
            (double)GetAbsOrigin(self).x,
            (double)GetAbsOrigin(self).y,
            (double)GetAbsOrigin(self).z,
            value);
        return false;
    }

    if (!sub_140466D30(key, "Breakable"))
    {
        if (sub_1411ADD80(value) == 1)
        {
            int cur = self->m_RopeFlags;
            SetRopeFlags(self, cur, cur | 0x10);
        }
    }
    else if (!sub_140466D30(key, "Collide"))
    {
        if (sub_1411ADD80(value) == 1)
        {
            int cur = self->m_RopeFlags;
            SetRopeFlags(self, cur, cur | 0x4);
        }
    }
    else if (!sub_140466D30(key, "Barbed"))
    {
        if (sub_1411ADD80(value) == 1)
        {
            int cur = self->m_RopeFlags;
            SetRopeFlags(self, cur, cur | 0x2);
        }
    }
    else if (!sub_140466D30(key, "UseWind"))
    {
        if (sub_1411ADD80(value) == 1)
        {
            int cur = self->m_RopeFlags;
            SetRopeFlags(self, cur, cur | 0x20);
        }
    }
    else if (!sub_140466D30(key, "Dangling"))
    {
        if (sub_1411ADD80(value) == 1)
        {
            int cur = self->m_fLockedPoints;
            int next = cur & ~2;
            if (cur != next)
            {
                NetworkStateChanged(self);
                self->m_fLockedPoints = next;
            }
        }
        return true;
    }
    else if (!sub_140466D30(key, "Type"))
    {
        int type = sub_1411ADD80(value);
        if (type == 0)
            SetNetworkVar(self, self->m_nSegments, 15);
        else if (type == 1)
            SetNetworkVar(self, self->m_nSegments, 4);
        else
            SetNetworkVar(self, self->m_nSegments, 2);
    }
    else if (!sub_140466D30(key, "RopeShader"))
    {
        self->m_iszMaterialName = MakePooledLiteral(kCableMaterial_1414016E8);
    }
    else if (!sub_140466D30(key, "RopeMaterial"))
    {
        // Material keys use UTF-8 asset paths shorter than the 512-byte path buffer.
        char buf[512];
        const char* name = value;
        const char* ext = GetFileExtension_1403407C0(value);
        if (*ext)
        {
            V_strncpy_utf8(buf, value, sizeof(buf));
            buf[ext - value] = '\0';
            name = buf;
        }
        self->m_iszMaterialName = AllocPooledString(name);
    }
    else if (!sub_140466D30(key, "Zipline"))
    {
        if (sub_1411ADD80(value) == 0)
        {
            const int cur = static_cast<volatile CRopeKeyframeLayout*>(self)->m_RopeFlags;
            SetRopeFlags(self, cur, cur & ~0x400);
        }
        else
        {
            const int cur = static_cast<volatile CRopeKeyframeLayout*>(self)->m_RopeFlags;
            SetRopeFlags(self, cur, cur | 0xC00);
        }
    }
    else if (!sub_140466D30(key, "ZiplineAutoDetachDistance"))
    {
        SetNetworkVar(self, self->m_ropeZiplineAutoDetachDistance, (float)sub_1411ADD80(value));
    }
    else if (!sub_140466D30(key, "ZiplineSagEnable"))
    {
        SetNetworkVar(self, self->m_ziplineSagEnable, sub_1411ADD80(value) != 0);
    }
    else if (!sub_140466D30(key, "ZiplineSagHeight"))
    {
        SetNetworkVar(self, self->m_ziplineSagHeight, (float)sub_1411B2F0C(value));
    }

    return sub_140B5B2E0(selfPtr, key, value);
}
