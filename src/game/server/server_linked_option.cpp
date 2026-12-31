#include "game/server/entity_handle_resolve.h"

extern "C" float AI_GetOption_ed5ff0(u8*);

// @decomp va=0x140cb6320 size=88 subsys=server_and_world status=cleaned symbol=GetLinkedOption_140CB6320
extern "C" DECOMP_NOINLINE float GetLinkedOption_140CB6320(u8* self)
{
    using GetOption = u8* (*)(u8*);
    u8* option = (*reinterpret_cast<GetOption**>(self))[0xa58 / 8](self);
    if (u8* entity = ServerHandles::ResolveHandle(*reinterpret_cast<u32*>(option + 0x44)))
        return *reinterpret_cast<float*>(entity + 0x2250);
    return AI_GetOption_ed5ff0(self);
}
