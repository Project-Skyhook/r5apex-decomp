// @decomp-ltcg
#include "game/client/c_movie.h"

using namespace ClientMovie;

static DECOMP_NOINLINE bool OpenMovie_140751E80(int x, int y, int height, int width,
    const char* file, const char* caption, const char* sound, int mode, int option,
    float delay, bool looping, bool centered, int, bool skip, bool background)
{
    return ClientMovie::Open(x, y, height, width, file, caption, sound, mode, option,
                             delay, looping, centered, 0, skip, background);
}

extern "C" void BuildVideoMediaPath_140752100(const char*, char*);

// @decomp va=0x1407522c0 symbol=OpenMoviePath_1407522C0 status=cleaned name=OpenMoviePath subsys=client_entities
extern "C" DECOMP_NOINLINE bool OpenMoviePath_1407522C0(const char* path, const char* caption, int x, int y, int width, int height,
    const char* sound, int mode, int option, float delay, bool looping, bool centered,
    int screenWidth, bool skip, bool background)
{
    char file[260];
    BuildVideoMediaPath_140752100(path, file);
    if (!width)
    {
        int ignored;
        Call<0x1a8, void>(Surface_14D40B3B0, &screenWidth, &ignored);
        width = screenWidth;
    }
    int tall = height;
    if (!tall)
    {
        int screenHeight;
        Call<0x1a8, void>(Surface_14D40B3B0, &height, &screenHeight);
        tall = screenHeight;
    }
    return OpenMovie_140751E80(x, y, width, tall, file, caption, sound, mode, option,
                                delay, looping, centered, 0, skip, background);
}
