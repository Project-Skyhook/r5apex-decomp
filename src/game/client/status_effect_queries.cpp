#include "tier0/platform.h"

struct Entity;
extern "C" int EffectCount_14D4D96B4;
extern "C" const char NullEntity_141460850[];
extern "C" const char InvalidEffect_14145FEB0[];
extern "C" const char EffectEnum_14131A388[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void ReadEffect_14089D7C0(Entity*, int, float*, float*, bool);

template<bool Second, bool Alternate>
static FORCEINLINE float QueryEffect(Entity* entity, int index)
{
    if (!entity)
    {
        ReportError_1408DDB70(NullEntity_141460850);
        return 0;
    }
    if (index < 0 || index >= EffectCount_14D4D96B4)
    {
        ReportError_1408DDB70(InvalidEffect_14145FEB0, index, EffectEnum_14131A388);
        return 0;
    }

    float first = 0;
    float second = 0;
    ReadEffect_14089D7C0(entity, index, &first, &second, Alternate);
    return Second ? second : first;
}

// @decomp va=0x14089dd90 symbol=Client_QueryEffect_14089DD90 status=cleaned name=sub_14089dd90 subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_QueryEffect_14089DD90(Entity* entity, int index)
{
    return QueryEffect<false, false>(entity, index);
}

// @decomp va=0x14089de10 symbol=Client_QueryEffect_14089DE10 status=cleaned name=sub_14089de10 subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_QueryEffect_14089DE10(Entity* entity, int index)
{
    return QueryEffect<true, false>(entity, index);
}

// @decomp va=0x14089de90 symbol=Client_QueryEffect_14089DE90 status=cleaned name=sub_14089de90 subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_QueryEffect_14089DE90(Entity* entity, int index)
{
    return QueryEffect<false, true>(entity, index);
}

// @decomp va=0x14089df10 symbol=Client_QueryEffect_14089DF10 status=cleaned name=sub_14089df10 subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_QueryEffect_14089DF10(Entity* entity, int index)
{
    return QueryEffect<true, true>(entity, index);
}

// @decomp va=0x14089dad0 symbol=Client_ReadEffect_14089DAD0 status=cleaned name=sub_14089dad0 subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_ReadEffect_14089DAD0(Entity* entity, int index)
{
    float first = 0;
    float second = 0;
    ReadEffect_14089D7C0(entity, index, &first, &second, false);
    return first;
}
