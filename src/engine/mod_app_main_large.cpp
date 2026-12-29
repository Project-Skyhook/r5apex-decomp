// Source Engine: Runs the main loop entry for CModAppSystemGroup.
#include "tier0/platform.h"

struct Engine
{
    struct VTable
    {
        void *reserved;
        bool (*Load)(Engine *, bool, void *);
        void (*Unload)(Engine *);
        void *pad[6];
        void (*SetMode)(Engine *, int);
    } *vtable;
};

struct Server
{
    struct VTable
    {
        void *pad[9];
        void (*Run)(Server *);
    } *vtable;
};

struct ModAppSystemGroup
{
    char pad[0xa8];
    bool dedicated;
};

extern Engine g_Engine_141741BA0;
extern Server *g_Server_14C119C10;
extern void *g_BaseDir_160676EC0;
extern "C" bool MainLoop_140343590();
extern "C" void Shutdown_140308F60();

// @decomp va=0x140345130 symbol=CModAppSystemGroup_Main_140345130 status=cleaned name=CModAppSystemGroup__Main subsys=engine_core
extern "C" DECOMP_NOINLINE int CModAppSystemGroup_Main_140345130(ModAppSystemGroup *app)
{
    int result = 3;
    if (app->dedicated)
    {
        if (g_Engine_141741BA0.vtable->Load(&g_Engine_141741BA0, true, g_BaseDir_160676EC0))
        {
            g_Server_14C119C10->vtable->Run(g_Server_14C119C10);
            Shutdown_140308F60();
        }
    }
    else
    {
        g_Engine_141741BA0.vtable->SetMode(&g_Engine_141741BA0, 0);
        if (g_Engine_141741BA0.vtable->Load(&g_Engine_141741BA0, false, g_BaseDir_160676EC0))
        {
            if (MainLoop_140343590())
                result = 4;
            g_Engine_141741BA0.vtable->Unload(&g_Engine_141741BA0);
            Shutdown_140308F60();
        }
    }
    return result;
}
