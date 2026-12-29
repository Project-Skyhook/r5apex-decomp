// Source Engine vgui: RecursiveLayout and RecursiveThink helpers.
#include "tier0/platform.h"

namespace
{
struct Client
{
    struct Methods
    {
        void* slots[2];
        void (*Think)(Client*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* slots[36];
        void (*Layout)(Panel*);
        void* slot37;
        bool (*Visible)(Panel*);
        void* pad[3];
        int (*Count)(Panel*);
        Panel* (*Child)(Panel*, int);
    }* methods;
    byte reserved[56];
    Client* client;
};
}

// @decomp va=0x140517eb0 symbol=RecursiveLayout_140517EB0 status=cleaned name=RecursiveLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RecursiveLayout_140517EB0(void* surface, Panel* panel)
{
    panel->methods->Layout(panel);
    for (int i = 0; i < panel->methods->Count(panel); ++i)
    {
        Panel* child = panel->methods->Child(panel, i);
        if (child->methods->Visible(child))
            RecursiveLayout_140517EB0(surface, child);
    }
}

// @decomp va=0x140517f50 symbol=RecursiveThink_140517F50 status=cleaned name=RecursiveThink subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RecursiveThink_140517F50(void* surface, Panel* panel)
{
    panel->client->methods->Think(panel->client);
    for (int i = 0; i < panel->methods->Count(panel); ++i)
    {
        Panel* child = panel->methods->Child(panel, i);
        if (child->methods->Visible(child))
            RecursiveThink_140517F50(surface, child);
    }
}
