// @decomp-flags /fp:precise
#include "weapon_trace.h"

extern "C" void* g_TraceFilterMethods_1414F5BE0;
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" void UpdateCollision_140B73330(void*, const Vector*, const Vector*);
extern "C" void CollisionCenter_140B37F40(void*, Vector*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" bool CheckVehicle_140C6FF30(byte*, byte*, void*, const Vector*, void*);

static FORCEINLINE bool CheckAtBounds(byte* vehicle, byte* player, void* data, const TraceVector* pos, void* out, Vector& mins, Vector& maxs)
{
    byte* col = vehicle + 0x328;
    Vector prevMins = *reinterpret_cast<Vector*>(vehicle + 0x338);
    Vector prevMaxs = *reinterpret_cast<Vector*>(vehicle + 0x344);
    UpdateCollision_140B73330(col, &mins, &maxs);
    bool result = CheckVehicle_140C6FF30(vehicle, player, data, pos, out);
    UpdateCollision_140B73330(col, &prevMins, &prevMaxs);
    return result;
}

static FORCEINLINE void TestPosition(byte* vehicle, byte* player, TraceVector point, Vector& mins, Vector& maxs)
{
    if (player)
    {
        Ray ray;
        Trace tr;
        {
            Vector up{0, 0, 1};
            ray.transform = nullptr;
            InitHullRay_140229510(&ray, &point, &point, &mins, &maxs, &up);
        }
        ray.type = 11;
        ray.mode = 0;
        TraceFilterSimple filter;
        filter.pad08 = 0;
        filter.vtable = &g_TraceFilterMethods_1414F5BE0;
        filter.pEntity = player;
        filter.pad20 = 8;
        filter.pad18 = reinterpret_cast<u64>(vehicle);
        g_ServerTrace_14D4EC380->TraceRay(&ray, 0x6414013, &filter, &tr);
        DrawTrace(tr, point);
        if (tr.startSolid)
        {
            Vector center;
            CollisionCenter_140B37F40(player + 0x328, &center);
        }
    }
}

// @decomp va=0x140c70c50 symbol=CheckVehicleClearance status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckVehicleClearance(byte* vehicle, byte* player, void* data, const TraceVector* pos, void* out)
{
    using Check = bool (*)(byte*);
    if (!vehicle || !(*reinterpret_cast<Check**>(vehicle))[0x340 / 8](vehicle))
    {
        Warn_1408DDB70("No player vehicle given");
        return false;
    }

    Vector maxs{16, 16, 16};
    TraceVector mins{-16, -16, 0};
    TestPosition(vehicle, player, *pos, mins, maxs);
    return CheckAtBounds(vehicle, player, data, pos, out, mins, maxs);
}
