#include <stddef.h>
namespace PlayerOverlays
{
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Animating
{
    char pad[0x1498];
    float weights[9];
};
struct Layer
{
    int index;
    char gap[0x1c];
    Animating* owner;
    char tail[8];
};
struct Player
{
    char pad[0x5e0];
    unsigned overlays;
    char gap[0x1200 - 0x5e4];
    Layer layers[9];
    char gap2[5];
    bool active[9];
    char gap3[0x13e4 - 0x13be];
    int sequences[9];
    float cycles[9];
    char gap4[0x16cc - 0x142c];
    Handle weapon;
};
struct ConVar { char pad[0x6c]; int value; };
extern "C" ConVar* g_Debug_1423A33E8;
extern "C" int DrawBase_140CCA830(Player*);
extern "C" const char* GetName_140B61E30(Entity*);
extern "C" __declspec(noalias) const char* StudioHdr_GetSeqName_ag(Player*, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Draw_140CE53E0(Player*, int, const char*, float, int, int, int, int);
}
using namespace PlayerOverlays;

// @decomp va=0x140db8ef0 symbol=DrawPlayerDebugText status=cleaned name=CPlayer::vfunc_35 subsys=server_and_world
extern "C" int DrawPlayerDebugText(Player* self)
{
    int line = DrawBase_140CCA830(self);
    if (!(self->overlays & 1))
        return line;
    if (g_Debug_1423A33E8->value)
        return line;
    char text[1024];
    Entity* weapon = self->weapon.Get();
    Format_14047CBE0(text, sizeof(text), "Weapon: %s", weapon ? GetName_140B61E30(weapon) : "");
    Draw_140CE53E0(self, line++, text, 0, 255, 255, 0, 255);
    bool first = true;
    for (int i = 0; i < 9; ++i)
    {
        if (!self->active[i] || self->sequences[i] <= 0)
            continue;
        if (first)
        {
            Draw_140CE53E0(self, line++, "Overlays:", 0, 255, 255, 0, 255);
            first = false;
        }
        __int64 slot = i;
        int sequence = self->sequences[slot];
        float cycle = self->cycles[i];
        __int64 layerIndex = slot != -1 ? slot : 0;
        char* entry = (char*)self + layerIndex * sizeof(Layer);
        int index = *(int*)(entry + offsetof(Player, layers) + offsetof(Layer, index));
        Animating* owner = *(Animating**)(entry + offsetof(Player, layers) + offsetof(Layer, owner));
        float weight = owner->weights[index];
        Format_14047CBE0(text, sizeof(text), "    %2u: seq = %3d, cycle = %.2f, weight = %.2f %s",
            i, sequence, cycle, weight, StudioHdr_GetSeqName_ag(self, sequence));
        Draw_140CE53E0(self, line++, text, 0, 255, 255, 0, 255);
    }
    return line;
}
