// CConVarCheckButton::SetSelected posts a ButtonToggled KeyValues message with the new state.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    u32 m_iKeyName;
    u8 pad_04[0x14];
    union
    {
        s32 m_iValue;
        void* m_pValue;
        char* m_sValue;
    };
    u8 pad_20[0x08];
    u8 m_iDataType;
    u8 pad_29[0x27];
};

struct IKeyValuesSystem
{
    struct Methods
    {
        void* slot0;
        void* (*AllocKeyValuesMemory)(IKeyValuesSystem*, size_t);
        void* slots[8];
        int (*GetSymbolForStringCaseSensitive)(IKeyValuesSystem*, int*, const char*, bool);
    }* methods;
};

extern "C" IKeyValuesSystem g_Global_141F105C0;
extern "C" KeyValues* sub_1404744E0(KeyValues*, const char*, bool);

struct ToggleButton
{
    void** vtbl;

    void v284() { reinterpret_cast<void (*)(ToggleButton*)>(vtbl[284])(this); }
    void v286(bool b) { reinterpret_cast<void (*)(ToggleButton*, bool)>(vtbl[286])(this, b); }
    void v300() { reinterpret_cast<void (*)(ToggleButton*)>(vtbl[300])(this); }
    bool v287() { return reinterpret_cast<bool (*)(ToggleButton*)>(vtbl[287])(this); }
    void v56(KeyValues* kv) { reinterpret_cast<void (*)(ToggleButton*, KeyValues*)>(vtbl[56])(this, kv); }
    void v5() { reinterpret_cast<void (*)(ToggleButton*)>(vtbl[5])(this); }
};

static FORCEINLINE void KV_SetInt(KeyValues* kv, const char* key, s32 value)
{
    KeyValues* dat = sub_1404744E0(kv, key, true);
    if (dat)
    {
        dat->m_iValue = value;
        dat->m_iDataType = 2;
    }
}

static FORCEINLINE KeyValues* CreateKV(const char* name)
{
    KeyValues* kv = static_cast<KeyValues*>(
        g_Global_141F105C0.methods->AllocKeyValuesMemory(&g_Global_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->m_iKeyName &= 0xFF000000u;
        reinterpret_cast<u8*>(kv)[3] = 0;
        int sym2 = -1;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(kv) + 0x28) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x38) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x30) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x40) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x08) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x10) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x18) = 0;
        int sym = g_Global_141F105C0.methods->GetSymbolForStringCaseSensitive(&g_Global_141F105C0, &sym2, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xFF000000u) | (static_cast<u32>(sym2) & 0x00FFFFFFu);
        reinterpret_cast<u8*>(kv)[3] = static_cast<u8>(sym);
        *reinterpret_cast<u16*>(reinterpret_cast<u8*>(kv) + 0x2A) = static_cast<u16>(sym >> 8);
        return kv;
    }
    return nullptr;
}
}

// @decomp va=0x140501c30 symbol=CConVarCheckButton_vfunc_321_140501C30 status=cleaned name=CConVarCheckButton::vfunc_321 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CConVarCheckButton_vfunc_321_140501C30(ToggleButton* self, bool selected)
{
    self->v284();
    self->v286(selected);
    self->v300();
    KeyValues* msg = CreateKV("ButtonToggled");
    KV_SetInt(msg, "state", self->v287());
    self->v56(msg);
    self->v5();
}
