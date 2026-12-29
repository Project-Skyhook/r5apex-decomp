#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CLessOrEqualProxy::vfunc_0 (InitLessOrEqualProxy).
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

struct LessOrEqualProxy
{
    byte base[0x22];
    short compareVar;
    byte padding[0xc];
    short lessEqualVar;
    short greaterVar;
    int lessEqualType;
    int greaterType;
};

extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" bool InitFunctionProxy_1406E7D10(void*, Material*, KeyValues*);
}

// @decomp va=0x140708df0 symbol=InitLessOrEqualProxy status=cleaned name=CLessOrEqualProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitLessOrEqualProxy(LessOrEqualProxy* proxy, Material* material, KeyValues* config)
{
    const char* name = GetString_140474AE0(config, "lessEqualVar", "");
    if (!name)
        return false;

    int types[] = {0, 1, 2, 3, 4};
    proxy->lessEqualVar = material->methods->FindVar(material, name, types, 5, 0, &proxy->lessEqualType);
    if (proxy->lessEqualVar == -1)
        return false;

    name = GetString_140474AE0(config, "greaterVar", "");
    if (!name)
        return false;

    proxy->greaterVar = material->methods->FindVar(material, name, types, 5, 0, &proxy->greaterType);
    if (proxy->greaterVar == -1)
        return false;

    return InitFunctionProxy_1406E7D10(proxy, material, config) && proxy->compareVar != -1;
}
