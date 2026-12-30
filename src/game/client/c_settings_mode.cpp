#include "tier0/platform.h"

namespace
{
struct Command
{
    int reserved, count;
    u8 reserved08[0x408];
    const char* arguments[64];
};
struct Settings
{
    u8 reserved[21];
    u8 mode : 2;
    u8 flags : 6;
    u8 reserved16[38];
};
struct Interface
{
    struct Methods
    {
        void* reserved[48];
        const Settings* (*GetSettings)(Interface*);
        void (*SetSettings)(Interface*, const Settings*);
    }* methods;
};
extern "C" Interface* g_Interface_14D40B378;
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x140759540 symbol=SetClientMode_140759540 status=cleaned name=SetClientMode subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientMode_140759540(const Command* command)
{
    if (command->count != 2)
        return;
    int value = ParseInt_1411ADD80(command->arguments[1]);
    Interface* api = g_Interface_14D40B378;
    Settings settings = *api->methods->GetSettings(api);
    if (value < 0)
        value = 0;
    settings.mode = value < 2 ? value : 2;
    api = g_Interface_14D40B378;
    api->methods->SetSettings(api, &settings);
}
