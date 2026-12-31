#include <intrin.h>
// @decomp-ltcg
#include "tier1/utlvector.h"
#include <cstring>
#include "tier1/stricmp.h"

namespace
{
struct AnimOverlayState
{
    u8    pad00[0x2824];
    u8    m_bActive;   // +0x2824
    u8    m_bHasName;  // +0x2825
    u8    m_nNameIdx;  // +0x2826
    u8    pad2827;
    float m_flWeight;  // +0x2828
};

extern "C" CUtlVector<char*> g_OverlayNames_1647CCFB0;
extern "C" void GrowVector_1401EE690(CUtlVector<char*>*, int);
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

static FORCEINLINE void Terminate(char* dest, s64 n)
{
    unsigned __int64 length;
    _addcarry_u64(0, n - 1, 0, &length);
    dest[length] = 0;
}

static FORCEINLINE char* DuplicateName(const char* name)
{
    int size = static_cast<int>(strlen(name));
    IMemAlloc* alloc = MemAlloc_Get();
    s64 length = s64(size) + 1;
    char* copy = static_cast<char*>(alloc->AllocImpl(length));
    CopyName_1411BD6D0(copy, name, length);
    if (length > 0)
        Terminate(copy, length);
    return copy;
}
}

static FORCEINLINE int InternName(const char* name)
{
    int idx = 0;
    int count = g_OverlayNames_1647CCFB0.Count();
    if (count > 0)
    {
        char** p = g_OverlayNames_1647CCFB0.Base();
        for (; idx < count; ++idx, ++p)
        {
            if (!Compare_140466D30(*p, name))
                return idx;
        }
    }
    char* copy = DuplicateName(name);
    s32 oldSize = g_OverlayNames_1647CCFB0.Count();
    GrowVector_1401EE690(&g_OverlayNames_1647CCFB0, 1);
    g_OverlayNames_1647CCFB0[oldSize] = copy;
    return g_OverlayNames_1647CCFB0.Count() - 1;
}

// @decomp va=0x1407df490 size=288 symbol=AnimOverlay_SetName_1407DF490 status=cleaned name=AnimOverlay_SetName subsys=animation
extern "C" DECOMP_NOINLINE void AnimOverlay_SetName_1407DF490(AnimOverlayState* self, float weight, const char* name)
{
    self->m_flWeight = weight;
    self->m_bActive = 1;
    if (name[0])
    {
        self->m_bHasName = 1;
        self->m_nNameIdx = static_cast<u8>(InternName(name));
    }
    else
    {
        self->m_bHasName = 0;
    }
}
