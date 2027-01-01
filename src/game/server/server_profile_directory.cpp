// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "engine/command_line_access.h"

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pOnce);
extern "C" void _Init_thread_footer(int* pOnce);
extern "C" bool g_fnf_16A321D88;
extern "C" int g_fnfGuard_16A321D8C;
extern "C" bool LocalPath_140C93CA0(char*, size_t, const char*, const char*, const char*);

// @decomp va=0x140c93dd0 symbol=GetProfileDirectory_140C93DD0 status=cleaned name=GetProfileDirectory subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetProfileDirectory_140C93DD0(char out[512], size_t, int type)
{
    const char* folder;
    const char* suffix;
    switch (type)
    {
    case 3:
        folder = "/profile";
        suffix = "/savegames";
        break;
    case 0:
    case 2:
        folder = "/local";
        suffix = "";
        break;
    case 1:
        folder = "/profile";
        suffix = "";
        break;
    default:
        suffix = "";
        folder = "/local";
        break;
    }

    // Profile paths are resolved after the engine has initialized its command line.
    if (g_fnfGuard_16A321D8C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_fnfGuard_16A321D8C);
        if (g_fnfGuard_16A321D8C == -1)
        {
            auto* args = EngineOptions::Get();
            g_fnf_16A321D88 = args->methods->Check(args, "-fnf", nullptr) != nullptr;
            _Init_thread_footer(&g_fnfGuard_16A321D8C);
        }
    }
    const char* directory = g_fnf_16A321D88 ? "/Respawn/Apex_fnf" : "/Respawn/Apex";
    return LocalPath_140C93CA0(out, 512, directory, folder, suffix);
}
