// Server set movie display names.
#include <intrin.h>
namespace MovieDisplay
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Display
{
    char pad[0x58];
    short index;
    char gap[0xbac - 0x5a];
    char movie[128];
    char gap2[0xcc0 - 0xc2c];
    char group[64];
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Copy_1411BD6D0(char*, const char*, int);
template<int N> void Set(char (&dest)[N], const char* value)
{
    Copy_1411BD6D0(dest, value, N);
    dest[N - 1] = 0;
}
}
using namespace MovieDisplay;

// @decomp va=0x140d6e4c0 symbol=SetMovieDisplayNames status=cleaned name=SetMovieDisplayNames subsys=server_and_world
extern "C" void SetMovieDisplayNames(Display* self, const char* movie, const char* group)
{
    self->Changed();
    Set(self->movie, movie);
    self->Changed();
    Set(self->group, group);
}
