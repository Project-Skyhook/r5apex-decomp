#include <intrin.h>
#include "tier0/platform.h"

extern "C" bool g_InUI_167F507EE;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" const char* ModelName_1407DC230(u8*);

// @decomp va=0x140624dd0 symbol=DestroyClientEntity_140624DD0 status=cleaned name=DestroyClientEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientEntity_140624DD0(u8* self)
{
    if (!self)
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
    if (!self || !self[0x520])
    {
        Warning_1408DDB70("You cannot destroy a server entity in client script");
        return;
    }
    bool ui = g_InUI_167F507EE;
    _ReadBarrier();
    if (ui)
    {
        using Get = u8* (*)(u8*);
        using Query = bool (*)(u8*);
        u8* model = (*reinterpret_cast<Get**>(self))[0x110 / 8](self);
        if (model && !(*reinterpret_cast<Query**>(model))[0x7c0 / 8](model))
        {
            Warning_1408DDB70("Cannot destroy this model (%s) from within UI script; call MakeSafeForUIScriptHack() when creating it if this is intentional", ModelName_1407DC230(self));
            return;
        }
    }
    if (!self[0x185])
    {
        using Release = void (*)(u8*);
        (*reinterpret_cast<Release**>(self + 0x18))[2](self + 0x18);
    }
}
