#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientPak_Unload.
// ---------------------------------------------------------------------------

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" int g_LoadedCount_14D41474C;
extern "C" int g_LoadedPaks_167F508E0[20];
extern "C" int g_PendingPak_14171FB24;
extern "C" const char* g_PakStatus_141319920[];
extern "C" int GetPakStatus_140441A50(int);
extern "C" void UnloadPak_140441ED0(int);

// @decomp va=0x1406407f0 symbol=ClientPak_Unload status=cleaned name=ClientPak_Unload subsys=client_entities
extern "C" int ClientPak_Unload(int handle)
{
    if (handle == -1)
    {
        ScriptError_1408DDB70("Unloading an invalid pak file.");
        return 13;
    }
    int status = GetPakStatus_140441A50(handle);
    if (status != 9)
    {
        ScriptError_1408DDB70("Tried to unload a pak file that isn't loaded. Pak status %s.\n", g_PakStatus_141319920[status]);
        return 13;
    }
    if (g_PendingPak_14171FB24 != -1)
    {
        ScriptError_1408DDB70("Tried to unload a pak while a ClientPakFile_RequestAsyncLoad is still pending.\n");
        return 13;
    }
    UnloadPak_140441ED0(handle);
    for (int i = 0; i < g_LoadedCount_14D41474C; ++i)
    {
        if (g_LoadedPaks_167F508E0[i] == handle)
        {
            g_LoadedPaks_167F508E0[i] = g_LoadedPaks_167F508E0[--g_LoadedCount_14D41474C];
            break;
        }
    }
    return 0;
}
