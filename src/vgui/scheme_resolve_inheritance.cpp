#include "tier0/platform.h"

namespace
{
struct IKeyValuesSystem
{
    void** vtable;
    void FreeKeyValuesMemory(void* ptr)
    {
        typedef void (*Fn)(IKeyValuesSystem*, void*);
        (*(Fn*)((u8*)vtable + 0x10))(this, ptr);
    }
};

struct KeyValuesRaw
{
    u32           m_iKeyName; // +0x00
    u8            pad_04[0x04];
    const char*   m_pStr;     // +0x08
    const wchar_t* m_pWStr;   // +0x10
    s64           m_nVal;     // +0x18
    u8            pad_20[0x08];
    s8            m_nType;    // +0x28
    u8            pad_29;
    u16           m_nSymHi;   // +0x2A
    u8            pad_2C[0x04];
    KeyValuesRaw* m_pPeer;    // +0x30
    KeyValuesRaw* m_pSub;     // +0x38
};
struct IScheme
{
    void** vtable;
    KeyValuesRaw* GetKV40(const char* name)
    {
        typedef KeyValuesRaw* (*Fn)(IScheme*, const char*);
        return (*(Fn*)((u8*)vtable + 0x40))(this, name);
    }
};

extern "C"
{
    extern IKeyValuesSystem g_KVAlloc_141f105c0;
    extern KeyValuesRaw*    KV_FindKey_1404744e0(void* kv, const char* key, bool create);
    extern const char*      KV_GetString_140474ae0(void* kv, const char* key, const char* def);
    extern KeyValuesRaw*    KV_MakeCopy_140475760(KeyValuesRaw* kv);
    extern void             KeyValues_Clear_140473210(void* kv);
    extern void             KV_RemoveSubKey_140474890(KeyValuesRaw* parent, KeyValuesRaw* sub);
}
static __forceinline void KV_AddSubKey(KeyValuesRaw* parent, KeyValuesRaw* child)
{
    KeyValuesRaw* cur = parent->m_pSub;
    if (!cur)
    {
        parent->m_pSub = child;
        return;
    }
    do {
        auto* next = cur ? cur->m_pPeer : nullptr;
        if (!next)
            break;
        cur = next;
    } while (true);
    cur->m_pPeer = child;
}

static __forceinline KeyValuesRaw* KV_FindBySym(KeyValuesRaw* parent, u32 sym)
{
    for (KeyValuesRaw* cur = parent->m_pSub; cur; cur = cur->m_pPeer)
    {
        if ((cur->m_iKeyName & 0xFFFFFFu) == sym)
            return cur;
    }
    return nullptr;
}
}

// @decomp va=0x140524790 symbol=Scheme_ResolveInheritance status=cleaned name=Scheme_ResolveInheritance subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Scheme_ResolveInheritance(IScheme* self, KeyValuesRaw* kv, KeyValuesRaw** stack, s32 depth)
{
    KeyValuesRaw* inheritKey = KV_FindKey_1404744e0(kv, "InheritProperties", false);
    if (!inheritKey || depth >= 16)
        return;
    stack[depth++] = kv;
    const char* name = KV_GetString_140474ae0(kv, "InheritProperties", nullptr);
    KeyValuesRaw* base = self->GetKV40(name);
    KV_RemoveSubKey_140474890(kv, inheritKey);
    KeyValues_Clear_140473210(inheritKey);
    g_KVAlloc_141f105c0.FreeKeyValuesMemory(inheritKey);
    if (!base)
        return;
    for (s32 i = 0; i < depth; ++i)
    {
        if (stack[i] == base)
            return;
    }
    Scheme_ResolveInheritance(self, base, stack, depth);
    for (KeyValuesRaw* prop = base->m_pSub; prop; prop = prop->m_pPeer)
    {
        if (!KV_FindBySym(kv, static_cast<volatile KeyValuesRaw*>(prop)->m_iKeyName & 0xFFFFFFu))
            KV_AddSubKey(kv, KV_MakeCopy_140475760(prop));
    }
}
