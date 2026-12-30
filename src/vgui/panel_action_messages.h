#pragma once

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct VirtualObj {
    void** vtbl;
};

struct IKeyValuesSystem {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystem*, s32)>(vtbl[0x08 / 8])(this, size);
    }
    s32 GetSymbolForString(s32* pHash, const char* name, bool bCreate) {
        return reinterpret_cast<s32 (*)(IKeyValuesSystem*, s32*, const char*, bool)>(vtbl[0x50 / 8])(
            this, pHash, name, bCreate);
    }
};

extern "C" {
    extern IKeyValuesSystem g_KeyValuesSystem_141F105C0;
    extern VirtualObj g_VGuiMsg_1641E5740;
    extern VirtualObj* g_pVGuiMsg_14D40B3C0;
    void Shared_140498F70(void* self);
    void MenuItem_1404BD4A0(void* self);
}
struct KeyValues {
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive : 8;
    u32 pad04;
    void* m_sValue;
    void* m_wsValue;
    void* m_pPeer;
    u64 pad20;
    u32 info;
    u32 pad2C;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    u64 pad48;

    FORCEINLINE KeyValues(const char* name) {
        m_iKeyName = 0;
        m_iKeyNameCaseSensitive = 0;
        info = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        s32 hash = -1;
        s32 sym = g_KeyValuesSystem_141F105C0.GetSymbolForString(&hash, name, true);
        m_iKeyName = static_cast<u32>(hash);
        m_iKeyNameCaseSensitive = static_cast<u8>(sym);
        s16 symbol = static_cast<s16>(sym >> 8);
        memcpy(reinterpret_cast<u8*>(&info) + 2, &symbol, sizeof(symbol));
    }

    FORCEINLINE static void* operator new(size_t sz) {
        return g_KeyValuesSystem_141F105C0.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};
extern "C" KeyValues* KeyValues_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

struct UtlVecInt {
    s32* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Size;
};

struct ListElem {
    u64 pad00;
    s32 next;
    s32 prev;
}; // 0x10

struct ListViewItemSlot {
    u8* item;
    u64 pad08;
};

extern "C" {
    void ListViewItem_Update_1404B7C00(void* item);
    void UtlVecInt_Grow_1401E9C50(void* vec, s64 extra);
}
static FORCEINLINE void AddToTailInt(UtlVecInt* vec, s32 val) {
    int idx = vec->m_Size;
    s64 extra = idx + 1 - vec->m_nAllocationCount;
    int size = idx;
    if (extra > 0) {
        UtlVecInt_Grow_1401E9C50(vec, extra);
        size = vec->m_Size;
    }
    vec->m_Size = size + 1;
    vec->m_pMemory[idx] = val;
}

struct UtlVecPtr {
    u64* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Size;
};

extern "C" {
    void UtlVecPtr_Remove_14038D5C0(void* vec, s32 idx);
    void UtlVecPtr_AddToTail_14029F440(void* vec);
}
}
