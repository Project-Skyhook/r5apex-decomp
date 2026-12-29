// VGUI: applies KeyValues image settings to vgui::RotatingProgressBar.
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues;
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct RotatingProgressBar
{
    struct Methods
    {
        void* slots[72];
        void (*InvalidateLayout)(RotatingProgressBar*, bool, bool);
    }* methods;
    byte reserved[0x284 - 8];
    float progress;
    byte pad[0x10];
    char* variable;
    void* texture;
    char* image;
    float startAngle, endAngle, angle;
    float tickInterval, speed;
    float originX, originY, x, y, wide, tall;
};

extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" float KeyValues_GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void ApplyPanelSettings_1404CA510(RotatingProgressBar*, KeyValues*);
}

// @decomp va=0x1404e2070 symbol=RotatingProgressBar_ApplySettings_1404E2070 status=cleaned name=vgui::RotatingProgressBar::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotatingProgressBar_ApplySettings_1404E2070(RotatingProgressBar* self, KeyValues* settings)
{
    const char* image = GetString_140474AE0(settings, "image", "");
    if (*image)
    {
        if (self->image)
        {
            char* oldImage = self->image;
            Memory()->Free(oldImage);
            self->image = nullptr;
        }
        size_t length = strlen(image) + 1;
        self->image = static_cast<char*>(Memory()->Alloc(length));
        Format_14047CBE0(self->image, length, "%s%s", "", image);
        self->methods->InvalidateLayout(self, false, true);
    }
    constexpr float radians = 0.0174532925f;
    self->startAngle = KeyValues_GetFloat_140474A20(settings, "start_degrees", 0.f) * radians;
    self->endAngle = KeyValues_GetFloat_140474A20(settings, "end_degrees", 0.f) * radians;
    self->angle = self->startAngle;
    float speed = KeyValues_GetFloat_140474A20(settings, "approach_speed", 360.f) * radians;
    self->speed = (self->tickInterval / 1000.f) * speed;
    self->originX = KeyValues_GetFloat_140474A20(settings, "rot_origin_x_percent", .5f);
    self->originY = KeyValues_GetFloat_140474A20(settings, "rot_origin_y_percent", .5f);
    self->x = KeyValues_GetFloat_140474A20(settings, "rotating_x", 0.f);
    self->y = KeyValues_GetFloat_140474A20(settings, "rotating_y", 0.f);
    self->wide = KeyValues_GetFloat_140474A20(settings, "rotating_wide", 0.f);
    self->tall = KeyValues_GetFloat_140474A20(settings, "rotating_tall", 0.f);
    self->progress = KeyValues_GetFloat_140474A20(settings, "progress", 0.f);
    const char* variable = GetString_140474AE0(settings, "variable", "");
    if (variable && *variable)
    {
        char* old = self->variable;
        Memory()->Free(old);
        size_t length = strlen(variable) + 1;
        self->variable = static_cast<char*>(Memory()->Alloc(length));
        strcpy(self->variable, variable);
    }
    ApplyPanelSettings_1404CA510(self, settings);
}
