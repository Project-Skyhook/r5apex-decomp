#include "tier0/platform.h"

extern "C" void* Ent5F1_GetSub18_1405F1470(u8*);
extern "C" void InitStudioHeader_1407CA870(u8*);

// @decomp va=0x140609bf0 symbol=GetClientStudioInterface_140609BF0 status=cleaned name=GetClientStudioInterface subsys=client_entities
extern "C" DECOMP_NOINLINE u8* GetClientStudioInterface_140609BF0(u8* self)
{
    if (!Ent5F1_GetSub18_1405F1470(self))
        return nullptr;
    u8* entity = self - 0x10;
    auto& header = *reinterpret_cast<void**>(entity + 0x10e0);
    using Model = void* (*)(u8*);
    if (!header && (*reinterpret_cast<Model**>(self))[11](self))
        InitStudioHeader_1407CA870(entity);
    if (!header)
        return nullptr;
    return entity ? self + 0x18 : nullptr;
}
