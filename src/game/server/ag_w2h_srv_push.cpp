// @decomp-flags /fp:precise
// Server and world netvar float setter and ConVar accessor.
#include <stddef.h>
#include <float.h>
#include <xmmintrin.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct CGlobalVarsBase {
    u8 pad00[0x10];
    float m_curtime; // 0x10
};

template<typename T, size_t Offset, size_t VfuncOff>
struct CNetVarField {
    T m_val;

    __forceinline void operator=(const T& v) {
        if (m_val != v) {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
            m_val = v;
        }
    }
};

struct CNetVarOwner {
    void** vtable;
    u8 pad08[0x10c];
    CNetVarField<float, 0x114, 0x6a0> m_f114; // 0x114
    CNetVarField<float, 0x118, 0x6b8> m_f118; // 0x118
};

static __forceinline float Clamp01(float val, float lo, float hi) {
    float v = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(val), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(v), _mm_set_ss(hi)));
}

extern "C" {
    extern CGlobalVarsBase* g_pGlobals_14d4ec368; // 0x14d4ec368
    extern void** g_pCvar_14d40b300;              // 0x14d40b300

// @decomp va=0x140d09fb0 size=230 status=cleaned symbol=sub_140d09fb0
void __fastcall sub_140d09fb0(CNetVarOwner* self, float a, float b) {
    self->m_f114 = Clamp01(a, 0.0f, 1.0f);
    if (b >= 0.0f) {
        self->m_f118 = b + g_pGlobals_14d4ec368->m_curtime;
    } else {
        self->m_f118 = FLT_MAX;
    }
}

// @decomp va=0x140d53ba0 size=214 status=cleaned symbol=CGameDLL_ConVarAccessor_vfunc0
bool __fastcall CGameDLL_ConVarAccessor_vfunc0(void* /*self*/, void* var) {
    typedef bool(__fastcall* FnBool)(void*);
    typedef bool(__fastcall* FnBoolInt)(void*, s32);
    typedef const char*(__fastcall* FnStr)(void*);
    typedef void(__fastcall* FnVoidPtr)(void*, void*);
    typedef void*(__fastcall* FnPtrStr)(void*, const char*);

    bool bSet = reinterpret_cast<FnBoolInt>((*reinterpret_cast<void***>(var))[0x10 / 8])(var, 0x2000);
    void* pOrig = nullptr;
    if (bSet && !reinterpret_cast<FnBool>((*reinterpret_cast<void***>(var))[0x08 / 8])(var)) {
        void* pParent = *reinterpret_cast<void**>(reinterpret_cast<u8*>(var) + 0x48);
        pOrig = *reinterpret_cast<void**>(reinterpret_cast<u8*>(pParent) + 0x50);
    }

    reinterpret_cast<FnVoidPtr>((*reinterpret_cast<void***>(g_pCvar_14d40b300))[0x48 / 8])(g_pCvar_14d40b300, var);

    void** cvVt = *reinterpret_cast<void***>(g_pCvar_14d40b300);
    const char* name = reinterpret_cast<FnStr>((*reinterpret_cast<void***>(var))[0x30 / 8])(var);
    void* pFound = reinterpret_cast<FnPtrStr>(cvVt[0x60 / 8])(g_pCvar_14d40b300, name);
    if (pFound) {
        if (!reinterpret_cast<FnBool>((*reinterpret_cast<void***>(var))[0x08 / 8])(var)) {
            void* pTarget = reinterpret_cast<u8*>(var) + 0x40;
            reinterpret_cast<FnVoidPtr>((*reinterpret_cast<void***>(pTarget))[0x18 / 8])(pTarget, pFound);
        }
    } else if (bSet && pOrig) {
        if (!reinterpret_cast<FnBool>((*reinterpret_cast<void***>(var))[0x08 / 8])(var)) {
            void* pTarget = reinterpret_cast<u8*>(var) + 0x40;
            reinterpret_cast<FnVoidPtr>((*reinterpret_cast<void***>(pTarget))[0x18 / 8])(pTarget, pOrig);
        }
    }
    return true;
}

} // extern "C"
