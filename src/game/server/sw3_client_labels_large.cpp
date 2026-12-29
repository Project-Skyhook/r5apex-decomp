// Server CServerGameDLL helper: set client labels.
#include <intrin.h>
namespace ClientNames
{
struct Edicts { char pad[0x40]; short flags[65536]; char gap[0x1c000]; void* entities[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
extern void Copy_1411BD6D0(char*, const char*, int);
template<int Offset>
struct Label
{
    char value[8];
    __forceinline void Set(const char* text)
    {
        short index = *reinterpret_cast<short*>(reinterpret_cast<char*>(this) - Offset + 0x58);
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
        Copy_1411BD6D0(value, text, 8);
        value[7] = 0;
    }
};
struct Player
{
    struct Methods { void* pad[93]; bool (*IsPlayer)(Player*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0x5e75 - 0x5a];
    Label<0x5e75> primary;
    char gap2[0x38];
    Label<0x5eb5> secondary;
    char gap3[8];
    Label<0x5ec5> label;
    char gap4[0x18];
    unsigned char active;
    char gap5[0x60d8 - 0x5ee6];
    int mode;
    char gap6[0x626c - 0x60dc];
    float time;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
    __forceinline void SetActive(unsigned char value)
    {
        if (active != value)
        {
            Changed();
            active = value;
        }
    }
};
}
using namespace ClientNames;

// @decomp va=0x140d58ee0 symbol=SetClientLabels status=cleaned name=CServerGameDLL::vfunc_56 subsys=server_and_world
extern "C" void SetClientLabels(void*, short index, int mode, const char* secondary,
    const char* primary, unsigned char active, float time, const char* label)
{
    if (index == 0 || index == -1)
        return;
    Player* entity = static_cast<Player*>(gpGlobals_14D4EC368->edicts->entities[index]);
    if (!entity)
        return;
    Player* player = entity->methods->IsPlayer(entity) ? entity : nullptr;
    player->mode = mode;
    if (mode)
    {
        player->primary.Set(primary);
        player->secondary.Set(secondary);
        player->SetActive(active);
    }
    else
    {
        player->primary.Set("");
        player->secondary.Set("");
        player->SetActive(0);
    }
    player->label.Set(label);
    player->time = time;
}
