// @decomp-ltcg
// Core VGUI helpers: memory reallocation, font name queries, string caching,
// list column sorting hooks, and panel wrapper lookup.

#include <stdint.h>
#include "tier0/platform.h"

namespace AgW5cVguiCore {

class IMemAlloc {
public:
    virtual void v00() = 0;
    virtual void* Alloc(size_t size) = 0;
    virtual void v10() = 0;
    virtual void* Realloc(void* mem, size_t size) = 0;
};

class VPanel {
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void v008() = 0; virtual void v010() = 0; virtual void v018() = 0; virtual void v020() = 0;
    virtual void v028() = 0; virtual void v030() = 0; virtual void v038() = 0; virtual void v040() = 0;
    virtual void v048() = 0; virtual void v050() = 0; virtual void v058() = 0; virtual void v060() = 0;
    virtual void v068() = 0; virtual void v070() = 0; virtual void v078() = 0; virtual void v080() = 0;
    virtual void v088() = 0; virtual void v090() = 0; virtual void v098() = 0; virtual void v0A0() = 0;
    virtual void v0A8() = 0; virtual void v0B0() = 0; virtual void v0B8() = 0; virtual void v0C0() = 0;
    virtual void v0C8() = 0; virtual void v0D0() = 0; virtual void v0D8() = 0; virtual void v0E0() = 0;
    virtual void v0E8() = 0; virtual void v0F0() = 0; virtual void v0F8() = 0; virtual void v100() = 0;
    virtual void v108() = 0; virtual void v110() = 0; virtual void v118() = 0; virtual void v120() = 0;
    virtual void v128() = 0; virtual void v130() = 0; virtual void v138() = 0; virtual void v140() = 0;
    virtual void v148() = 0; virtual void v150() = 0; virtual void v158() = 0; virtual void v160() = 0;
    virtual void v168() = 0; virtual void v170() = 0; virtual void v178() = 0; virtual void v180() = 0;
    virtual void v188() = 0; virtual void v190() = 0; virtual void v198() = 0; virtual void v1A0() = 0;
    virtual void v1A8() = 0; virtual void v1B0() = 0; virtual void v1B8() = 0; virtual void v1C0() = 0;
    virtual void v1C8() = 0; virtual void v1D0() = 0; virtual void v1D8() = 0; virtual void v1E0() = 0;
    virtual void v1E8() = 0; virtual void v1F0() = 0; virtual void v1F8() = 0; virtual void v200() = 0;
    virtual void v208() = 0; virtual void v210() = 0; virtual void v218() = 0; virtual void v220() = 0;
    virtual void v228() = 0; virtual void v230() = 0; virtual void v238() = 0; virtual void v240() = 0;
    virtual void v248() = 0; virtual void v250() = 0; virtual void v258() = 0; virtual void v260() = 0;
    virtual void v268() = 0; virtual void v270() = 0; virtual void v278() = 0; virtual void v280() = 0;
    virtual void v288() = 0; virtual void v290() = 0; virtual void v298() = 0; virtual void v2A0() = 0;
    virtual void v2A8() = 0; virtual void v2B0() = 0; virtual void v2B8() = 0; virtual void v2C0() = 0;
    virtual void v2C8() = 0; virtual void v2D0() = 0; virtual void v2D8() = 0; virtual void v2E0() = 0;
    virtual void v2E8() = 0; virtual void v2F0() = 0; virtual void v2F8() = 0; virtual void v300() = 0;
    virtual void v308() = 0; virtual void v310() = 0; virtual void v318() = 0; virtual void v320() = 0;
    virtual void v328() = 0; virtual void v330() = 0; virtual void v338() = 0; virtual void v340() = 0;
    virtual void v348() = 0; virtual void v350() = 0; virtual void v358() = 0; virtual void v360() = 0;
    virtual void v368() = 0; virtual void v370() = 0; virtual void v378() = 0; virtual void v380() = 0;
    virtual void v388() = 0; virtual void v390() = 0; virtual void v398() = 0; virtual void v3A0() = 0;
    virtual void v3A8() = 0; virtual void v3B0() = 0; virtual void v3B8() = 0; virtual void v3C0() = 0;
    virtual void v3C8() = 0; virtual void v3D0() = 0; virtual void v3D8() = 0; virtual void v3E0() = 0;
    virtual void v3E8() = 0; virtual void v3F0() = 0; virtual void v3F8() = 0; virtual void v400() = 0;
    virtual void v408() = 0; virtual void v410() = 0; virtual void v418() = 0; virtual void v420() = 0;
    virtual void v428() = 0; virtual void v430() = 0; virtual void v438() = 0; virtual void v440() = 0;
    virtual void v448() = 0; virtual void v450() = 0; virtual void v458() = 0; virtual void v460() = 0;
    virtual void v468() = 0; virtual void v470() = 0; virtual void v478() = 0; virtual void v480() = 0;
    virtual void v488() = 0; virtual void v490() = 0; virtual void v498() = 0; virtual void v4A0() = 0;
    virtual void v4A8() = 0; virtual void v4B0() = 0; virtual void v4B8() = 0; virtual void v4C0() = 0;
    virtual void v4C8() = 0; virtual void v4D0() = 0; virtual void v4D8() = 0; virtual void v4E0() = 0;
    virtual void v4E8() = 0; virtual void v4F0() = 0; virtual void v4F8() = 0; virtual void v500() = 0;
    virtual void v508() = 0; virtual void v510() = 0; virtual void v518() = 0; virtual void v520() = 0;
    virtual void v528() = 0; virtual void v530() = 0; virtual void v538() = 0; virtual void v540() = 0;
    virtual void v548() = 0; virtual void v550() = 0; virtual void v558() = 0; virtual void v560() = 0;
    virtual void v568() = 0; virtual void v570() = 0; virtual void v578() = 0; virtual void v580() = 0;
    virtual void v588() = 0; virtual void v590() = 0; virtual void v598() = 0; virtual void v5A0() = 0;
    virtual void v5A8() = 0; virtual void v5B0() = 0; virtual void v5B8() = 0; virtual void v5C0() = 0;
    virtual void v5C8() = 0; virtual void v5D0() = 0; virtual void v5D8() = 0; virtual void v5E0() = 0;
    virtual void v5E8() = 0; virtual void v5F0() = 0; virtual void v5F8() = 0; virtual void v600() = 0;
    virtual void v608() = 0; virtual void v610() = 0; virtual void v618() = 0; virtual void v620() = 0;
    virtual void v628() = 0; virtual void v630() = 0; virtual void v638() = 0; virtual void v640() = 0;
    virtual void v648() = 0; virtual void v650() = 0; virtual void v658() = 0; virtual void v660() = 0;
    virtual void v668() = 0; virtual void v670() = 0; virtual void v678() = 0; virtual void v680() = 0;
    virtual void v688() = 0; virtual void v690() = 0; virtual void v698() = 0; virtual void v6A0() = 0;
    virtual void v6A8() = 0; virtual void v6B0() = 0; virtual void v6B8() = 0; virtual void v6C0() = 0;
    virtual void v6C8() = 0; virtual void v6D0() = 0; virtual void v6D8() = 0; virtual void v6E0() = 0;
    virtual void v6E8() = 0; virtual void v6F0() = 0; virtual void v6F8() = 0; virtual void v700() = 0;
    virtual void v708() = 0; virtual void v710() = 0; virtual void v718() = 0; virtual void v720() = 0;
    virtual void v728() = 0; virtual void v730() = 0; virtual void v738() = 0; virtual void v740() = 0;
    virtual void v748() = 0; virtual void v750() = 0; virtual void v758() = 0; virtual void v760() = 0;
    virtual void v768() = 0; virtual void v770() = 0; virtual void v778() = 0; virtual void v780() = 0;
    virtual void v788() = 0; virtual void v790() = 0; virtual void v798() = 0; virtual void v7A0() = 0;
    virtual void v7A8() = 0; virtual void v7B0() = 0; virtual void v7B8() = 0; virtual void v7C0() = 0;
    virtual void v7C8() = 0; virtual void v7D0() = 0; virtual void v7D8() = 0; virtual void v7E0() = 0;
    virtual void v7E8() = 0; virtual void v7F0() = 0; virtual void v7F8() = 0; virtual void v800() = 0;
    virtual void v808() = 0; virtual void v810() = 0; virtual void v818() = 0; virtual void v820() = 0;
    virtual void v828() = 0; virtual void v830() = 0; virtual void v838() = 0; virtual void v840() = 0;
    virtual void v848() = 0; virtual void v850() = 0; virtual void v858() = 0; virtual void v860() = 0;
    virtual void v868() = 0; virtual void v870() = 0; virtual void v878() = 0; virtual void v880() = 0;
    virtual void v888() = 0; virtual void v890() = 0; virtual void v898() = 0; virtual void v8A0() = 0;
    virtual void v8A8() = 0; virtual void v8B0() = 0; virtual void v8B8() = 0; virtual void v8C0() = 0;
    virtual void v8C8() = 0; virtual void v8D0() = 0; virtual void v8D8() = 0; virtual void v8E0() = 0;
    virtual void v8E8() = 0; virtual void v8F0() = 0; virtual void v8F8() = 0; virtual void v900() = 0;
    virtual void v908() = 0; virtual void v910() = 0; virtual void v918() = 0; virtual void v920() = 0;
    virtual void v928() = 0; virtual void v930() = 0; virtual void v938() = 0; virtual void v940() = 0;
    virtual void SetMaxChars948(s32 maxChars, bool flag) = 0; // +0x948
};

class IPanelBase {
public:
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void* GetBase48() = 0; // +0x48
};

class WrapperClient {
public:
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0; virtual void v88() = 0; virtual void v90() = 0; virtual void v98() = 0;
    virtual void vA0() = 0; virtual void vA8() = 0; virtual void vB0() = 0; virtual void vB8() = 0;
    virtual void vC0() = 0; virtual void vC8() = 0; virtual void vD0() = 0; virtual void vD8() = 0;
    virtual void vE0() = 0; virtual void vE8() = 0; virtual void vF0() = 0;
    virtual void* GetChildF8() = 0; // +0xF8
};

class VPanelWrapper {
public:
    virtual void v000() = 0; virtual void v008() = 0; virtual void v010() = 0; virtual void v018() = 0;
    virtual void v020() = 0; virtual void v028() = 0; virtual void v030() = 0; virtual void v038() = 0;
    virtual void v040() = 0; virtual void v048() = 0; virtual void v050() = 0; virtual void v058() = 0;
    virtual void v060() = 0; virtual void v068() = 0; virtual void v070() = 0; virtual void v078() = 0;
    virtual void v080() = 0; virtual void v088() = 0; virtual void v090() = 0; virtual void v098() = 0;
    virtual void v0A0() = 0; virtual void v0A8() = 0; virtual void v0B0() = 0; virtual void v0B8() = 0;
    virtual void v0C0() = 0; virtual void v0C8() = 0; virtual void v0D0() = 0; virtual void v0D8() = 0;
    virtual void v0E0() = 0; virtual void v0E8() = 0; virtual void v0F0() = 0; virtual void v0F8() = 0;
    virtual void v100() = 0; virtual void v108() = 0; virtual void v110() = 0; virtual void v118() = 0;
    virtual void v120() = 0; virtual void v128() = 0; virtual void v130() = 0; virtual void v138() = 0;
    virtual void v140() = 0; virtual void v148() = 0; virtual void v150() = 0; virtual void v158() = 0;
    virtual void v160() = 0; virtual void v168() = 0; virtual void v170() = 0; virtual void v178() = 0;
    virtual void v180() = 0; virtual void v188() = 0; virtual void v190() = 0; virtual void v198() = 0;
    virtual void v1A0() = 0; virtual void v1A8() = 0; virtual void v1B0() = 0; virtual void v1B8() = 0;
    virtual void v1C0() = 0; virtual void v1C8() = 0; virtual void v1D0() = 0; virtual void v1D8() = 0;
    virtual void v1E0() = 0; virtual void v1E8() = 0; virtual void v1F0() = 0; virtual void v1F8() = 0;
    virtual void v200() = 0; virtual void v208() = 0; virtual void v210() = 0; virtual void v218() = 0;
    virtual void v220() = 0; virtual void v228() = 0; virtual void v230() = 0; virtual void v238() = 0;
    virtual void v240() = 0; virtual void v248() = 0; virtual void v250() = 0; virtual void v258() = 0;
    virtual void v260() = 0; virtual void v268() = 0; virtual void v270() = 0; virtual void v278() = 0;
    virtual void v280() = 0; virtual void v288() = 0; virtual void v290() = 0; virtual void v298() = 0;
    virtual void v2A0() = 0; virtual void v2A8() = 0;
    virtual WrapperClient* GetClient(void* vp) = 0; // +0x2B0
    virtual const char* GetName(void* vp) = 0;      // +0x2B8
};

struct SurfaceFontInfo {
    u8 pad_00[0x40];
    const char* m_pName; // +0x40
};

struct CachedStr {
    const char* m_pStr;
    s32 m_nId;
};

struct ListColEntry {
    VPanel* m_pHeader;    // +0x00
    u8 pad_08[0x10];
    VPanel* m_pSortLabel; // +0x18
    void* m_pSortFunc;    // +0x20
    u8 m_bUserResizable;  // +0x28
    u8 pad_29[0x4F];
}; // size 0x78

struct ListPanel : public VPanel {
    u8 pad_008[0x280];
    ListColEntry* m_pCols; // +0x288
    u8 pad_290[0x40];
    u8* m_pColMap;         // +0x2D0
};

extern IMemAlloc* g_pMemAlloc;
extern IPanelBase* g_pVGuiPanel;
extern void* g_pStrCompareCtx;
extern s32 (*g_pStrCompareFn)(void* ctx, const char* a, const char* b);
extern s32 g_nNextStrId;

extern "C" {
IMemAlloc* CreateGlobalMemAlloc();
SurfaceFontInfo* Surface_FindFont(void* self, s32 hFont);
void CRT_strncpy(char* dst, const char* src, size_t maxLen);
void ListPanel_NotifyCol(ListPanel* self, s32 col);
}

static DECOMP_NOINLINE s32 Stub_V_stricmp(const char* a, const char* b) {
    while (*a && *b) {
        u8 ca = static_cast<u8>(*a);
        u8 cb = static_cast<u8>(*b);
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return static_cast<s32>(ca) - static_cast<s32>(cb);
        ++a;
        ++b;
    }
    return static_cast<s32>(static_cast<u8>(*a)) - static_cast<s32>(static_cast<u8>(*b));
}

static inline IMemAlloc* EnsureMemAlloc() {
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

} // namespace AgW5cVguiCore

using namespace AgW5cVguiCore;

extern "C" __declspec(dllexport) s32 Keep_V_stricmp_vc5c(const char* a, const char* b) {
    return Stub_V_stricmp(a, b);
}

// @decomp va=0x1405338e0 size=66 status=cleaned symbol=VGui_MemRealloc
extern "C" DECOMP_NOINLINE void* VGui_MemRealloc(void* self, void* unused, size_t size, void* ptr) {
    return EnsureMemAlloc()->Realloc(ptr, size);
}

// @decomp va=0x140515e80 size=75 status=cleaned symbol=CWin32Surface__vfunc_39
extern "C" DECOMP_NOINLINE bool CWin32Surface__vfunc_39(void* self, s32 hFont, char* buf, s32 bufLen) {
    SurfaceFontInfo* info = Surface_FindFont(self, hFont);
    if (!info)
        return false;
    size_t len = static_cast<size_t>(bufLen);
    CRT_strncpy(buf, info->m_pName, len);
    if (static_cast<s64>(len) > 0)
        buf[len - 1] = '\0';
    return true;
}

// @decomp va=0x1404aec60 size=129 status=cleaned symbol=VGui_CompareStringsCached
extern "C" DECOMP_NOINLINE bool VGui_CompareStringsCached(CachedStr* a, CachedStr* b) {
    s32 r = g_pStrCompareFn(g_pStrCompareCtx, a->m_pStr, b->m_pStr);
    if (r == 0) {
        if (a->m_nId != 0)
            b->m_nId = a->m_nId;
        else if (b->m_nId != 0)
            a->m_nId = b->m_nId;
        else {
            s32 id = g_nNextStrId;
            b->m_nId = id;
            a->m_nId = id;
            g_nNextStrId = id + 1;
        }
    }
    return r > 0;
}

// @decomp va=0x1404b4b10 size=133 status=cleaned symbol=ListPanel__vfunc_251
extern "C" DECOMP_NOINLINE void ListPanel__vfunc_251(ListPanel* self, s32 col, void* sortFunc) {
    u8 idx = self->m_pColMap[col];
    ListColEntry* e = &self->m_pCols[idx];
    if (!e->m_bUserResizable && sortFunc != nullptr)
        e->m_pHeader->SetMaxChars948(0x6C, true);
    self->m_pCols[idx].m_pSortFunc = sortFunc;
    ListPanel_NotifyCol(self, col);
}

// @decomp va=0x14052cb60 size=138 status=cleaned symbol=VPanelWrapper__vfunc_78
extern "C" DECOMP_NOINLINE void* VPanelWrapper__vfunc_78(VPanelWrapper* self, void* vp, const char* name) {
    if (!vp)
        return nullptr;
    if (vp == g_pVGuiPanel->GetBase48())
        return nullptr;
    if (Stub_V_stricmp(self->GetName(vp), name) == 0)
        return self->GetClient(vp)->GetChildF8();
    return nullptr;
}
