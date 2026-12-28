// @decomp-flags /d2scheduler-
#include "vscript/script_instance.h"

using namespace ScriptBinding;

namespace HudPanelBinding
{
struct Element
{
    u8 pad[0x28];
    void* panel;
    u8 reserved[0x78];
    u32 flags;
    u8 gap[0x70];
    bool enabled;
    u8 tail[0x17];
    volatile u8 rgba[4];
};

extern "C" int Hud_GetIndexed_140984920(Element*, int);
extern "C" const SQTypeTag g_hudElementType_142337A70;
extern "C" const char g_invalidHudElement_141499160[];
extern "C" void SQ_ReportError_1408DDB70(const char*, ...);

static FORCEINLINE Element* Lookup(Value* obj)
{
    return obj ? static_cast<Element*>(CastType(obj, obj, &g_hudElementType_142337A70)) : nullptr;
}
}

using namespace HudPanelBinding;

// @decomp va=0x140984030 symbol=Hud_ClearEnabled_984030 status=cleaned name=sub_140984030 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_ClearEnabled_984030(Value* obj)
{
    Element* self = Lookup(obj);
    if (!self)
        return SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    self->enabled = false;
    self->flags &= ~1u;
}

// @decomp va=0x1409848d0 symbol=Hud_GetIndexed_9848D0 status=cleaned name=sub_1409848d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_GetIndexed_9848D0(Value* obj, int index)
{
    Element* self = Lookup(obj);
    if (self)
        return Hud_GetIndexed_140984920(self, index);
    SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return 0;
}

// @decomp va=0x140982040 symbol=Hud_SetAlpha_982040 status=cleaned name=sub_140982040 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetAlpha_982040(Element* self, u8 alpha)
{
    u8 b = self->rgba[2];
    u8 g = self->rgba[1];
    u8 r = self->rgba[0];
    self->rgba[0] = r;
    self->rgba[1] = g;
    self->rgba[2] = b;
    self->rgba[3] = alpha;
}
