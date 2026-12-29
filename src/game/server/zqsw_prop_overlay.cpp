// Server world: draws debug overlay text for CPhysicsProp state.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace PhysicsOverlay
{
struct MassLabel { float limit; const char* name; };
struct Object
{
    struct Methods
    {
        void* pad[7];
        bool (*MotionEnabled)(Object*);
        void* reserved[18];
        float (*Mass)(Object*);
    }* methods;
};
struct Breakable
{
    struct Methods
    {
        void* pad[20];
        int (*MaxSize)(Breakable*);
    }* methods;
};
struct Prop
{
    byte base[0x3a4];
    int collisionGroup;
    byte pad[0x10];
    Object* physics;
    byte pad2[0x48c - 0x3c0];
    int health;
    byte pad3[0x5e0 - 0x490];
    int overlays;
    byte pad4[0xb2c - 0x5e4];
    int skin;
    byte pad5[0x11f0 - 0xb30];
    Breakable breakable;
    byte pad6[0x12c0 - 0x11f8];
    const char* data;
    byte pad7[0x14];
    int chunks;
};
extern "C" int BaseOverlay_140CCA830(Prop*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void DrawLine_140CE53E0(Prop*, int, const char*, float, int, int, int, int);
struct StressInfo { float load; float limit; bool flags[2]; };
extern "C" float Stress_140D7CEA0(Object*, Prop*, StressInfo*);
extern "C" MassLabel labels_1427DC120[23];

static FORCEINLINE const char* GetMassLabel(float mass)
{
    for (unsigned i = 0; i < 22; ++i)
        if (labels_1427DC120[i].limit > mass)
            return reinterpret_cast<const char**>(labels_1427DC120)[(s64)i * 2 + 1];
    return labels_1427DC120[22].name;
}
}
using namespace PhysicsOverlay;

// @decomp va=0x140e00330 symbol=PhysicsPropOverlay_140E00330 status=cleaned name=CPhysicsProp::vfunc_35 subsys=server_and_world
extern "C" int PhysicsPropOverlay_140E00330(Prop* self)
{
    int line = BaseOverlay_140CCA830(self);
    if (self->overlays & 1)
    {
        Object* obj = self->physics;
        if (obj)
        {
            char text[512];
            Format_14047CBE0(text, sizeof(text), "Mass: %.2f kg / %.2f lb (%s)",
                obj->methods->Mass(obj), obj->methods->Mass(obj) * 2.2f, GetMassLabel(obj->methods->Mass(obj)));
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            StressInfo parts;
            float stress = Stress_140D7CEA0(self->physics, self, &parts);
            Format_14047CBE0(text, sizeof(text), "Stress: %.2f (%.2f / %.2f)", stress, parts.load, parts.limit);
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            if (!self->physics->methods->MotionEnabled(self->physics))
            {
                Format_14047CBE0(text, sizeof(text), "Motion Disabled");
                DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            }
            if (self->data)
            {
                Format_14047CBE0(text, sizeof(text), "Base PropData: %s", self->data);
                DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            }
            if (self->chunks)
            {
                Format_14047CBE0(text, sizeof(text), "Breakable Chunks: %d (Max Size %d)", self->chunks, self->breakable.methods->MaxSize(&self->breakable));
                DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            }
            Format_14047CBE0(text, sizeof(text), "Skin: %d", self->skin);
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            Format_14047CBE0(text, sizeof(text), "Health: %d, collision group %d", self->health, self->collisionGroup);
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
        }
    }
    return line;
}
