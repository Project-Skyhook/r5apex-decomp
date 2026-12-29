// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD element script methods (buttons, sliders, lists, layout)
// ---------------------------------------------------------------------------

struct SQTypeTagHE2
{
    u8 pad_00[0x18];
    SQTypeTagHE2* m_pBase; // +0x18
};

struct SQClassHE2
{
    u8 pad_00[0xa8];
    SQTypeTagHE2* m_pTypeTag; // +0xa8
};

struct SQInstanceHE2
{
    u8 pad_00[0x48];
    SQClassHE2* m_pClass; // +0x48
    void* m_pUserPointer; // +0x50
};

struct SQObjectHE2
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        void* pPtr;
        SQInstanceHE2* pInstance;
    } m_Val;
};


namespace
{
struct Panel
{
    struct Methods
    {
        void* slots0[24];
        const char* (*Name)(Panel*);
        void* slots1[179];
        bool (*IsGrid)(Panel*);
        void* slots2[60];
        void (*SetIndex)(Panel*, int);
    }* methods;
};
struct HudElement
{
    byte pad[0x28];
    Panel* panel;
};
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void* Cast_141056980(void*, const SQObjectHE2*, const SQTypeTagHE2*);
extern "C" SQTypeTagHE2 g_ElementTag_142337A70;
}

// @decomp va=0x140987d80 symbol=HudGrid_SetIndex_140987D80 status=matched name=HudGrid_SetIndex_140987D80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudGrid_SetIndex_140987D80(SQObjectHE2* object, int index)
{
    if (object)
    {
        auto element = static_cast<HudElement*>(Cast_141056980(object, object, &g_ElementTag_142337A70));
        if (element)
        {
            if (!element->panel->methods->IsGrid(element->panel))
                return Warning_1408DDB70("No GridButtonListPanel element with name '%s'.", element->panel->methods->Name(element->panel));
            return element->panel->methods->SetIndex(element->panel, index);
        }
    }
    Warning_1408DDB70("First parameter is not a hud element");
}
