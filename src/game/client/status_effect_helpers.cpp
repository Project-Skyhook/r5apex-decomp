#include "tier0/platform.h"

namespace ClientEffects
{
struct Entity
{
    u8 reserved[0x520];
    bool clientOnly;
    u8 reserved2[0x2db];
    bool predicted;
};

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" const char NullArgument_141460730[];
extern "C" const char Predicted_141460750[];
extern "C" const char Networked_1414607B0[];
extern "C" bool InPrediction_1423312E8;
extern "C" const char* EntityName_1407DC230(Entity*);
}

using namespace ClientEffects;

// @decomp va=0x14089cb30 symbol=CanModify_14089CB30 status=cleaned name=sub_14089cb30 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CanModify_14089CB30(const char* operation, Entity* entity)
{
    if (!entity)
    {
        ReportError_1408DDB70(NullArgument_141460730, operation);
        return false;
    }
    if (entity->predicted)
    {
        if (!InPrediction_1423312E8)
        {
            ReportError_1408DDB70(Predicted_141460750, operation, EntityName_1407DC230(entity));
            return false;
        }
    }
    else if (!entity->clientOnly)
    {
        ReportError_1408DDB70(Networked_1414607B0, operation, EntityName_1407DC230(entity));
        return false;
    }
    return true;
}
