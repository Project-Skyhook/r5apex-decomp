// @decomp-flags /Os
#include "tier0/platform.h"
extern "C" void Register_1407BA140(const char*, int, int);
extern "C" void Register_1407BA1C0(const char*, int);

// @decomp va=0x1407ba2e0 symbol=ClientActivities_RegisterAll status=cleaned name=sub_1407ba2e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientActivities_RegisterAll()
{
#define REGISTER_ACTIVITY(name, id) Register_1407BA140(name, id, 0);
#define REGISTER_EXTENDED_ACTIVITY(name, id) Register_1407BA1C0(name, id);
#include "activity_list.inc"
#undef REGISTER_EXTENDED_ACTIVITY
#undef REGISTER_ACTIVITY
}

extern "C" void Register_140B38DA0(const char*, int, int);
extern "C" void Register_140B38E60(const char*, int);

// @decomp va=0x140b38fc0 symbol=ServerActivities_RegisterAll status=cleaned name=sub_140b38fc0 subsys=particles
extern "C" DECOMP_NOINLINE void ServerActivities_RegisterAll()
{
#define REGISTER_ACTIVITY(name, id) Register_140B38DA0(name, id, 0);
#define REGISTER_EXTENDED_ACTIVITY(name, id) Register_140B38E60(name, id);
#include "activity_list.inc"
#undef REGISTER_EXTENDED_ACTIVITY
#undef REGISTER_ACTIVITY
}
