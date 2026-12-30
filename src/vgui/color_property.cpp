#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Color
{
    u8 r, g, b, a;
};

struct KeyValues
{
    u8 pad00[0x18];
    union {
        s32 m_iValue;
        Color m_Color;
    };
    u8 pad1C[0x0C];
    s8 m_iDataType;
};
struct PropertyDesc
{
    const char* m_pszName;
    u8 pad08[0x20];
    void* (__fastcall* GetPtr)(void* panel); // +0x28
};
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
}

// @decomp va=0x1404ceb00 size=100 status=cleaned symbol=ColorProperty_GetData name=CColorProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ColorProperty_GetData(void* self, void* panel, KeyValues* kv, PropertyDesc* prop)
{
    (void)self;
    Color col = *static_cast<Color*>(prop->GetPtr(panel));
    KeyValues* key = FindKey_1404744E0(kv, prop->m_pszName, true);
    if (key)
    {
        u8 g = static_cast<volatile Color&>(col).g;
        key->m_iDataType = 6;
        _ReadBarrier();
        key->m_Color.g = g;
        key->m_Color.b = col.b;
        key->m_Color.a = col.a;
        key->m_Color.r = col.r;
    }
}
