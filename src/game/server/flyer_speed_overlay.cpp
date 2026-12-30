// @decomp-flags /fp:precise
#include <intrin.h>
#include <math.h>

namespace FlyerDebug
{
struct Vector { float x, y, z; };
struct Flyer
{
    void** methods;
    char pad[0x5e0 - 8];
    unsigned overlays;
    char gap[0x5a6c - 0x5e4];
    int state;
    char extra[0x5b40 - 0x5a70];
    int index;
};
struct Settings
{
    char pad[0x1680];
    float speed;
    float combatSpeed;
    char reserved[0x1e10 - 0x1688];
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" int BaseDebug_140EA0960(Flyer*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void DrawEntityText_140CE53E0(Flyer*, int, const char*, float, int, int, int, int);
}
using namespace FlyerDebug;

// @decomp va=0x140d6f490 symbol=FlyerDebugText status=cleaned name=CNPC_Flyer::vfunc_35 subsys=server_and_world
extern "C" int FlyerDebugText(Flyer* self)
{
    int line = BaseDebug_140EA0960(self);
    if (self->overlays & 1)
    {
        char text[512];
        Vector velocity;
        using GetVelocity = void (*)(Flyer*, Vector*, Vector*);
        reinterpret_cast<GetVelocity>(self->methods[0x4f0 / 8])(self, &velocity, nullptr);
        const Settings& settings = g_Settings_165E4B850[self->index];
        float limit = self->state >= 3 ? settings.combatSpeed : settings.speed;
        double maxSpeed = _mm_cvtsd_f64(_mm_cvtps_pd(_mm_set_ss(limit)));
        float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(velocity.y * velocity.y + velocity.x * velocity.x + velocity.z * velocity.z)));
        Format_14047CBE0(text, sizeof(text), "speed (max): %.2f (%.2f)", speed, maxSpeed);
        DrawEntityText_140CE53E0(self, line, text, 0.0f, 255, 255, 255, 255);
        ++line;
    }
    return line;
}
