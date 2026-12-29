// Server CFuncBrush helper: spawn func brush.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace BrushSpawn
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct ConVar { char pad[0x6c]; int value; };
extern ConVar* g_BrushCollision_14241F0A8;
struct Collision { char pad[0x28]; int flags; char gap[0x10]; float radius; };
struct Brush;
extern void SetSolid_140B72690(Collision*, int);
extern void SetSolidFlags_140B72A90(Collision*, int);
extern void SetModel_140B61AB0(Brush*, const char*);
extern void Disable_140D6AC70(Brush*);
extern void Init_140B5DB50(Brush*);
extern void Queue_140D649B0(Brush*);
struct Brush
{
    struct Methods { void* slots[0x6f8/8]; void (*Changed)(Brush*, void*); };
    Methods* methods;
    char pad[0x50];
    short index;
    char pad1[0x68 - 0x5a];
    const char* model;
    char pad2[0xe8 - 0x70];
    int sizeClass;
    char pad3[0x230 - 0xec];
    int flags, effects;
    void* parent;
    char pad4[0x328 - 0x240];
    Collision collision;
    char pad5[0x478 - 0x368];
    void* child;
    char pad6[0x20];
    int options;
    char pad7[0x5bc - 0x4a4];
    float maxDistance;
    float fade;
    float distance;
    char pad8[0xb10 - 0x5c8];
    int solidity, disabled;
    template<class T> void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
    void SetSize(int value)
    {
        if (sizeClass != value)
        {
            sizeClass = value;
            Queue_140D649B0(this);
        }
    }
};
}
using namespace BrushSpawn;

// @decomp va=0x140d6a8d0 symbol=SpawnFuncBrush status=cleaned name=CFuncBrush::vfunc_23 subsys=server_and_world
extern "C" void SpawnFuncBrush(Brush* self)
{
    self->maxDistance = 1000000.0f;
    self->Set(self->distance, 1000000.0f);
    Collision* collision = &self->collision;
    SetSolid_140B72690(collision, 1);
    self->flags |= 0x40000;
    _ReadWriteBarrier();
    self->Set(self->options, self->options | 1);
    if (self->solidity == 1)
        SetSolidFlags_140B72A90(collision, collision->flags | 4);
    if (g_BrushCollision_14241F0A8->value)
        SetSolidFlags_140B72A90(collision, collision->flags | 0x1000);
    SetModel_140B61AB0(self, self->model ? self->model : "");
    if (self->disabled)
        Disable_140D6AC70(self);
    if (!self->parent || !self->child)
    {
        int effects = self->effects | 0x200000;
        if (self->effects != effects)
        {
            self->methods->Changed(self, &self->effects);
            self->effects = effects;
        }
    }
    SetSolidFlags_140B72A90(collision, collision->flags | 0x10000);
    Init_140B5DB50(self);
    if (self->collision.radius < 32.0f)
        self->SetSize(2);
    else if (self->collision.radius < 200.0f)
        self->SetSize(3);
}
