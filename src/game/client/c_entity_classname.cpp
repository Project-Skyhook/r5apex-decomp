#include "tier0/platform.h"

#include <string.h>

namespace
{
struct NetworkClass { byte pad[0x30]; const char* name; };
struct DataMap { byte pad[0x10]; const char* name; };
struct Entity
{
    struct Methods
    {
        void* pad[15];
        DataMap* (*GetDataMap)(Entity*);
    }* methods;
    byte pad[16];
    struct Networkable
    {
        struct Methods
        {
            void* pad[3];
            NetworkClass* (*GetClass)(Networkable*);
        }* methods;
    } network;
};
struct Factory
{
    struct Methods
    {
        void* pad[2];
        const char* (*Lookup)(Factory*, const char*);
    }* methods;
};
extern "C" Factory* GetClassMap_1405C4DE0();
extern "C" byte* TypeInfo_14119FBC0(Entity*);
extern "C" const char* TypeName_14119F380(byte*, void*);
extern "C" byte g_Names_1428B2590[];
extern "C" char g_ClassName_16A29BF00[256];
}

// @decomp va=0x140620990 symbol=GetClientClassName_140620990 status=cleaned name=GetClientClassName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetClientClassName_140620990(Entity* self)
{
    g_ClassName_16A29BF00[0] = 0;
    auto net = self->network.methods->GetClass(&self->network);
    if (net && net->name)
        return net->name;
    const char* name = nullptr;
    if (self->methods->GetDataMap(self))
    {
        auto factory = GetClassMap_1405C4DE0();
        name = factory->methods->Lookup(factory, self->methods->GetDataMap(self)->name);
    }
    if (!name || !*name)
        name = TypeName_14119F380(TypeInfo_14119FBC0(self) + 8, g_Names_1428B2590);
    strncpy(g_ClassName_16A29BF00, name, sizeof(g_ClassName_16A29BF00));
    g_ClassName_16A29BF00[255] = 0;
    return g_ClassName_16A29BF00;
}
