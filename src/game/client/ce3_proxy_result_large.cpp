#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InitResultVar.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues;
struct Material
{
    struct Methods
    {
        void* pad0[41];
        void (*SetFlag)(Material*, int, bool);
        void* pad1[58];
        short (*FindVar)(Material*, const char*, const int*, int, int, int*);
    }* methods;
};
struct Proxy
{
    void* methods;
    Material* material;
    short var;
    int type;
    int component;
};

extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" const char* Find_14119E744(const char*, int);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" int Parse_1411ADE3C(const char*, char**, int);
extern "C" int Compare_140466D30(const char*, const char*);
}

// @decomp va=0x1406e7910 symbol=InitResultVar_1406E7910 status=cleaned name=InitResultVar subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitResultVar_1406E7910(Proxy* proxy, Material* material, KeyValues* config)
{
    const char* name = GetString_140474AE0(config, "resultVar", "");
    if (!name)
        return false;

    char buffer[256];
    if (Find_14119E744(name, '['))
    {
        Copy_1411BD6D0(buffer, name, sizeof(buffer));
        buffer[255] = 0;
        char* bracket = const_cast<char*>(Find_14119E744(buffer, '['));
        *bracket = 0;
        name = buffer;
        char* end;
        proxy->component = Parse_1411ADE3C(bracket + 1, &end, 10);
    }
    else
        proxy->component = -1;

    int types[] = {0, 1, 2, 3, 4};
    proxy->var = material->methods->FindVar(material, name, types, 5, 0, &proxy->type);
    if (proxy->var == -1)
        return false;
    if (!Compare_140466D30(name, "$alpha"))
        material->methods->SetFlag(material, 8, true);
    proxy->material = material;
    return true;
}
