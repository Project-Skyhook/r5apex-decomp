// Server CMovieDisplay helper: spawn movie display.
// @decomp-flags /fp:precise
#include <cstring>
#include <intrin.h>
namespace MovieSpawn
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
template<int Offset, int Size>
struct Label
{
    char value[Size];
    __forceinline void Set(const char* text)
    {
        if (Offset != 0xbac)
            _ReadWriteBarrier();
        short index = *reinterpret_cast<short*>(reinterpret_cast<char*>(this) - Offset + 0x58);
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
        std::strcpy(value, text);
    }
};
struct Movie
{
    char pad[0x58];
    short index;
    char gap[0xb10 - 0x5a];
    bool active;
    char gap2[4];
    bool startEnabled, hidden, preload, paused;
    float u0, u1, v0, v1;
    char gap3[0xbac - 0xb2c];
    Label<0xbac, 128> movie;
    const char* movieName;
    Label<0xc38, 128> audio;
    const char* audioName;
    Label<0xcc0, 64> group;
    const char* groupName;
    char gap4[8];
    bool ready;
    template<class T>
    __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

struct StringTable
{
    struct Methods { void* pad[8]; int (*Add)(StringTable*, bool, const char*, int, const void*); };
    Methods* methods;
    void Add(const char* name) { methods->Add(this, true, name, -1, nullptr); }
};
struct ConVar { char gap[0x6c]; int value; };
extern StringTable *g_Screens_14D4ECC10, *g_Movies_14D4ECAF8;
extern ConVar* g_Warn_14231B898;
extern bool g_Precache_14D4E6F1B;
extern void Warning_1408DDB70(const char*, ...);
extern void Spawn_140CFA810(Movie*);
extern void CreateScreens_140D6E570(Movie*);
extern void Enable_140D6E040(Movie*, bool);
inline const char* String(const char* text) { if (!text) return ""; return text; }
}
using namespace MovieSpawn;

// @decomp va=0x140d6dba0 symbol=SpawnMovieDisplay status=cleaned name=CMovieDisplay::vfunc_23 subsys=server_and_world
extern "C" void SpawnMovieDisplay(Movie* self)
{
    self->movie.Set(String(self->movieName));
    self->audio.Set(String(self->audioName));
    self->group.Set(String(self->groupName));
    g_Screens_14D4ECC10->Add("movie_display_screen");
    if (self->preload)
    {
        if (!g_Precache_14D4E6F1B && g_Warn_14231B898->value)
            Warning_1408DDB70("Attempted to use \"%s\" which has not been precached", self->movie.value);
        g_Movies_14D4ECAF8->Add(self->movie.value);
    }
    Spawn_140CFA810(self);
    self->Set(self->active, false);
    CreateScreens_140D6E570(self);
    Enable_140D6E040(self, self->startEnabled);
    self->ready = true;
    self->Set(self->paused, false);
    self->Set(self->u0, 0.0f);
    self->Set(self->u1, 1.0f);
    self->Set(self->v0, 0.0f);
    self->Set(self->v1, 1.0f);
}
