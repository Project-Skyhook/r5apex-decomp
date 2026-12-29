#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InitFunctionProxy, InitBinaryFunctionProxy.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues;

struct Material
{
    struct Methods
    {
        void* reserved[100];
        short (*FindVar)(Material*, const char*, const int*, int, int, int*);
    }* methods;
};

struct FunctionProxy
{
    byte base[0x20];
    short source1;
    short source2;
    int source1Type;
    int source2Type;
};

extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" bool InitResultVar_1406E7910(void*, Material*, KeyValues*);
}

// @decomp va=0x1406e7d10 symbol=InitFunctionProxy_1406E7D10 status=cleaned name=InitFunctionProxy subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitFunctionProxy_1406E7D10(FunctionProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;

    const char* name = GetString_140474AE0(config, "srcVar1", "");
    if (!name)
        return false;

    int types[] = {0, 1, 2, 3, 4};
    proxy->source1 = material->methods->FindVar(material, name, types, 5, 0, &proxy->source1Type);
    if (proxy->source1 == -1)
        return false;

    name = GetString_140474AE0(config, "srcVar2", "");
    if (name && *name)
    {
        proxy->source2 = material->methods->FindVar(material, name, types, 5, 0, &proxy->source2Type);
        if (proxy->source2 == -1)
            return false;
    }
    else
    {
        proxy->source2 = -1;
    }

    return true;
}

// @decomp va=0x1407072d0 symbol=InitBinaryFunctionProxy status=cleaned name=InitBinaryFunctionProxy subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitBinaryFunctionProxy(FunctionProxy* proxy, Material* material, KeyValues* config)
{
    return InitFunctionProxy_1406E7D10(proxy, material, config) && proxy->source2 != -1;
}
