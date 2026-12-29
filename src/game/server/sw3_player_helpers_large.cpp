// Server CPlayer helpers: damage self, player has passive, update player value, and related helpers.
#include <intrin.h>
#include <float.h>
#include <math.h>
#include <string.h>

namespace PlayerHelpers
{
struct Vector { float x, y, z; };
struct Engine { void** methods; };
extern Engine* g_Engine_14D4EC388;
struct Player
{
    char pad[8];
    unsigned handle;
    char gap[0x58 - 12];
    short index;
    char unused[0x48c - 0x5a];
    int health;
    char gap2[9];
    char lifeState;
    char gap3[0x5ff0 - 0x49a];
    unsigned long long passive[2];
};
struct Damage
{
    char pad[0x2c];
    unsigned attacker;
    char gap[8];
    float amount;
    char gap2[16];
    int type;
    char gap3[16];
    int tag;
    char tail[28];
};
extern int g_Tag_14D4E9D48;
extern void Init_140C37840(Damage*);
extern void Damage_140CE7940(Player*, Damage*);
extern void Error_1408DDB70(const char*, ...);
extern void Set_140DD76C0(Player*, float, bool, int);
extern void Update_140DBD0C0(Player*);
extern void EyeAngles_140BE0A20(Player*, Vector*);
extern void AngleVectors_14042C150(const Vector&, Vector*);
}
using namespace PlayerHelpers;

// @decomp va=0x140dc1f90 symbol=DamageSelf_140DC1F90 status=cleaned name=DamageSelf subsys=server_and_world
extern "C" void DamageSelf_140DC1F90(Player* self)
{
    if (!self->lifeState)
    {
        Damage info;
        Init_140C37840(&info);
        info.attacker = self->handle;
        info.amount = float(self->health);
        info.type = 0x200000;
        info.tag = g_Tag_14D4E9D48;
        Damage_140CE7940(self, &info);
    }
}

// @decomp va=0x140dd5860 symbol=PlayerHasPassive status=cleaned name=PlayerHasPassive subsys=server_and_world
extern "C" bool PlayerHasPassive(Player* self, unsigned index)
{
    if (index > 127)
        Error_1408DDB70("Passive %d out of max range [0-%d)\n", index, 128);
    size_t key = index;
    return (self->passive[key >> 6] & (1ull << (index & 63))) != 0;
}

// @decomp va=0x140dd77a0 symbol=UpdatePlayerValue status=cleaned name=UpdatePlayerValue subsys=server_and_world
extern "C" void UpdatePlayerValue(Player* self, float value)
{
    using Read = float (*)(Engine*, int);
    float old = reinterpret_cast<Read>(g_Engine_14D4EC388->methods[0x1b0 / 8])(
        g_Engine_14D4EC388, self->index != -1 ? self->index : 0);
    Set_140DD76C0(self, value, true, 0);
    if (value > old)
        Update_140DBD0C0(self);
}

// @decomp va=0x140dd8140 symbol=PlayerForward2D status=cleaned name=CPlayer::vfunc_315 subsys=server_and_world
extern "C" Vector* PlayerForward2D(Player* self, Vector* out)
{
    Vector angles;
    EyeAngles_140BE0A20(self, &angles);
    AngleVectors_14042C150(angles, out);
    out->z = 0;
    float inv = 1.0f / (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(out->x * out->x + out->y * out->y))) + FLT_MIN);
    out->x *= inv;
    out->y *= inv;
    return out;
}

// @decomp va=0x140ddad80 symbol=PlayerUsesWiFi status=cleaned name=PlayerUsesWiFi subsys=server_and_world
extern "C" int PlayerUsesWiFi(Player* self)
{
    using Read = const char* (*)(Engine*, int, const char*);
    const char* setting = reinterpret_cast<Read>(g_Engine_14D4EC388->methods[0x180 / 8])(
        g_Engine_14D4EC388, self->index != -1 ? self->index : 0, "net_wifi");
    return strcmp(setting, "1") == 0;
}
