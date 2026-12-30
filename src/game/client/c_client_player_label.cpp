// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Player { byte reserved[0x38]; int index; };
struct Engine
{
    struct Methods
    {
        void* reserved[0x508 / 8];
        bool (*UsePlayerName)(Engine*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" void* g_PlayerNames_14D414740;
extern "C" const char* LookupPlayerName(void*, int);
extern "C" const char* LookupPlayerLabel(void*, int);

static DECOMP_NOINLINE const char* PlayerName_14068DB80(void*, int index)
{
    return LookupPlayerName(g_PlayerNames_14D414740, index);
}

static DECOMP_NOINLINE const char* PlayerLabel_14068DC40(void*, int index)
{
    return LookupPlayerLabel(g_PlayerNames_14D414740, index);
}
}

// @decomp va=0x14066d5a0 symbol=GetPlayerLabel_14066D5A0 status=cleaned name=GetPlayerLabel subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlayerLabel_14066D5A0(Player* self)
{
    if (g_Engine_14D415040->methods->UsePlayerName(g_Engine_14D415040))
        return g_PlayerNames_14D414740 ? PlayerName_14068DB80(self, self->index) : "";
    return g_PlayerNames_14D414740 ? PlayerLabel_14068DC40(self, self->index) : "";
}
