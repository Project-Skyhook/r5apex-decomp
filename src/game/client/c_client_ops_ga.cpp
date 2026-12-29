#include <string.h>
// @decomp-flags /GA
#include "tier0/platform.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_1411BD6D0(void*, const void*, size_t);
inline void* operator new(size_t, void* p) noexcept { return p; }

namespace RecvStatusEffectPlugin {
struct IMemAlloc { virtual void* v0(); virtual void* Alloc(size_t nSize); };
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538->Alloc(sz);
}

struct RecvTable;
struct RecvProp;
using RecvVarProxyFn = void (*)();
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements;
    const char* m_pParentArrayPropName;

    FORCEINLINE void InitZero() {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }
    FORCEINLINE RecvProp() { InitZero(); }
    FORCEINLINE RecvProp(const char* name) {
        InitZero();
        m_nFlags = 0; m_nSize = 4; m_nExtra10 = 0;
        m_pVarName = name; m_RecvType = 0; m_Offset = 0; m_nBits = 0; m_ProxyFn = nullptr;
    }
    struct TInt {};
    FORCEINLINE RecvProp(TInt, const char* name, s32 offset, RecvVarProxyFn proxy) {
        memset(this, 0, 0x68);
        m_nElements = 1; m_pVarName = name; m_ElementStride = -1; m_ProxyFn = proxy;
        m_Offset = offset; m_nFlags = 0; m_nSize = 4; m_nExtra10 = 0; m_RecvType = 0; m_nBits = 0;
    }
    struct TDT {};
    FORCEINLINE RecvProp(TDT, const char* name, RecvTable* table, RecvVarProxyFn dtProxy) {
        memset(this, 0, 0x68);
        m_nElements = 1; m_ElementStride = -1;
        m_Offset = 0; m_nFlags = 0; m_pVarName = name; m_RecvType = 10; m_nBits = 0;
        m_DataTableProxyFn = dtProxy; m_pDataTable = table;
    }
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 nameLen, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        RecvProp p;
        p.m_nElements = 1; p.m_ElementStride = -1;
        p.m_pVarName = name; p.m_Offset = offset; p.m_RecvType = 10; p.m_DataTableProxyFn = dtProxy; p.m_nFlags = 0;
        RecvProp* arr = (RecvProp*)MemAlloc(sizeof(RecvProp));
        if (arr) new (arr) RecvProp(); else arr = nullptr;
        char* nameCopy = (char*)MemAlloc(nameLen);
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;
        arr[0] = elemProp;
        arr[0].m_Offset = (arr[0].m_nBits & 0x10) ? offset : 0;
        IMemAlloc* m = g_pMemAlloc_14D40B538;
        arr[0].m_pVarName = elemNames[0];
        arr[0].m_pParentArrayPropName = nameCopy;
        if (!m) { m = CreateGlobalMemAlloc_140462930(); g_pMemAlloc_14D40B538 = m; }
        RecvTable* tbl = (RecvTable*)m->Alloc(0x4e0);
        if (tbl) InitRecvTable_1405A7AA0(tbl, arr, 1, name); else tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
struct RecvTable { u8 pad[0x4e0]; };

extern "C" void Proxy_140744890();
extern "C" void Proxy_1405A8010();
extern "C" const char* g_ElemNames_141315840[];
extern "C" RecvTable g_RecvTable_14232DF40;
extern "C" RecvTable g_RecvTable_14232CFC0;
extern "C" RecvTable g_RecvTable_14232A210;
extern "C" s32 g_ClassSize_14232A6CC;
} // namespace RecvStatusEffectPlugin

using namespace RecvStatusEffectPlugin;

// @decomp va=0x1408a0b00 symbol=ClientClassInit_StatusEffectPlugin status=cleaned name=ClientClassInit<DT_StatusEffectPlugin> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_StatusEffectPlugin() {
    g_ClassSize_14232A6CC = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TInt(), "m_hOwnerEntity", 0x43c, Proxy_140744890),
        RecvProp::MakeArr("m_statusEffectsTimedPluginNV", 0xa00, 29, RecvProp(RecvProp::TDT(), "m_statusEffectsTimedPluginNV", &g_RecvTable_14232DF40, Proxy_1405A8010), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr("m_statusEffectsEndlessPluginNV", 0xa18, 31, RecvProp(RecvProp::TDT(), "m_statusEffectsEndlessPluginNV", &g_RecvTable_14232CFC0, Proxy_1405A8010), Proxy_1405A8010, g_ElemNames_141315840),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_14232A210, props + 1, 3, "DT_StatusEffectPlugin");
    return 1;
}
