// HUD and RUI: resets global GameUI HUD state to defaults.
#include "tier0/platform.h"

#include <new>
#include <string.h>

namespace HudState
{
struct Item
{
    u64 data[3];
    FORCEINLINE Item()
    {
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
    }
};
struct Vector { float x, y, z; };
struct __declspec(align(16)) Group
{
    int a, b, c, d;
    FORCEINLINE Group() : a(0), b(0), c(0), d(0) {}
};

struct State
{
    bool active;
    int count, selected, mode, index;
    float x, y;
    bool dirty;
    Item items[1152];
    Group groups[43];
    u64 handle;
    unsigned values[16];
    int unused;
    unsigned extra[16];
    int range[2];
    int pad;
    int second[2];
    Vector positions[3];
    int limits[2];
    int status;
    Group columns[23];
    byte gap[32];
    void* owner;
    byte gap2[32];
    void* next;
};
extern "C" State State_16A2EC8E0;
extern "C" Vector Origin_167215060;
static_assert(offsetof(State, owner) == 0x7130, "HUD state layout");
}
using namespace HudState;

// @decomp va=0x140965b30 symbol=ResetHudState status=cleaned name=ResetHudState subsys=hud_and_rui
extern "C" DECOMP_NOINLINE State* ResetHudState()
{
    auto& state = State_16A2EC8E0;
    state.active = false;
    state.count = 0;
    state.selected = -1;
    state.mode = 7;
    state.index = -1;
    state.x = -1.f;
    state.y = -1.f;
    state.dirty = false;
    new (state.items) Item[1152];
    new (state.groups) Group[43];
    state.handle = 0;
    state.unused = 0;
    state.range[0] = state.range[1] = -1;
    state.second[0] = state.second[1] = -1;
    state.positions[0] = Origin_167215060;
    state.positions[1] = Origin_167215060;
    state.positions[2] = Origin_167215060;
    state.limits[0] = state.limits[1] = -1;
    state.status = 0;
    new (state.columns) Group[23];
    memset(state.values, 0, sizeof(state.values));
    memset(state.extra, 0, sizeof(state.extra));
    state.owner = nullptr;
    state.next = nullptr;
    return &state;
}
