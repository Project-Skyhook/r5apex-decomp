// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <float.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateDroneSound.
// ---------------------------------------------------------------------------

namespace DroneAudio
{
struct Vector { float x,y,z; };
struct Settings
{
    byte pad[0xf8c];
    int type;
    byte pad2[0x13fd-0xf90];
    char sound[0x1ac8-0x13fd];
};
struct Drone
{
    struct Table
    {
        void *pad[8];
        const Vector &(*GetOrigin)(Drone*);
        void *pad2[170];
        bool (*IsDrone)(Drone*);
    } *vt;
    unsigned handle;
    byte pad[0x1a34-12];
    int settings;
};
struct Entry { Drone *entity; unsigned serial; byte pad[20]; };
struct Globals { byte pad[16]; float time; };
struct List
{
    Drone **data;
    s64 capacity,growth;
    int count;
    Drone **Base() const { return count > 0 ? data : nullptr; }
};
struct Handle
{
    unsigned value;
    Drone *Get() const;
};
extern "C"
{
    extern Globals *gpGlobals_14171F448;
    extern Entry g_Entities_141F33F58[];
    extern Handle g_Active_14173DAA4;
    extern float g_NextUpdate_14D413E40;
    extern List g_Drones_14231EB30;
    extern Settings *g_Settings_16570C5C0;
    extern Vector g_Listener_164323548;
    void Stop_1409A7690(Drone*,const char*);
    void Start_1409A7570(Drone*,const char*);
}
FORCEINLINE Drone *Handle::Get() const
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[value & 0xffff];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x14063e100 symbol=UpdateDroneSound_14063E100 status=cleaned name=UpdateDroneSound subsys=client_entities
extern "C" void UpdateDroneSound_14063E100(Drone *self)
{
    if (g_Active_14173DAA4.Get() && g_Active_14173DAA4.Get() != self)
        return;

    if (g_NextUpdate_14D413E40 > gpGlobals_14171F448->time)
        return;
    g_NextUpdate_14D413E40 = gpGlobals_14171F448->time + 0.5f;
    Drone *closest = nullptr;
    float best = FLT_MAX;
    int count = g_Drones_14231EB30.count;
    for (int i = 0; i < count; ++i)
    {
        Drone *drone = g_Drones_14231EB30.Base()[i];
        auto &data = g_Settings_16570C5C0[drone->settings];
        if (data.type == 4 && *data.sound)
        {
            auto &origin = drone->vt->GetOrigin(drone);
            float x = origin.x - g_Listener_164323548.x;
            float y = origin.y - g_Listener_164323548.y;
            float z = origin.z - g_Listener_164323548.z;
            float distance = x*x + y*y + z*z;
            if (distance < best)
            {
                closest = drone;
                best = distance;
            }
        }
    }
    if (closest && closest != g_Active_14173DAA4.Get())
    {
        if (g_Active_14173DAA4.Get())
        {
            auto previous = g_Active_14173DAA4.Get();
            auto drone = previous->vt->IsDrone(previous) ? previous : nullptr;
            Stop_1409A7690(drone,g_Settings_16570C5C0[drone->settings].sound);
        }
        g_Active_14173DAA4.value = closest->handle;
        Start_1409A7570(closest,g_Settings_16570C5C0[closest->settings].sound);
    }
}
}
