// Material system: returns/creates a registered render texture entry.
#include "tier0/platform.h"

struct Texture;
extern "C" Texture* CreateRegisteredRenderTexture_1403E5840(const char*, int, int, int, int, int, int);

// @decomp va=0x1403beed0 symbol=Material_CreateRegisteredRenderTexture status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Texture* Material_CreateRegisteredRenderTexture(
    void*, const char* name, int id, int width, int height, int format, int flags)
{
    return CreateRegisteredRenderTexture_1403E5840(name, id, width, height, height, format, flags);
}
