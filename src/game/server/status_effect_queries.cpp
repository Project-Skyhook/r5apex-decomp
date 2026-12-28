#include "tier0/platform.h"

struct Entity;
extern "C" int EffectCount_14D4EB698;
extern "C" const char NullEntity_141460850[];
extern "C" const char InvalidEffect_14145FEB0[];
extern "C" const char EffectEnum_14131B180[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void ReadEffect_140C34970(Entity*, int, float*, float*, bool);

template<bool Second, bool Alternate>
static FORCEINLINE float QueryEffect(Entity* entity, int index)
{
    if (!entity)
    {
        ReportError_1408DDB70(NullEntity_141460850);
        return 0;
    }
    if (index < 0 || index >= EffectCount_14D4EB698)
    {
        ReportError_1408DDB70(InvalidEffect_14145FEB0, index, EffectEnum_14131B180);
        return 0;
    }

    float first = 0;
    float second = 0;
    ReadEffect_140C34970(entity, index, &first, &second, Alternate);
    return Second ? second : first;
}

// @decomp va=0x140c350f0 symbol=Server_QueryEffect_140C350F0 status=cleaned name=sub_140c350f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Server_QueryEffect_140C350F0(Entity* entity, int index)
{
    return QueryEffect<false, false>(entity, index);
}

// @decomp va=0x140c35170 symbol=Server_QueryEffect_140C35170 status=cleaned name=sub_140c35170 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Server_QueryEffect_140C35170(Entity* entity, int index)
{
    return QueryEffect<true, false>(entity, index);
}

// @decomp va=0x140c351f0 symbol=Server_QueryEffect_140C351F0 status=cleaned name=sub_140c351f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Server_QueryEffect_140C351F0(Entity* entity, int index)
{
    return QueryEffect<false, true>(entity, index);
}

// @decomp va=0x140c35270 symbol=Server_QueryEffect_140C35270 status=cleaned name=sub_140c35270 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Server_QueryEffect_140C35270(Entity* entity, int index)
{
    return QueryEffect<true, true>(entity, index);
}

// @decomp va=0x140c34d40 symbol=Server_ReadEffect_140C34D40 status=cleaned name=sub_140c34d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Server_ReadEffect_140C34D40(Entity* entity, int index)
{
    float first = 0;
    float second = 0;
    ReadEffect_140C34970(entity, index, &first, &second, false);
    return first;
}

// @decomp va=0x140c34d80 symbol=Server_ReadEffect_140C34D80 status=cleaned name=sub_140c34d80 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Server_ReadEffect_140C34D80(Entity* entity, int index)
{
    float first = 0;
    float second = 0;
    ReadEffect_140C34970(entity, index, &first, &second, false);
    return second;
}
