// Source Engine vscript (codecs/miles): GetEntityDebugString implementation.
#include "tier0/platform.h"


#include <intrin.h>

namespace
{
struct Script { u8 reserved[0x38]; int context; };
extern "C" const char UIPlayer_1415B54D8[];
extern "C" const char Invalid_141353FB0[];
extern "C" const char Format_14146F200[];
extern "C" char ClientText_16A2DD1A0[128];
extern "C" char ServerText_16A3176A0[128];
extern "C" const char* ClientName_1407DC230(u8*);
extern "C" const char* ServerName_140B61E30(u8*);
extern "C" int Print_14047CBE0(char*, size_t, const char*, ...);

static FORCEINLINE bool IsValid(int context, u8* entity)
{
    if (!context)
        return !(entity[0x230] & 1);
    if (*reinterpret_cast<volatile u8*>(entity + 0x731))
        return false;
    return !(entity[0x58] & 1);
}
}

// @decomp va=0x141058ac0 symbol=Miles_GetEntityDebugString_141058AC0 status=cleaned name=GetEntityDebugString subsys=audio_and_miles
extern "C" DECOMP_NOINLINE const char* Miles_GetEntityDebugString_141058AC0(Script* self, u8* entity)
{
    int context = self->context;
    if (!entity)
    {
        if (context == 2)
            return UIPlayer_1415B54D8;
        return Invalid_141353FB0;
    }
    bool valid = IsValid(context, entity);
    _ReadWriteBarrier();
    if (!valid)
        return Invalid_141353FB0;

    if (context)
    {
        int id = *reinterpret_cast<int*>(entity + 0x38);
        Print_14047CBE0(ClientText_16A2DD1A0, 128, Format_14146F200, id, ClientName_1407DC230(entity));
        return ClientText_16A2DD1A0;
    }

    short id = *reinterpret_cast<short*>(entity + 0x58);
    Print_14047CBE0(ServerText_16A3176A0, 128, Format_14146F200, id != -1 ? int(id) : 0, ServerName_140B61E30(entity));
    return ServerText_16A3176A0;
}
