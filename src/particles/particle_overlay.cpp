// @decomp-ltcg
// Source Engine particles: ParticleOverlay_Run (debug particle overlay)
#include "tier0/platform.h"
#include "tier1/stricmp.h"
#include "mathlib/vector.h"
#include <cstdlib>
#include <cstring>
#include <xmmintrin.h>
#include <intrin.h>

namespace
{
constexpr int FCVAR_NEVER_AS_STRING = 0x1000;
constexpr int MAX_DETAILED_PARTICLES = 1024;
constexpr float kMinDuration = 0.001f;
constexpr float kAxisLength = 4.0f;
constexpr float kAxisDuration = 0.05f;
constexpr float kCrossSize = 2.0f;
constexpr float kOverlayStartX = 0.05f;
constexpr float kOverlayStartY = 0.06f;
constexpr float kOverlayLineStep = 0.015f;
constexpr float kOverlayTotalY = kOverlayStartY - kOverlayLineStep;
constexpr float kLimitWarnY = 0.04f;

struct IMemAllocVtbl
{
    void* pad0;
    void* (*Alloc)(void* self, size_t size);
    void* pad2;
    void* (*Realloc)(void* self, void* mem, size_t size);
    void* pad4;
    void (*Free)(void* self, void* mem);
};

struct MemAllocInstance
{
    IMemAllocVtbl* vtbl;
};

struct ConVar
{
    u8 pad00[0x38];
    int m_nFlags;          // 0x38
    u8 pad3C[0x0C];
    ConVar* m_pParent;     // 0x48
    u8 pad50[0x08];
    const char* m_pszVal;  // 0x58
    u8 pad60[0x0C];
    int m_nValue;          // 0x6C

    DECOMP_FORCEINLINE const char* GetString() const
    {
        if (m_nFlags & FCVAR_NEVER_AS_STRING)
            return "FCVAR_NEVER_AS_STRING";
        const char* s = m_pParent->m_pszVal;
        return s ? s : "";
    }

    DECOMP_FORCEINLINE int GetInt() const
    {
        return m_pParent->m_nValue;
    }
};

struct IDebugOverlayVtbl
{
    void* pad[5];
    void (*AddLineOverlay)(void* self, const Vector& origin, const Vector& dest, int r, int g, int b, bool noDepthTest, float duration); // +0x28
    void* pad6[3];
    void (*AddTextOverlay)(void* self, const Vector& origin, float duration, const char* fmt, ...); // +0x48
    void* pad10;
    void (*AddScreenTextOverlay)(void* self, float x, float y, float duration, int r, int g, int b, int a, const char* text, int flags); // +0x58
};

struct IDebugOverlay
{
    IDebugOverlayVtbl* vtbl;
};

struct CGlobalVarsBase
{
    u8 pad00[0x30];
    float m_flFrameTime; // 0x30
};

struct CParticleSystemMgrEntry
{
    int m_nActiveParticles;
    int pad04;
};

struct CParticleSystemMgr
{
    u8 pad00[0x88];
    CParticleSystemMgrEntry* m_pPool; // 0x88
};

struct CParticleMgrGlobals
{
    u8 pad00[0x250];
    float m_flSimTime; // 0x250
};

struct CChildDef
{
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void* GetDef() = 0; // +0x18
};

struct CParticleSystemDefinition
{
    u8 pad00[0x20];
    u64 m_nControlPointMask;  // 0x20
    u8 pad28[0xFC];
    int m_nDebugCP;           // 0x124, control point index in the 64-bit mask
    u8 pad128[0xB1];
    u8 m_bUseSharedPool;      // 0x1D9
    u8 pad1DA[0x0E];
    const char* m_pszName;    // 0x1E8
    u8 pad1F0[0x10];
    u64 m_nNameLen;           // 0x200
    u8 pad208[0xA0];
    CChildDef** m_pChildren;  // 0x2A8
    u8 pad2B0[0x10];
    int m_nNumChildren;       // 0x2C0

    DECOMP_FORCEINLINE const char* GetName() const
    {
        return (m_nNameLen == 0) ? "" : m_pszName;
    }
};

struct CParticleControlPoint
{
    Vector m_vOrigin;   // 0x00
    u8 pad0C[0x0C];
    Vector m_vForward;  // 0x18
    Vector m_vUp;    // 0x24
    Vector m_vRight;       // 0x30
    u8 pad3C[0x0C];
    int m_nParent;      // 0x48
    u8 pad4C[0x24];
};
static_assert(sizeof(CParticleControlPoint) == 0x70, "CParticleControlPoint size");

struct CParticleCollection
{
    u8 pad00[0x50];
    float m_flCurTime;                     // 0x50
    u8 pad54[0x08];
    int m_nActiveParticles;                // 0x5C
    u8 pad60[0x38];
    CParticleSystemDefinition* m_pDef;     // 0x98
    u8 padA0[0xAC];
    int m_nControlPoints;                  // 0x14C
    CParticleControlPoint* m_pControlPoints; // 0x150
    u8 pad158[0x40];
    CParticleCollection* m_pParent;        // 0x198
    u8 pad1A0[0x10];
    u16 m_nPoolIndex;                      // 0x1B0
    u8 pad1B2[0x0E];
    u16 m_nID;                             // 0x1C0
    u8 pad1C2[0x0E];
    Vector m_vecBoundsMin;                 // 0x1D0
    Vector m_vecBoundsMax;                 // 0x1DC
    int m_nHighestCP;                      // 0x1E8
    u8 pad1EC[0x3C];
    float* m_pAttrXYZ;                     // 0x228
    float* m_pAttrDuration;                // 0x230
    float* m_pAttrPrevXYZ;                 // 0x238
    float* m_pAttrRadius;                  // 0x240
    u8 pad248[0x10];
    float* m_pAttrRGB;                     // 0x258
    float* m_pAttrAlpha;                   // 0x260
    u8 pad268[0x10];
    float* m_pAttrTrailLen;                // 0x278
    u8 pad280[0x78];
    s64 m_nStrideDuration;                 // 0x2F8
    u8 pad300[0x08];
    s64 m_nStrideRadius;                   // 0x308
    u8 pad310[0x18];
    s64 m_nStrideAlpha;                    // 0x328
    u8 pad330[0x10];
    s64 m_nStrideTrailLen;                 // 0x340
};

struct ParticleOverlayEntry_t
{
    CParticleCollection* m_pSystem; // 0x00
    int m_nDepth;                   // 0x08
    bool m_bAsleep;                 // 0x0C
    u8 pad0D[3];
};
static_assert(sizeof(ParticleOverlayEntry_t) == 0x10, "ParticleOverlayEntry_t size");

struct OverlayTextState
{
    float x;
    float y;
    float dy;
    int line;
};

struct CUtlMemory_OverlayEntry
{
    ParticleOverlayEntry_t* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    ~CUtlMemory_OverlayEntry()
    {
        Purge();
    }

    void Purge();
};

struct CUtlVector_OverlayEntry
{
    CUtlMemory_OverlayEntry m_Memory;
    int m_Size;
    int pad1C;

    ~CUtlVector_OverlayEntry()
    {
        Purge();
    }

    void Purge()
    {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct CUtlMemory_OverlayEntryInlinePurge
{
    ParticleOverlayEntry_t* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    DECOMP_FORCEINLINE void Purge();
    DECOMP_FORCEINLINE ~CUtlMemory_OverlayEntryInlinePurge();
};

struct CUtlVector_OverlayEntryInline
{
    CUtlMemory_OverlayEntryInlinePurge m_Memory;
    int m_Size;
    int pad1C;

    DECOMP_FORCEINLINE void Purge()
    {
        m_Size = 0;
        m_Memory.Purge();
    }

    ParticleOverlayEntry_t* Base() const { return m_Memory.m_pMemory; }
    ParticleOverlayEntry_t& operator[](int i) { return m_Memory.m_pMemory[i]; }

    DECOMP_FORCEINLINE ~CUtlVector_OverlayEntryInline()
    {
        Purge();
    }
};

DECOMP_FORCEINLINE int GetActiveParticleCountInline(const CParticleCollection* pSys, CParticleSystemMgr* mgr)
{
    const CParticleSystemDefinition* pDef = pSys->m_pDef;
    if (pDef && pDef->m_bUseSharedPool)
    {
        u16 idx = pSys->m_nPoolIndex;
        if (idx != 0xFFFF)
            return mgr->m_pPool[idx].m_nActiveParticles;
        return 0;
    }
    return pSys->m_nActiveParticles;
}

DECOMP_FORCEINLINE int ClampCPIndex(const CParticleCollection* pSys, int i)
{
    int maxIdx = pSys->m_nControlPoints - 1;
    int clamped = (i >= maxIdx) ? maxIdx : i;
    return (clamped < 0) ? 0 : ((i < maxIdx) ? i : maxIdx);
}

DECOMP_FORCEINLINE const CParticleControlPoint& GetCP(const CParticleCollection* pSys, int i)
{
    return pSys->m_pControlPoints[ClampCPIndex(pSys, i)];
}

DECOMP_FORCEINLINE void SafeStrncat(char* dst, const char* src, size_t dstSize)
{
    size_t dstLen = std::strlen(dst);
    size_t srcLen = std::strlen(src);
    size_t maxChars = (dstLen + srcLen >= dstSize) ? ((dstSize - 1) - dstLen) : srcLen;
    if (maxChars)
    {
        char* p = std::strncat(dst, src, maxChars);
        p[dstSize - 1] = '\0';
    }
}

} // namespace

extern "C" {
extern CGlobalVarsBase* gpGlobals_14171F448;
extern ConVar g_cvarOverlay_1422DBD80;      // +0x48 = 0x1422DBDC8
extern ConVar g_cvarOverlaySummary_1422DB8D0; // +0x48 = 0x1422DB918
extern ConVar g_cvarHideAsleep_1422E0D00;    // +0x48 = 0x1422E0D48
extern ConVar g_cvarMaxDepth_1422DFEF0;      // +0x48 = 0x1422DFF38
extern ConVar g_cvarFilter_1422E1640;        // +0x38 = 0x1422E1678, +0x48 = 0x1422E1688
extern ConVar g_cvarGroupByDef_1422DD0D0;    // +0x48 = 0x1422DD118
extern ConVar g_cvarDetailFilter_1422E2CA0;  // +0x38 = 0x1422E2CD8, +0x48 = 0x1422E2CE8
extern ConVar g_cvarDetailMax_1422DE950;     // +0x48 = 0x1422DE998
extern ConVar g_cvarDetailFields_1422DD210;  // +0x38 = 0x1422DD248, +0x48 = 0x1422DD258

extern CParticleMgrGlobals* g_pParticleMgrGlobals_14D4E6D68;
extern CParticleSystemMgr* g_pParticleSystemMgr_14D4E6D50;
extern IDebugOverlay* g_pDebugOverlay_14D4ECC50;
extern MemAllocInstance* g_pMemAlloc_14D40B538;

extern int s_nLimitWarnBlink_16A2B25F8;

MemAllocInstance* CreateGlobalMemAlloc_140462930();

extern u64 g_pEntityHandles_141F33F58[];
extern u8 g_bParticleFlagA_142348AA0;
extern u8 g_bParticleFlagB_142348AA2;
int Q_atoi_1411ADD80(const char* s);

int ParticleOverlay_CompareEntries_140732DE0(const void* a, const void* b);
bool ParticleOverlay_IsFinished_140B18CA0(const CParticleCollection* pSys);
int Q_snprintf_14047CBE0(char* dst, size_t dstSize, const char* fmt, ...);
const char* Q_stristr_14047C870(const char* str, const char* sub);

void qsort_1411BBEE0(void* base, size_t num, size_t size, int (*compar)(const void*, const void*));
void DebugDrawCross3D_140B77D90(const Vector& origin, float size, int r, int g, int b, bool noDepthTest, float duration);
}

template<class Storage>
static DECOMP_FORCEINLINE int AppendEntry(Storage* out, const ParticleOverlayEntry_t& entry)
{
    int idx = out->m_Size;
    s64 allocCount = out->m_Memory.m_nAllocationCount;
    s64 needed = static_cast<s64>(idx) + 1;
    if (needed > allocCount && out->m_Memory.m_nGrowSize >= 0)
    {
        s64 grow = out->m_Memory.m_nGrowSize;
        if (grow)
            allocCount = grow + needed - 1 - (needed - 1) % grow;
        else
        {
            if (!allocCount) allocCount = 2;
            while (allocCount < needed) allocCount *= 2;
        }
        out->m_Memory.m_nAllocationCount = allocCount;
        MemAllocInstance* alloc = g_pMemAlloc_14D40B538;
        if (!alloc)
        {
            alloc = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538 = alloc;
        }
        if (out->m_Memory.m_pMemory)
            out->m_Memory.m_pMemory = static_cast<ParticleOverlayEntry_t*>(alloc->vtbl->Realloc(alloc, out->m_Memory.m_pMemory, static_cast<size_t>(allocCount * 16)));
        else
            out->m_Memory.m_pMemory = static_cast<ParticleOverlayEntry_t*>(alloc->vtbl->Alloc(alloc, static_cast<size_t>(allocCount * 16)));
    }
    out->m_Size = idx + 1;
    out->m_Memory.m_pMemory[idx] = entry;
    return idx;
}

static DECOMP_NOINLINE int CUtlVector_AddToTail_1403455A0(CUtlVector_OverlayEntryInline* out, const ParticleOverlayEntry_t* elem)
{
    return AppendEntry(out, *elem);
}

static DECOMP_FORCEINLINE void MemAlloc_Free(void* p)
{
    MemAllocInstance* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    alloc->vtbl->Free(alloc, p);
}

static DECOMP_NOINLINE void CUtlMemory_Purge_1401C1F20(CUtlMemory_OverlayEntry* mem)
{
    if (mem->m_nGrowSize >= 0)
    {
        if (mem->m_pMemory)
        {
            MemAlloc_Free(mem->m_pMemory);
            mem->m_pMemory = nullptr;
        }
        mem->m_nAllocationCount = 0;
    }
}

void CUtlMemory_OverlayEntry::Purge()
{
    CUtlMemory_Purge_1401C1F20(this);
}

DECOMP_FORCEINLINE void CUtlMemory_OverlayEntryInlinePurge::Purge()
{
    if (m_nGrowSize >= 0)
    {
        if (m_pMemory)
        {
            MemAlloc_Free(m_pMemory);
            m_pMemory = nullptr;
        }
        m_nAllocationCount = 0;
    }
}

DECOMP_FORCEINLINE CUtlMemory_OverlayEntryInlinePurge::~CUtlMemory_OverlayEntryInlinePurge()
{
    Purge();
}

static DECOMP_FORCEINLINE void NDebugOverlay_Line(const Vector& origin, const Vector& dest, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_pDebugOverlay_14D4ECC50)
        g_pDebugOverlay_14D4ECC50->vtbl->AddLineOverlay(g_pDebugOverlay_14D4ECC50, origin, dest, r, g, b, noDepthTest, duration);
}

static DECOMP_FORCEINLINE void NDebugOverlay_Text(const Vector& origin, const char* text, float duration)
{
    if (g_pDebugOverlay_14D4ECC50)
        g_pDebugOverlay_14D4ECC50->vtbl->AddTextOverlay(g_pDebugOverlay_14D4ECC50, origin, duration, text);
}

static DECOMP_NOINLINE void ParticleOverlay_GatherSystems_1407329A0(void* mgr, void* outVec, const char* filter, bool /*unused*/, float simTime)
{
    struct EntryStorage
    {
        struct { ParticleOverlayEntry_t* m_pMemory; s64 m_nAllocationCount, m_nGrowSize; } m_Memory;
        int m_Size;
    };
    EntryStorage storage;
    EntryStorage* out = &storage;
    constexpr size_t bytes = offsetof(EntryStorage, m_Size) + sizeof(int);
    // Both vector specializations share the storage header up through the live count.
    static_assert(offsetof(CUtlVector_OverlayEntry, m_Size) == offsetof(EntryStorage, m_Size), "Detail count");
    static_assert(offsetof(CUtlVector_OverlayEntryInline, m_Size) == offsetof(EntryStorage, m_Size), "Summary count");
    std::memcpy(out, outVec, bytes);
    for (int listIdx = 0; listIdx <= 1; ++listIdx)
    {
        u8* pRoot = *reinterpret_cast<u8**>(static_cast<u8*>(mgr) + (listIdx ? 0xB8 : 0xA0));
        while (pRoot)
        {
            bool bAsleep = false;
            if (pRoot[0xE4] & 4)
            {
                bAsleep = true;
            }
            else if ((!g_bParticleFlagA_142348AA0 || g_bParticleFlagB_142348AA2) &&
                     *reinterpret_cast<float*>(pRoot + 0x70) <= simTime)
            {
                u32 handle = *reinterpret_cast<u32*>(pRoot + 0x7B0);
                if (handle != 0xFFFFFFFFu)
                {
                    u64* pEntry = &g_pEntityHandles_141F33F58[4 * (handle & 0xFFFFu)];
                    if (static_cast<u32>(pEntry[1]) == (handle >> 16) && *pEntry &&
                        *reinterpret_cast<s8*>(pRoot + 0x7A0) >= 0)
                    {
                        CParticleCollection* pCol = reinterpret_cast<CParticleCollection*>(pRoot);
                        if (GetActiveParticleCountInline(pCol, g_pParticleSystemMgr_14D4E6D50) != 0)
                        {
                            bAsleep = true;
                        }
                        else
                        {
                            u8* pChild = *reinterpret_cast<u8**>(pRoot + 0x1A0);
                            while (pChild)
                            {
                                if (GetActiveParticleCountInline(reinterpret_cast<CParticleCollection*>(pChild), g_pParticleSystemMgr_14D4E6D50) != 0)
                                {
                                    bAsleep = true;
                                    break;
                                }
                                pChild = *reinterpret_cast<u8**>(pChild + 0x168);
                            }
                        }
                    }
                }
            }

            int depth = 0;
            u8* pCur = pRoot;
            while (pCur)
            {
                CParticleCollection* pCol = reinterpret_cast<CParticleCollection*>(pCur);
                ParticleOverlayEntry_t entry{};
                entry.m_pSystem = pCol;
                entry.m_nDepth = depth;
                entry.m_bAsleep = bAsleep;

                bool matched = false;
                if (filter[0] != '\0')
                {
                    if (filter[0] == '*')
                    {
                        if (filter[1] == '\0')
                        {
                            matched = true;
                        }
                        else if (pCol->m_pDef && Q_stristr_14047C870(pCol->m_pDef->GetName(), filter + 1))
                        {
                            matched = true;
                        }
                    }
                    else if (static_cast<u8>(filter[0] - '0') <= 9u)
                    {
                        matched = (pCol->m_nID == static_cast<u32>(Q_atoi_1411ADD80(filter)));
                    }
                    else if (pCol->m_pDef && Q_stristr_14047C870(pCol->m_pDef->GetName(), filter))
                    {
                        matched = true;
                    }
                }

                if (matched && pCol->m_pDef)
                {
                    AppendEntry(out, entry);
                }

                u8* pChild = *reinterpret_cast<u8**>(pCur + 0x1A0);
                if (pChild)
                {
                    pCur = pChild;
                    ++depth;
                }
                else
                {
                    while (!*reinterpret_cast<u8**>(pCur + 0x168))
                    {
                        pCur = *reinterpret_cast<u8**>(pCur + 0x198);
                        --depth;
                        if (!pCur) break;
                    }
                    if (pCur)
                        pCur = *reinterpret_cast<u8**>(pCur + 0x168);
                }
            }
            pRoot = *reinterpret_cast<u8**>(pRoot + 0x780);
        }
    }
    std::memcpy(outVec, out, bytes);
}

#include <cstdarg>
extern "C" {
u64* GetPrintfOptions_1401B5A00();
int __stdio_common_vsprintf(u64 options, char* buffer, size_t bufferCount, const char* format, void* locale, va_list argList);
}
static DECOMP_NOINLINE void ParticleOverlay_AddScreenText_140732E60(OverlayTextState* state, const char* fmt, ...)
{
    char buf[256];
    va_list args;
    va_start(args, fmt);
    int n = __stdio_common_vsprintf(*GetPrintfOptions_1401B5A00() | 1ULL, buf, sizeof(buf), fmt, nullptr, args);
    va_end(args);
    if (n < 0) n = -1;
    if (static_cast<u32>(n) > 255u)
        buf[255] = '\0';
    if (g_pDebugOverlay_14D4ECC50)
    {
        g_pDebugOverlay_14D4ECC50->vtbl->AddScreenTextOverlay(
            g_pDebugOverlay_14D4ECC50,
            state->x,
            state->y + static_cast<float>(state->line) * state->dy,
            0.001f, 255, 255, 255, 255, buf, 0);
        ++state->line;
    }
}

static DECOMP_NOINLINE int Q_strcmp_140466D30(const char* a, const char* b)
{
    return V_stricmp_Unrolled(a, b);
}

static DECOMP_NOINLINE int ParticleOverlay_GetActiveCount_140B19920(const CParticleCollection* pSys)
{
    const CParticleSystemDefinition* pDef = pSys->m_pDef;
    if (pDef && pDef->m_bUseSharedPool)
    {
        u16 idx = pSys->m_nPoolIndex;
        if (idx != 0xFFFF)
            return g_pParticleSystemMgr_14D4E6D50->m_pPool[idx].m_nActiveParticles;
        return 0;
    }
    return pSys->m_nActiveParticles;
}

template<class VectorType>
static DECOMP_FORCEINLINE void SortEntries(VectorType& vec)
{
    int count = vec.m_Size;
    if (count > 1)
    {
        ParticleOverlayEntry_t* base = vec.Base();
        // CUtlVector::Sort has a generic fallback for noncontiguous allocators.
        // A nonempty vector using this allocator always has a valid base.
        if (base)
        {
            qsort_1411BBEE0(base, static_cast<size_t>(count), sizeof(ParticleOverlayEntry_t), ParticleOverlay_CompareEntries_140732DE0);
        }
        else
        {
            for (int i = count - 1; i >= 0; --i)
            {
                for (int j = 1; j <= i; ++j)
                {
                    const CParticleSystemDefinition* defA = vec[j - 1].m_pSystem->m_pDef;
                    const CParticleSystemDefinition* defB = vec[j].m_pSystem->m_pDef;
                    if (defA != defB)
                    {
                        int cmp = Q_strcmp_140466D30(defA->GetName(), defB->GetName());
                        if (cmp == 0)
                        {
                            if (defA >= defB)
                                continue;
                        }
                        else
                        {
                            if (cmp >= 0)
                                continue;
                        }
                        ParticleOverlayEntry_t* pCur = &vec[j];
                        ParticleOverlayEntry_t* pPrev = &vec[j - 1];
                        ParticleOverlayEntry_t tmp = *pPrev;
                        *pPrev = *pCur;
                        *pCur = tmp;
                    }
                }
            }
        }
    }
}

// @decomp va=0x140732f40 symbol=ParticleOverlay_Run status=cleaned name=ParticleOverlay_Run subsys=particles
extern "C" DECOMP_NOINLINE void ParticleOverlay_Run(void* thisPtr)
{
    if (gpGlobals_14171F448->m_flFrameTime <= kMinDuration)
        return;

    if (!g_cvarOverlay_1422DBD80.GetInt() && !g_cvarOverlaySummary_1422DB8D0.GetInt())
        return;

    int hideAsleep = g_cvarHideAsleep_1422E0D00.GetInt();
    float simTime = g_pParticleMgrGlobals_14D4E6D68->m_flSimTime;
    int maxSkip = g_cvarMaxDepth_1422DFEF0.GetInt();

    OverlayTextState textState;
    textState.x = kOverlayStartX;
    textState.y = kOverlayStartY;
    textState.dy = kOverlayLineStep;
    textState.line = 0;

    int totalSystems = 0;
    int totalParticles = 0;
    int totalAsleep = 0;
    int totalU = 0, totalZ = 0, totalS = 0, totalUs = 0;

    const char* filterStr = g_cvarFilter_1422E1640.GetString();
    if (filterStr[0] != '\0')
    {
        CUtlVector_OverlayEntryInline systems;
        systems.m_Memory.m_pMemory = nullptr;
        systems.m_Memory.m_nAllocationCount = 0;
        systems.m_Memory.m_nGrowSize = 0;
        systems.m_Size = 0;

        ParticleOverlay_GatherSystems_1407329A0(thisPtr, &systems, filterStr, false, simTime);
        int groupByDef = g_cvarGroupByDef_1422DD0D0.GetInt();

        if (g_cvarOverlay_1422DBD80.GetInt() != 2 && g_cvarOverlaySummary_1422DB8D0.GetInt() == 0)
        {
            for (int i = 0; i != systems.m_Size; ++i)
            {
                bool bAsleep = systems.m_Memory.m_pMemory[i].m_bAsleep;
                CParticleCollection* pSys = systems.m_Memory.m_pMemory[i].m_pSystem;
                if (bAsleep && hideAsleep)
                    continue;

                CParticleSystemDefinition* pDef = pSys->m_pDef;
                int nDepth = systems.m_Memory.m_pMemory[i].m_nDepth;
                const char* defName = pDef ? pDef->GetName() : "<NO m_pDef!>";
                int activeCount = ParticleOverlay_GetActiveCount_140B19920(pSys);

                if (i >= maxSkip)
                {
                    ParticleOverlay_AddScreenText_140732E60(
                        &textState,
                        "%*s id:%i name:\"%s\" %s(Active: %i)%s\n",
                        nDepth * 2,
                        "",
                        static_cast<int>(pSys->m_nID),
                        defName,
                        ParticleOverlay_IsFinished_140B18CA0(pSys) ? "(FINISHED) " : "",
                        activeCount,
                        bAsleep ? " ASLEEP" : "");
                }

                pDef = pSys->m_pDef;
                if (pDef && (pDef->m_nControlPointMask & (1ULL << pDef->m_nDebugCP)) && pSys->m_pParent == nullptr)
                {
                    Vector origin = GetCP(pSys, 0).m_vOrigin;
                    const Vector& vFwd = GetCP(pSys, 0).m_vForward;
                    float fwdX = vFwd.x, fwdY = vFwd.y, fwdZ = vFwd.z;
                    const Vector& vRight = GetCP(pSys, 0).m_vRight;
                    float rightX = vRight.x, rightY = vRight.y, rightZ = vRight.z;
                    const Vector& vUp = GetCP(pSys, 0).m_vUp;
                    float upX = vUp.x, upY = vUp.y, upZ = vUp.z;

                    char label[512];
                    Q_snprintf_14047CBE0(label, sizeof(label), "%i %s", static_cast<int>(pSys->m_nID), pSys->m_pDef->GetName());
                    NDebugOverlay_Text(origin, label, kMinDuration);
                    NDebugOverlay_Line(origin, Vector{ origin.x + fwdX * kAxisLength, origin.y + fwdY * kAxisLength, origin.z + fwdZ * kAxisLength }, 255, 0, 0, true, kAxisDuration);
                    NDebugOverlay_Line(origin, Vector{ origin.x + rightX * kAxisLength, origin.y + rightY * kAxisLength, origin.z + rightZ * kAxisLength }, 0, 255, 0, true, kAxisDuration);
                    NDebugOverlay_Line(origin, Vector{ origin.x + upX * kAxisLength, origin.y + upY * kAxisLength, origin.z + upZ * kAxisLength }, 0, 0, 255, true, kAxisDuration);
                }
            }
        }
        else
        {
            SortEntries(systems);

            CUtlVector_OverlayEntryInline filtered;
            filtered.m_Memory.m_pMemory = nullptr;
            filtered.m_Memory.m_nAllocationCount = 0;
            filtered.m_Memory.m_nGrowSize = 0;
            filtered.m_Size = 0;

            for (int i = 0; i != systems.m_Size; ++i)
            {
                if (groupByDef && systems.m_Memory.m_pMemory[i].m_nDepth != 0)
                    continue;
                CUtlVector_AddToTail_1403455A0(&filtered, &systems.m_Memory.m_pMemory[i]);
            }

            CParticleSystemDefinition* curDef = nullptr;
            int groupCount = 0;
            int groupLineIdx = 0;
            int groupAsleep = 0;
            int groupFinished = 0;
            int groupParticles = 0;
            int groupChildParticles = 0;
            int groupU = 0, groupZ = 0, groupS = 0, groupUs = 0;

            for (int i = 0; ; ++i)
            {
                if (i == filtered.m_Size || filtered.m_Memory.m_pMemory[i].m_pSystem->m_pDef != curDef)
                {
                    if (groupCount != 0)
                    {
                        if (maxSkip == 0)
                        {
                            char asleepBuf[128];
                            if (hideAsleep)
                                Q_snprintf_14047CBE0(asleepBuf, sizeof(asleepBuf), "Ignoring Asleep");
                            else
                                Q_snprintf_14047CBE0(asleepBuf, sizeof(asleepBuf), "%4i Asleep", groupAsleep);

                            char traceBuf[128];
                            traceBuf[0] = '\0';
                            if (groupChildParticles)
                                Q_snprintf_14047CBE0(traceBuf, sizeof(traceBuf), "(DeferredTrace EST %4i)", groupChildParticles);

                            char kidsBuf[128];
                            kidsBuf[0] = '\0';
                            if (groupByDef)
                                Q_snprintf_14047CBE0(kidsBuf, sizeof(kidsBuf), "(w/kids %4i)", groupCount);

                            const char* defName = curDef ? curDef->GetName() : "<NULL m_pDef>";
                            ParticleOverlay_AddScreenText_140732E60(
                                &textState,
                                "%34s %4i %s (%4i Finished, %s [%4iu %4iz %4is]) %4ip %4ius %s\n",
                                defName,
                                groupLineIdx,
                                kidsBuf,
                                groupFinished,
                                asleepBuf,
                                groupU, groupZ, groupS,
                                groupParticles,
                                groupUs,
                                traceBuf);
                        }
                        else
                        {
                            --maxSkip;
                        }
                    }

                    if (i == filtered.m_Size)
                        break;

                    curDef = filtered.m_Memory.m_pMemory[i].m_pSystem->m_pDef;
                    groupCount = 0;
                    groupLineIdx = 0;
                    groupAsleep = 0;
                    groupFinished = 0;
                    groupParticles = 0;
                    groupChildParticles = 0;
                    groupU = 0; groupZ = 0; groupS = 0; groupUs = 0;
                }

                CParticleCollection* pSys = filtered.m_Memory.m_pMemory[i].m_pSystem;

                if (!hideAsleep || !filtered.m_Memory.m_pMemory[i].m_bAsleep)
                    ++groupLineIdx;

                for (int j = 0; j != systems.m_Size; ++j)
                {
                    CParticleCollection* pChild;
                    bool bChildAsleep;
                    if (groupByDef)
                    {
                        pChild = systems.m_Memory.m_pMemory[j].m_pSystem;
                        bChildAsleep = systems.m_Memory.m_pMemory[j].m_bAsleep;
                        CParticleCollection* pRoot = pChild;
                        while (pRoot->m_pParent)
                            pRoot = pRoot->m_pParent;
                        if (pRoot != pSys)
                            continue;
                    }
                    else
                    {
                        pChild = filtered.m_Memory.m_pMemory[i].m_pSystem;
                        bChildAsleep = filtered.m_Memory.m_pMemory[i].m_bAsleep;
                    }

                    if (!hideAsleep || !bChildAsleep)
                    {
                        ++totalSystems;
                        ++groupCount;
                        if (bChildAsleep)
                        {
                            ++groupAsleep;
                            ++totalAsleep;
                        }

                        if (ParticleOverlay_IsFinished_140B18CA0(pChild))
                            ++groupFinished;

                        groupParticles += GetActiveParticleCountInline(pChild, g_pParticleSystemMgr_14D4E6D50);
                        totalParticles += GetActiveParticleCountInline(pChild, g_pParticleSystemMgr_14D4E6D50);

                        CParticleSystemDefinition* pChildDef = pChild->m_pDef;
                        if (pChildDef)
                        {
                            int nDefChildren = 0;
                            int nNumChildren = pChildDef->m_nNumChildren;
                            for (int k = 0; k < nNumChildren; ++k)
                            {
                                nDefChildren += (pChildDef->m_pChildren[k]->GetDef() != nullptr);
                            }
                            groupChildParticles += GetActiveParticleCountInline(pChild, g_pParticleSystemMgr_14D4E6D50) * nDefChildren;
                        }
                    }

                    if (!groupByDef)
                        break;
                }
            }

            textState.x = kOverlayStartX;
            textState.y = kOverlayTotalY;
            textState.dy = kOverlayLineStep;
            textState.line = 0;
            ParticleOverlay_AddScreenText_140732E60(
                &textState,
                "TOTAL %4i systems (%i asleep) [%4iu %4iz %4is], %5i particles, %5i us",
                totalSystems,
                totalAsleep,
                totalU, totalZ, totalS,
                totalParticles,
                totalUs);
        }
    }

    int detailMax = g_cvarDetailMax_1422DE950.GetInt();
    const char* detailFilter = g_cvarDetailFilter_1422E2CA0.GetString();

    textState.x = kOverlayStartX;
    textState.y = kOverlayStartY;
    textState.dy = kOverlayLineStep;
    textState.line = 0;

    if (detailFilter[0] != '\0')
    {
        int shownParticles = 0;
        const char* detailFields = g_cvarDetailFields_1422DD210.GetString();
        bool showAll = Q_stristr_14047C870(detailFields, "all") || Q_stristr_14047C870(detailFields, "*");
        bool showDuration = showAll || Q_stristr_14047C870(detailFields, "duration");
        bool showXYZ = showAll || Q_stristr_14047C870(detailFields, "xyz");
        bool showPrevXYZ = showAll || Q_stristr_14047C870(detailFields, "prev_xyz");
        bool showRadius = showAll || Q_stristr_14047C870(detailFields, "radius");
        bool showColor = showAll || Q_stristr_14047C870(detailFields, "color") || Q_stristr_14047C870(detailFields, "rgb");
        bool showAlpha = showAll || Q_stristr_14047C870(detailFields, "alpha");
        bool showLength = showAll || Q_stristr_14047C870(detailFields, "length");

        CUtlVector_OverlayEntry systems;
        systems.m_Memory.m_pMemory = nullptr;
        systems.m_Memory.m_nAllocationCount = 0;
        systems.m_Memory.m_nGrowSize = 0;
        systems.m_Size = 0;

        ParticleOverlay_GatherSystems_1407329A0(thisPtr, &systems, detailFilter, false, simTime);

        for (int i = 0; i != systems.m_Size; ++i)
        {
            CParticleCollection* pSys = systems.m_Memory.m_pMemory[i].m_pSystem;
            if (systems.m_Memory.m_pMemory[i].m_bAsleep && hideAsleep)
                continue;

            if (i >= detailMax)
            {
                ParticleOverlay_AddScreenText_140732E60(
                    &textState,
                    "%i \"%s\" Bounds %.2f %.2f %.2f - %.2f %.2f %.2f Time %.3f\n",
                    static_cast<int>(pSys->m_nID),
                    pSys->m_pDef->GetName(),
                    static_cast<double>(pSys->m_vecBoundsMin.x),
                    static_cast<double>(pSys->m_vecBoundsMin.y),
                    static_cast<double>(pSys->m_vecBoundsMin.z),
                    static_cast<double>(pSys->m_vecBoundsMax.x),
                    static_cast<double>(pSys->m_vecBoundsMax.y),
                    static_cast<double>(pSys->m_vecBoundsMax.z),
                    static_cast<double>(pSys->m_flCurTime));
            }

            int nHighestCP = pSys->m_nHighestCP;
            for (int cp = 0; cp <= nHighestCP; ++cp)
            {
                if (!(pSys->m_pDef->m_nControlPointMask & (1ULL << (cp & 63))))
                    continue;

                Vector origin = GetCP(pSys, cp).m_vOrigin;
                const CParticleControlPoint& cpFwd = GetCP(pSys, cp);
                float fwdX = cpFwd.m_vForward.x;
                float fwdY = cpFwd.m_vForward.y;
                float fwdZ = cpFwd.m_vForward.z;
                const CParticleControlPoint& cpRight = GetCP(pSys, cp);
                float rightX = cpRight.m_vRight.x;
                float rightY = cpRight.m_vRight.y;
                float rightZ = cpRight.m_vRight.z;
                const CParticleControlPoint& cpUp = GetCP(pSys, cp);
                float upX = cpUp.m_vUp.x;
                float upY = _mm_cvtss_f32(_mm_load_ss(&cpUp.m_vUp.y));
                float upZ = _mm_cvtss_f32(_mm_load_ss(&cpUp.m_vUp.z));
                int parentIdx = ClampCPIndex(pSys, cp);

                if (cp >= detailMax)
                {
                    ParticleOverlay_AddScreenText_140732E60(
                        &textState,
                        "%i Cp%i (%.1f %.1f %.1f) (f:%.2f %.2f %.2f r:%.2f %.2f %.2f u:%.2f %.2f %.2f) (parent %i)\n",
                        static_cast<int>(pSys->m_nID),
                        cp,
                        static_cast<double>(origin.x),
                        static_cast<double>(origin.y),
                        static_cast<double>(origin.z),
                        static_cast<double>(fwdX),
                        static_cast<double>(fwdY),
                        static_cast<double>(fwdZ),
                        static_cast<double>(rightX),
                        static_cast<double>(rightY),
                        static_cast<double>(rightZ),
                        static_cast<double>(upX),
                        static_cast<double>(upY),
                        static_cast<double>(upZ),
                        pSys->m_pControlPoints[parentIdx].m_nParent);
                }

                NDebugOverlay_Line(origin, Vector{ origin.x + fwdX * kAxisLength, origin.y + fwdY * kAxisLength, origin.z + fwdZ * kAxisLength }, 255, 0, 0, true, kAxisDuration);
                NDebugOverlay_Line(origin, Vector{ origin.x + rightX * kAxisLength, origin.y + rightY * kAxisLength, origin.z + rightZ * kAxisLength }, 0, 255, 0, true, kAxisDuration);
                NDebugOverlay_Line(origin, Vector{ origin.x + upX * kAxisLength, origin.y + upY * kAxisLength, origin.z + upZ * kAxisLength }, 0, 0, 255, true, kAxisDuration);

                char cpText[512];
                Q_snprintf_14047CBE0(cpText, sizeof(cpText), "%i Cp%i", static_cast<int>(pSys->m_nID), cp);
                NDebugOverlay_Text(origin, cpText, kMinDuration);
            }

            for (int p = 0; p != ParticleOverlay_GetActiveCount_140B19920(pSys); ++p)
            {
                ++shownParticles;
                // Count every particle for the warning, even after the drawing budget is exhausted.
                do
                {
                    if (shownParticles > MAX_DETAILED_PARTICLES)
                        break;
                    int xyzOff = (p / 4) * 12 + (p & 3);

                    float posZ = pSys->m_pAttrXYZ[xyzOff + 8];
                    float posY = pSys->m_pAttrXYZ[xyzOff + 4];
                    float posX = pSys->m_pAttrXYZ[xyzOff];
                    Vector pos;
                    pos.x = posX;
                    pos.y = posY;
                    pos.z = posZ;

                    if (showPrevXYZ)
                    {
                        float prevZ = pSys->m_pAttrPrevXYZ[xyzOff + 8];
                        float prevY = pSys->m_pAttrPrevXYZ[xyzOff + 4];
                        float prevX = pSys->m_pAttrPrevXYZ[xyzOff];
                        Vector prevPos;
                        prevPos.x = prevX;
                        prevPos.y = prevY;
                        prevPos.z = prevZ;
                        if (g_pDebugOverlay_14D4ECC50)
                            g_pDebugOverlay_14D4ECC50->vtbl->AddLineOverlay(g_pDebugOverlay_14D4ECC50, prevPos, pos, 255, 0, 0, true, kMinDuration);
                    }

                    DebugDrawCross3D_140B77D90(pos, kCrossSize, 255, 0, 0, true, kMinDuration);

                    char text[512];
                    char temp[64];
                    Q_snprintf_14047CBE0(text, sizeof(text), "%i P%i", static_cast<int>(pSys->m_nID), p);

                    if (showXYZ)
                    {
                        Q_snprintf_14047CBE0(temp, sizeof(temp), " XYZ:%.2f %.2f %.2f",
                            static_cast<double>(pos.x), static_cast<double>(pos.y), static_cast<double>(pos.z));
                        SafeStrncat(text, temp, sizeof(text));
                    }
                    if (showDuration)
                    {
                        float val = pSys->m_pAttrDuration[(p / 4) * pSys->m_nStrideDuration + (p & 3)];
                        Q_snprintf_14047CBE0(temp, sizeof(temp), " Duration:%.3f", static_cast<double>(val));
                        SafeStrncat(text, temp, sizeof(text));
                    }
                    if (showRadius)
                    {
                        float val = pSys->m_pAttrRadius[(p / 4) * pSys->m_nStrideRadius + (p & 3)];
                        Q_snprintf_14047CBE0(temp, sizeof(temp), " Radius:%.2f", static_cast<double>(val));
                        SafeStrncat(text, temp, sizeof(text));
                    }
                    if (showColor)
                    {
                        Q_snprintf_14047CBE0(temp, sizeof(temp), " RGB:%.2f %.2f %.2f",
                            static_cast<double>(pSys->m_pAttrRGB[xyzOff]),
                            static_cast<double>(pSys->m_pAttrRGB[xyzOff + 4]),
                            static_cast<double>(pSys->m_pAttrRGB[xyzOff + 8]));
                        SafeStrncat(text, temp, sizeof(text));
                    }
                    if (showAlpha)
                    {
                        float val = pSys->m_pAttrAlpha[(p / 4) * pSys->m_nStrideAlpha + (p & 3)];
                        Q_snprintf_14047CBE0(temp, sizeof(temp), " Alpha:%.2f", static_cast<double>(val));
                        SafeStrncat(text, temp, sizeof(text));
                    }
                    if (showLength)
                    {
                        float val = pSys->m_pAttrTrailLen[(p / 4) * pSys->m_nStrideTrailLen + (p & 3)];
                        Q_snprintf_14047CBE0(temp, sizeof(temp), " TrailLen:%.2f", static_cast<double>(val));
                        SafeStrncat(text, temp, sizeof(text));
                    }

                    if (g_pDebugOverlay_14D4ECC50)
                        g_pDebugOverlay_14D4ECC50->vtbl->AddTextOverlay(g_pDebugOverlay_14D4ECC50, pos, kMinDuration, text);
                } while (false);
            }
        }

        if (shownParticles > MAX_DETAILED_PARTICLES)
        {
            ++s_nLimitWarnBlink_16A2B25F8;
            char warnText[512];
            Q_snprintf_14047CBE0(warnText, sizeof(warnText), "DETAILED PARTICLE LIMIT REACHED. %i of %i PARTICLES SHOWN.", MAX_DETAILED_PARTICLES, shownParticles);
            if (g_pDebugOverlay_14D4ECC50)
            {
                int g = (s_nLimitWarnBlink_16A2B25F8 & 4) ? 128 : 255;
                g_pDebugOverlay_14D4ECC50->vtbl->AddScreenTextOverlay(
                    g_pDebugOverlay_14D4ECC50, kOverlayStartX, kLimitWarnY, kMinDuration, 255, g, 64, 255, warnText, 0);
            }
        }
    }
}
