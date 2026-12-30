// @decomp-ltcg
// @decomp-flags /fp:precise
// ClientModeFullscreen::InitViewport allocates and registers the FullscreenViewport panel.
#include "tier0/memalloc.h"

namespace
{
struct RegistryEntry { u8 pad00[0x20]; void* base; void* factory; };
struct MessageEntry  { u8 pad00[0x28]; void* base; void* factory; };
struct VariableEntry { u8 pad00[0x28]; void* base; u8 pad30[0x40]; void* factory; };

extern "C"
{
    extern void* g_ClientUI_14D415018;
    extern u8 g_ViewportMethods_1413D2AC0[];
    extern u8 g_ViewportInterface_1413CB0C8[];
    extern u8 g_MessagesRegistered_1696CCDB8;
    extern u8 g_ClassRegistered_1696D04FC;
    extern u8 g_VariablesRegistered_1696DCE44;
    extern void g_CreateFullscreenViewport_1405CE1C0();

    void MemSet_14119FFD0(void*, int, size_t);
    void ConstructBaseViewport_140A6BE80(void*);
    void* GetMessageMap_1404D4770();
    MessageEntry* RegisterMessages_1404D4190(void*, const char*);
    void* GetPanelRegistry_140489E10();
    RegistryEntry* RegisterPanel_140489AF0(void*, const char*);
    void* GetVariableMap_1404D4800();
    VariableEntry* RegisterVariables_1404D4540(void*, const char*);
}

struct FullscreenViewport
{
    struct Methods
    {
        void* slots[267];
        void (*Init)(FullscreenViewport*, void*);
    }* methods;
    u8 pad08[0x2C8];
    void* iface;
    u8 pad2D8[0xB0];

    FORCEINLINE FullscreenViewport* Construct()
    {
        ConstructBaseViewport_140A6BE80(this);
        this->methods = reinterpret_cast<Methods*>(g_ViewportMethods_1413D2AC0);
        this->iface = g_ViewportInterface_1413CB0C8;

        if (!g_MessagesRegistered_1696CCDB8)
        {
            g_MessagesRegistered_1696CCDB8 = 1;
            auto entry = RegisterMessages_1404D4190(GetMessageMap_1404D4770(), "FullscreenViewport");
            entry->factory = reinterpret_cast<void*>(&g_CreateFullscreenViewport_1405CE1C0);
            entry->base = RegisterMessages_1404D4190(GetMessageMap_1404D4770(), "CBaseViewport");
        }
        if (!g_ClassRegistered_1696D04FC)
        {
            g_ClassRegistered_1696D04FC = 1;
            auto entry = RegisterPanel_140489AF0(GetPanelRegistry_140489E10(), "FullscreenViewport");
            entry->factory = reinterpret_cast<void*>(&g_CreateFullscreenViewport_1405CE1C0);
            entry->base = RegisterPanel_140489AF0(GetPanelRegistry_140489E10(), "CBaseViewport");
        }
        if (!g_VariablesRegistered_1696DCE44)
        {
            g_VariablesRegistered_1696DCE44 = 1;
            auto entry = RegisterVariables_1404D4540(GetVariableMap_1404D4800(), "FullscreenViewport");
            entry->factory = reinterpret_cast<void*>(&g_CreateFullscreenViewport_1405CE1C0);
            entry->base = RegisterVariables_1404D4540(GetVariableMap_1404D4800(), "CBaseViewport");
        }
        return this;
    }
};
static_assert(sizeof(FullscreenViewport) == 0x388, "FullscreenViewport size");

struct ClientMode
{
    void* pad[2];
    FullscreenViewport* viewport;
};
}

// @decomp va=0x1405ce310 symbol=ClientModeFullscreen_InitViewport_1405CE310 status=cleaned name=ClientModeFullscreen::InitViewport subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeFullscreen_InitViewport_1405CE310(ClientMode* self)
{
    FullscreenViewport* vp = static_cast<FullscreenViewport*>(MemAlloc_Get()->AllocImpl(sizeof(FullscreenViewport)));
    FullscreenViewport* viewport;
    if (vp)
    {
        MemSet_14119FFD0(vp, 0, sizeof(FullscreenViewport));
        viewport = vp->Construct();
    }
    else
        viewport = nullptr;
    void* arg = g_ClientUI_14D415018;
    self->viewport = viewport;
    viewport->methods->Init(viewport, arg);
}
