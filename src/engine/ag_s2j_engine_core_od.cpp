// @decomp-remove-flags /O2 /Ob2 /Oi /Ot /GL /fp:fast
// @decomp-flags /Od /fp:precise
// Source Engine: Server DLL interface loader (unoptimized /Od).

#include "tier0/platform.h"

extern "C"
{
    typedef void* (__cdecl *CreateInterfaceFn_S2J)(const char* name, s32* retCode);
    struct FileSystemVtbl_S2J
    {
        u8 pad00[0xf8];
        void (__fastcall *UnloadModule)(void* self, void* mod);
    };
    struct FileSystem_S2J
    {
        FileSystemVtbl_S2J* vtbl;
    };
    extern CreateInterfaceFn_S2J g_fnServerFactory_S2J;         // 0x14b3800d8
    extern void* g_pServerGameEnts_S2J;                         // 0x14b37de78
    extern void* g_pServerGameClients_S2J;                      // 0x14b383428
    extern s32 g_nServerGameClientsVersion_S2J;                 // 0x14b37dea4
    extern void* g_pServerModule_S2J;                           // 0x14b383120
    extern void* g_pServerGameDLL_S2J;                          // 0x141732048
    extern FileSystem_S2J* g_pFileSystem_S2J;                   // 0x14171a598
    extern CreateInterfaceFn_S2J __fastcall SV_LoadFactory(void); // 0x140472c60
    extern void* __cdecl operator_new_S2J(size_t size);         // 0x1401b31c0
    extern void* __fastcall ConVar_Ctor_S2J(void* self, const char* name, const char* defVal, s32 flags, const char* help); // 0x14046fb50
}

// @decomp va=0x1402961e0 symbol=SV_LoadServerInterfaces status=cleaned name=sub_1402961e0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool SV_LoadServerInterfaces(void* ctx)
{
    void* mod = nullptr;
    g_fnServerFactory_S2J = SV_LoadFactory();
    if (g_fnServerFactory_S2J)
    {
        g_pServerGameEnts_S2J = g_fnServerFactory_S2J("ServerGameEnts002", nullptr);
        if (!g_pServerGameEnts_S2J)
            goto fail;
        g_pServerGameClients_S2J = g_fnServerFactory_S2J("ServerGameClients004", nullptr);
        if (g_pServerGameClients_S2J)
        {
            g_nServerGameClientsVersion_S2J = 4;
        }
        else
        {
            const char* name = "ServerGameClients003";
            g_pServerGameClients_S2J = g_fnServerFactory_S2J(name, nullptr);
            if (g_pServerGameClients_S2J)
                g_nServerGameClientsVersion_S2J = 3;
            else
                goto fail;
        }
    }
    else
    {
        void* mem = operator_new_S2J(0xa0);
        mem ? ConVar_Ctor_S2J(mem, "mp_gamemode", "", 0x10000, "Game mode name") : nullptr;
        goto fail;
    }
    g_pServerModule_S2J = mod;
    return true;
fail:
    if (mod)
    {
        g_pFileSystem_S2J->vtbl->UnloadModule(g_pFileSystem_S2J, mod);
        g_pServerGameDLL_S2J = nullptr;
        g_pServerGameEnts_S2J = nullptr;
        g_pServerGameClients_S2J = nullptr;
    }
    return false;
}
