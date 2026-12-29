// Server play third person animation.
#include <intrin.h>
namespace ThirdPerson
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };
struct Player
{
    struct Methods { void* pad[0x2e8/8]; bool (*IsPlayer)(Player*); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0xdc2 - 0x5a];
    unsigned char active;
    char gap3[0x5e60 - 0xdc3];
    Vector angles;
    char gap4[0x6914 - 0x5e6c];
    int mode;
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Warning_1408DDB70(const char*, ...);
extern void StopFirstPerson_140BF5750(Player*);
extern void Reset_140BF0BA0(Player*);
extern void StopThirdPerson_140DDC3D0(Player*);
extern void StopLinked_140DDC420(Player*, bool);
extern void StopAttached_140DDC5D0(Player*, bool);
extern void StopSpecial_140F9CD60(Player*);
extern __declspec(noalias) void GetAngles_140BF6D60(Player*, Vector*, const Vector&);
extern __declspec(noalias) void SetAngles_140D018F0(Player*, const Vector&);
extern void Play_140B46D60(Player*, const char*);
extern void Update_140CC91B0(Player*);
}
using namespace ThirdPerson;

// @decomp va=0x140ddb7b0 symbol=PlayThirdPersonAnimation status=cleaned name=PlayThirdPersonAnimation subsys=server_and_world
extern "C" void PlayThirdPersonAnimation(Player* self, const char* name)
{
    if (!self || !self->methods->IsPlayer(self))
    {
        Warning_1408DDB70("PlayThirdPersonAnimation(): Given entity is not a player\n");
        return;
    }
    if (!name || !*name)
    {
        Warning_1408DDB70("PlayThirdPersonAnimation(): No animation given\n");
        return;
    }
    switch (self->mode)
    {
    case 1:
        StopFirstPerson_140BF5750(self);
        self->Changed();
        self->mode = 0;
        break;
    case 2: StopThirdPerson_140DDC3D0(self); break;
    case 3: StopLinked_140DDC420(self, true); break;
    case 4: StopAttached_140DDC5D0(self, true); break;
    case 5: StopSpecial_140F9CD60(self); break;
    }
    Reset_140BF0BA0(self);
    Vector angles;
    GetAngles_140BF6D60(self, &angles, self->angles);
    angles.z = angles.x = 0;
    SetAngles_140D018F0(self, angles);
    Play_140B46D60(self, name);
    Update_140CC91B0(self);
    if (self->active != 1)
    {
        self->Changed();
        self->active = true;
    }
    self->Changed();
    self->mode = 2;
}
