#include "tier0/platform.h"

static FORCEINLINE void Notify(u8* base, void* arg)
{
    int context;
    void* slot = &context;
    using Send = void (*)(u8*, void*, s32, void**);
    reinterpret_cast<Send>((*reinterpret_cast<void***>(base))[0x18 / 8])(base, arg, 1, &slot);
}

// @decomp va=0x140d37f10 size=70 symbol=CNotifyList_vfunc_1_140D37F10 status=cleaned name=CNotifyList::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNotifyList_vfunc_1_140D37F10(u8* self, void* arg)
{
    u8* base = self - 8;
    Notify(base, arg);
    using Finish = void (*)(u8*, void*);
    reinterpret_cast<Finish>((*reinterpret_cast<void***>(base))[0x20 / 8])(base, arg);
}
