// Engine core CCommandLine, CMDLCache, and CBik helpers.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef int s32;

struct CCommandLine {
    void** vtable;
    u8 pad08[0x20];
    s32 m_nParmCount;          // 0x28
    u8 pad2c[0x04];
    const char* m_ppParms[64]; // 0x30

    __declspec(noinline) const char* ParmValue(const char* name, const char* defVal);
    __declspec(noinline) s32 ParmValueInt(const char* name, s32 defVal);
    __declspec(noinline) float ParmValueFloat(const char* name, float defVal);
};

struct CMDLCache {
    u8 pad00[0x68];
    u8 m_flags68; // 0x68
};

struct BikEntry {
    u8 pad00[0x30];
    u8* m_pHandle;    // 0x30
    u8 pad38[0x130];
    u8 m_cs168[0x28]; // 0x168
};

struct BikSlot {
    BikEntry* m_entry;
    u64 m_pad;
};

struct CBik {
    u8 pad00[0x08];
    BikSlot* m_slots; // 0x08
};

extern "C" {
    extern u8 g_cs_1641e4400[];                                   // 0x1641e4400
    extern void (__fastcall* EnterCriticalSection_imp)(void* cs); // 0x1412969c0
    extern void (__fastcall* LeaveCriticalSection_imp)(void* cs); // 0x1412969b0
    extern s32 (__fastcall* BikWait_imp)(void* h);                // 0x141297050
    extern void* g_pCache_14d40b348;                              // 0x14d40b348
    extern void** g_pObj_14d40b340;                               // 0x14d40b340
    extern u8 g_bCacheRes_165c4d15b;                              // 0x165c4d15b

    s32 __fastcall sub_1411add80(const char* s);                  // 0x1411add80
    double __fastcall sub_1411b2f0c(const char* s);               // 0x1411b2f0c
    void __fastcall sub_14046f2a0(s32 a, s32 b);                  // 0x14046f2a0
}

struct CAutoLock {
    void* m_cs;
    __forceinline CAutoLock(void* cs) : m_cs(cs) { EnterCriticalSection_imp(m_cs); }
    __forceinline ~CAutoLock() { LeaveCriticalSection_imp(m_cs); }
};

static __forceinline const char* FindParmValue(CCommandLine* self, const char* name, const char* defVal) {
    s32 idx = reinterpret_cast<s32(__fastcall*)(CCommandLine*, const char*)>(
        self->vtable[0x58 / 8])(self, name);
    if (idx != 0 && idx != self->m_nParmCount - 1) {
        const char* next = self->m_ppParms[idx + 1];
        if (next[0] != '+' && next[0] != '-')
            return next;
    }
    return defVal;
}

static __forceinline const char* FindParmValueStr(CCommandLine* self, const char* name) {
    return FindParmValue(self, name, nullptr);
}

// @decomp va=0x14045e2e0 size=116 status=cleaned symbol=?ParmValue@CCommandLine@@QEAAPEBDPEBD0@Z
__declspec(noinline) const char* CCommandLine::ParmValue(const char* name, const char* defVal) {
    CAutoLock lock(g_cs_1641e4400);
    return FindParmValue(this, name, defVal);
}

// @decomp va=0x14045e360 size=119 status=cleaned symbol=?ParmValueInt@CCommandLine@@QEAAHPEBDH@Z
__declspec(noinline) s32 CCommandLine::ParmValueInt(const char* name, s32 defVal) {
    CAutoLock lock(g_cs_1641e4400);
    const char* s = FindParmValueStr(this, name);
    return s ? sub_1411add80(s) : defVal;
}

// @decomp va=0x14045e3e0 size=125 status=cleaned symbol=?ParmValueFloat@CCommandLine@@QEAAMPEBDM@Z
__declspec(noinline) float CCommandLine::ParmValueFloat(const char* name, float defVal) {
    CAutoLock lock(g_cs_1641e4400);
    const char* s = FindParmValueStr(this, name);
    return s ? static_cast<float>(sub_1411b2f0c(s)) : defVal;
}

extern "C" {

// @decomp va=0x1401e58a0 size=100 status=cleaned symbol=sub_1401e58a0
s32 __fastcall sub_1401e58a0(CMDLCache* self) {
    if (!(self->m_flags68 & 4)) {
        if (g_pCache_14d40b348)
            sub_14046f2a0(0, 0);
        u8 f = self->m_flags68 & ~1u;
        void** obj = g_pObj_14d40b340;
        self->m_flags68 = f | 4u;
        g_bCacheRes_165c4d15b = obj
            ? reinterpret_cast<u8(__fastcall*)(void**)>(
                  reinterpret_cast<void**>(*obj)[0])(obj)
            : 0;
    }
    return 1;
}

// @decomp va=0x1402b1c60 size=108 status=cleaned symbol=sub_1402b1c60
bool __fastcall sub_1402b1c60(CBik* self, u16 idx) {
    if (idx == 0xffffu)
        return true;
    BikEntry* e = self->m_slots[idx].m_entry;
    CAutoLock lock(e->m_cs168);
    return BikWait_imp(e->m_pHandle) == 0;
}

} // extern "C"
