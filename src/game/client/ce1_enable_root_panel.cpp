#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::EnableWithRootPanel.
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots00[15];
        void (*RequestFocus)(Panel*, int);
        void* slots80[22];
        void (*SetVisible)(Panel*, bool);
        void* slots138[9];
        void (*SetParent)(Panel*, Panel*);
        void* slots188[19];
        void (*SetViewportScheme)(Panel*, int);
        void* slots228[72];
        void (*SetKeyboardInputEnabled)(Panel*, bool);
        void* slots470[3];
        bool (*IsKeyboardInputEnabled)(Panel*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[67];
        void (*SetSurfaceScheme)(Surface*, int);
    }* methods;
};
struct ClientMode
{
    struct Methods
    {
        void* reserved[8];
        void (*Layout)(ClientMode*, bool);
    }* methods;
    byte reserved08[8];
    Panel* viewport;
    byte reserved18[4];
    int scheme;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1405cda70 symbol=EnableWithRootPanel_1405CDA70 status=cleaned name=ClientModeShared::EnableWithRootPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void EnableWithRootPanel_1405CDA70(ClientMode* clientMode, Panel* root)
{
    if (root)
        clientMode->viewport->methods->SetParent(clientMode->viewport, root);

    clientMode->viewport->methods->SetKeyboardInputEnabled(clientMode->viewport, true);
    clientMode->viewport->methods->SetViewportScheme(clientMode->viewport, clientMode->scheme);
    g_Surface_14D40B3B0->methods->SetSurfaceScheme(g_Surface_14D40B3B0, clientMode->scheme);
    clientMode->viewport->methods->SetVisible(clientMode->viewport, true);
    if (clientMode->viewport->methods->IsKeyboardInputEnabled(clientMode->viewport))
        clientMode->viewport->methods->RequestFocus(clientMode->viewport, 0);
    clientMode->methods->Layout(clientMode, false);
}
