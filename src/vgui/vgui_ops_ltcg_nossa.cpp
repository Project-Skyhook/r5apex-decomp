// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
// VGUI name-based lookup, factory registration, command dispatch, scheme override,
// property initialization, and KeyValues sorting routines.

#include <stdint.h>
#include "tier0/platform.h"

namespace AgW5cVguiNames {

class IMemAlloc {
public:
    virtual void v00() = 0;
    virtual void* Alloc(size_t size) = 0;
    virtual void v10() = 0; virtual void v18() = 0; virtual void v20() = 0;
    virtual void Free(void* p) = 0; // +0x28
};

class ILocalize {
public:
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0; virtual void v88() = 0; virtual void v90() = 0; virtual void v98() = 0;
    virtual const char* GetLanguage() = 0; // +0xA0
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
    virtual void v108() = 0; virtual void v110() = 0; virtual void v118() = 0;
    virtual struct SchemeData* GetScheme120() = 0; // +0x120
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
    virtual void v848() = 0; virtual void v850() = 0; virtual void v858() = 0;
    virtual void Close() = 0;             // +0x860
    virtual void CloseModal() = 0;        // +0x868
    virtual void v870() = 0; virtual void v878() = 0; virtual void v880() = 0; virtual void v888() = 0;
    virtual void v890() = 0; virtual void v898() = 0; virtual void v8A0() = 0; virtual void v8A8() = 0;
    virtual void v8B0() = 0; virtual void v8B8() = 0; virtual void v8C0() = 0; virtual void v8C8() = 0;
    virtual void v8D0() = 0; virtual void v8D8() = 0; virtual void v8E0() = 0; virtual void v8E8() = 0;
    virtual void v8F0() = 0; virtual void v8F8() = 0; virtual void v900() = 0; virtual void v908() = 0;
    virtual void v910() = 0; virtual void v918() = 0; virtual void v920() = 0; virtual void v928() = 0;
    virtual void v930() = 0; virtual void v938() = 0; virtual void v940() = 0; virtual void v948() = 0;
    virtual void v950() = 0;
    virtual void Minimize() = 0;          // +0x958
    virtual void MinimizeToSysTray() = 0; // +0x960
};

struct BuildModeDialog : public VPanel {
    u8 pad_008[0x540];
    s32 m_nVal548; // +0x548
    s32 m_nVal54C; // +0x54C
};

struct FactoryNode {
    FactoryNode* m_pNext;
    void* (*m_pFn)();
    const char* m_pName;
};

struct BuildFactoryHelper {
    BuildFactoryHelper* m_pNext;
    void* m_pFn;
    const char* m_pName;
};

struct PropertyDesc {
    u8 pad_00[0x18];
    const char* m_pDefault;
    u8 pad_20[0x08];
    void* (*m_pGetPtr)(void* obj);
};

struct CJKCheckObj {
    u8 pad_00[0x50];
    u8 m_nFlags50; // +0x50
};

struct SchemeEntry {
    const char* m_pName;
    u8 pad_08[0x38];
}; // size 0x40

struct SchemeOverride {
    u8 m_bFlag;
    u8 pad_01[0x07];
    void* m_pStr;
    s32 m_nA;
    s32 m_nB;
}; // size 0x18

struct SchemeOverrideVec {
    SchemeOverride* m_pData;
    s64 m_nAlloc;
    s64 m_pad10;
    s32 m_nCount;
};

struct SchemeData {
    SchemeEntry* m_pEntries;       // +0x00
    u8 pad_08[0x10];
    s32 m_nCount;                  // +0x18
    u8 pad_1C[0x0C];
    SchemeData* m_pBase;           // +0x28
    u8 pad_30[0x20];
    SchemeOverrideVec m_overrides; // +0x50
};

struct KeyValues {
    u8 pad_00[0x08];
    char* m_sValue;     // +0x08
    wchar_t* m_wsValue; // +0x10
    union {
        s32 m_iValue;
        float m_flValue;
        void* m_pValue;
    };                  // +0x18
    u8 pad_20[0x08];
    s8 m_iDataType;     // +0x28
};

struct ListItemRef {
    KeyValues* kv;
};

extern IMemAlloc* g_pMemAlloc;
extern FactoryNode* g_pFactoryList;
extern BuildFactoryHelper* g_pBuildFactoryList;
extern ILocalize* g_pLocalize;
extern u8 g_bCJKChecked;
extern u8 g_bIsCJK;

extern "C" {
IMemAlloc* CreateGlobalMemAlloc();
void BuildModeDialog_Apply(BuildModeDialog* self, const char* name, s32 a, s32 b);
s32 CRT_atoi(const char* s);
s32 CRT_wtoi(const wchar_t* s);
void Error(const char* fmt, ...);
void Panel_BaseOnCommand(VPanel* self, const char* cmd);
void* Scheme_CopyStr(const char* s);
void SchemeOverrideVec_Grow(SchemeOverrideVec* vec, s64 delta);
KeyValues* KeyValues__FindKey(KeyValues* kv, const char* key, bool create);
const char* KeyValues_GetString(KeyValues* kv, const char* key, const char* def);
s32 FileList_SortFallback_1404A0900(void* ctx, ListItemRef* a, ListItemRef* b);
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

static inline s32 KVGetInt(KeyValues* kv, const char* key) {
    KeyValues* dat = KeyValues__FindKey(kv, key, false);
    if (dat) {
        switch (dat->m_iDataType) {
        case 1: return CRT_atoi(dat->m_sValue);
        case 3: return static_cast<s32>(dat->m_flValue);
        case 5: return CRT_wtoi(dat->m_wsValue);
        case 7: return 0;
        default: return dat->m_iValue;
        }
    }
    return 0;
}

} // namespace AgW5cVguiNames

using namespace AgW5cVguiNames;

extern "C" __declspec(dllexport) s32 Keep_V_stricmp_vn5c(const char* a, const char* b) {
    return Stub_V_stricmp(a, b);
}

// @decomp va=0x1404959b0 size=67 status=cleaned symbol=BuildModeDialog__vfunc_323
extern "C" DECOMP_NOINLINE void BuildModeDialog__vfunc_323(BuildModeDialog* self, const char* name) {
    if (Stub_V_stricmp(name, "None") != 0)
        BuildModeDialog_Apply(self, name, self->m_nVal548, self->m_nVal54C);
}

// @decomp va=0x1404a0880 size=81 status=cleaned symbol=VGui_FindFactoryByName
extern "C" DECOMP_NOINLINE void* VGui_FindFactoryByName(void* self, const char* name) {
    for (FactoryNode* n = g_pFactoryList; n; n = n->m_pNext) {
        if (Stub_V_stricmp(name, n->m_pName) == 0) {
            if (n->m_pFn)
                return n->m_pFn();
            return nullptr;
        }
    }
    return nullptr;
}

// @decomp va=0x1404ced60 size=85 status=cleaned symbol=CBoolProperty__InitFromDefault
extern "C" DECOMP_NOINLINE void CBoolProperty__InitFromDefault(void* self, void* obj, PropertyDesc* desc) {
    u8* pVal = static_cast<u8*>(desc->m_pGetPtr(obj));
    const char* def = desc->m_pDefault;
    if (Stub_V_stricmp(def, "true") == 0 || CRT_atoi(def) != 0)
        *pVal = 1;
    else
        *pVal = 0;
}

// @decomp va=0x14048b5f0 size=138 status=cleaned symbol=CBuildFactoryHelper_Ctor
extern "C" DECOMP_NOINLINE BuildFactoryHelper* CBuildFactoryHelper_Ctor(BuildFactoryHelper* self, const char* name, void* fn) {
    for (BuildFactoryHelper* cur = g_pBuildFactoryList; cur; cur = cur->m_pNext) {
        if (Stub_V_stricmp(name, cur->m_pName) == 0) {
            Error("CBuildFactoryHelper:  Factory for '%s' already exists!!!!\n", name);
            break;
        }
    }
    self->m_pNext = g_pBuildFactoryList;
    self->m_pFn = fn;
    g_pBuildFactoryList = self;
    self->m_pName = name;
    return self;
}

// @decomp va=0x140501520 size=153 status=cleaned symbol=CJKCheckObj_Init
extern "C" DECOMP_NOINLINE void CJKCheckObj_Init(CJKCheckObj* self) {
    if (!g_bCJKChecked) {
        g_bCJKChecked = 1;
        const char* lang = g_pLocalize->GetLanguage();
        if (lang && (Stub_V_stricmp(lang, "japanese") == 0 ||
                     Stub_V_stricmp(lang, "schinese") == 0 ||
                     Stub_V_stricmp(lang, "tchinese") == 0)) {
            g_bIsCJK = 1;
        }
    }
    self->m_nFlags50 = (self->m_nFlags50 & 0x7Fu) | (g_bIsCJK << 7);
}

// @decomp va=0x1404a70d0 size=173 status=cleaned symbol=CDrawTreeFrame__vfunc_101
extern "C" DECOMP_NOINLINE void CDrawTreeFrame__vfunc_101(VPanel* self, const char* cmd) {
    if (Stub_V_stricmp(cmd, "Close") == 0)
        self->Close();
    else if (Stub_V_stricmp(cmd, "CloseModal") == 0)
        self->CloseModal();
    else if (Stub_V_stricmp(cmd, "Minimize") == 0)
        self->Minimize();
    else if (Stub_V_stricmp(cmd, "MinimizeToSysTray") == 0)
        self->MinimizeToSysTray();
    else
        Panel_BaseOnCommand(self, cmd);
}

// @decomp va=0x1404c5e10 size=246 status=cleaned symbol=shared_vfunc_4c5e10
extern "C" DECOMP_NOINLINE void shared_vfunc_4c5e10(VPanel* self, const char* name, s32 a, s32 b) {
    SchemeData* s = self->GetScheme120();
    while (s) {
        for (s32 i = 0; i < s->m_nCount; ++i) {
            if (Stub_V_stricmp(s->m_pEntries[i].m_pName, name) == 0) {
                void* copy = Scheme_CopyStr(name);
                s64 idx = s->m_overrides.m_nCount;
                SchemeOverrideVec_Grow(&s->m_overrides, 1);
                SchemeOverride* o = &s->m_overrides.m_pData[idx];
                o->m_bFlag = 0;
                o->m_pStr = Scheme_CopyStr(static_cast<const char*>(copy));
                o->m_nA = a;
                o->m_nB = b;
                EnsureMemAlloc()->Free(copy);
                return;
            }
        }
        s = s->m_pBase;
    }
}

// @decomp va=0x1404a0a80 size=325 status=cleaned symbol=FileList_SortByKey
extern "C" DECOMP_NOINLINE s32 FileList_SortByKey(void* self, ListItemRef* a, ListItemRef* b, const char* key) {
    bool dirA = (KVGetInt(a->kv, "directory") == 1);
    bool dirB = (KVGetInt(b->kv, "directory") == 1);
    if (dirA != dirB)
        return -1;
    const char* sa = KeyValues_GetString(a->kv, key, "");
    const char* sb = KeyValues_GetString(b->kv, key, "");
    s32 r = Stub_V_stricmp(sa, sb);
    if (r == 0)
        return FileList_SortFallback_1404A0900(self, a, b);
    return r;
}
