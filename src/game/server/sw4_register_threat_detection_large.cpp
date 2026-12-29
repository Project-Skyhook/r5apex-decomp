// Server threat detection registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ThreatDetectionScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 33;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

extern "C" void Constant_1410572A0(void*, const char*, int);
extern "C" void Callback_140E5D5C0();
extern "C" void Callback_140E5D600();
extern "C" void Callback_140E5D790();
extern "C" void Callback_140E5D7D0();
extern "C" void Callback_140E5D980();

// @decomp va=0x140e23af0 symbol=RegisterThreatDetection_140E23AF0 status=cleaned name=RegisterThreatDetection subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterThreatDetection_140E23AF0()
{
    using namespace ThreatDetectionScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.help = "Start monitoring a player for threat against them and generating script callbacks when threatened. If exclusiveThreatTypes array is empty then consider all threats, otherwise only consider the threat types in the array";
        entry.returnType = "void";
        entry.params = "entity player, array< int > exclusiveThreatTypes";
        entry.flags = 0;
        entry.name = "ThreatDetection_StartMonitoringPlayer";
        entry.native = "StartMonitoringPlayer";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D5C0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "entity player";
        entry.flags = 0;
        entry.name = "ThreatDetection_StopMonitoringPlayer";
        entry.native = "StopMonitoringPlayer";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D600;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "If lifespan is 0 then it must be removed manually";
        entry.returnType = "int";
        entry.params = "int threatType, vector origin, float height, float radius, float durationUntilActive, float decayScalar, int team, float lifespan, entity owner";
        entry.flags = 0;
        entry.name = "ThreatDetection_CreateThreatZoneCylinder";
        entry.native = "CreateThreatZoneCylinder";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D790;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "int zoneID, vector origin";
        entry.flags = 0;
        entry.name = "ThreatDetection_UpdateThreatZoneOrigin";
        entry.native = "UpdateThreatZoneOrigin";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D7D0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Can only remove zones with 0 lifespan";
        entry.returnType = "void";
        entry.params = "int zoneID";
        entry.flags = 0;
        entry.name = "ThreatDetection_RemoveThreatZone";
        entry.native = "RemoveThreatZone";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D980;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    Constant_1410572A0(vm, "TDT_INVALID", 4294967295);
    Constant_1410572A0(vm, "TDT_HOSTILE_ENTITY_PROXIMITY", 1);
    Constant_1410572A0(vm, "TDT_HOSTILE_ENTITY_VIEW", 0);
    Constant_1410572A0(vm, "TDT_FIRST_ZONE", 2);
    Constant_1410572A0(vm, "TDT_MAX", 30);
    Constant_1410572A0(vm, "TDS_NONE", 0);
    Constant_1410572A0(vm, "TDS_VIEW_WATCH", 1);
    Constant_1410572A0(vm, "TDS_VIEW_AIM", 2);
    Constant_1410572A0(vm, "TDS_VIEW_SNIPE", 3);
    Constant_1410572A0(vm, "TDS_PROXIMITY_FAR", 4);
    Constant_1410572A0(vm, "TDS_PROXIMITY_MED", 5);
    Constant_1410572A0(vm, "TDS_PROXIMITY_NEAR", 6);
    Constant_1410572A0(vm, "TDF_NONE", 0);
    Constant_1410572A0(vm, "TDF_MULTIPLE", 1);
    Constant_1410572A0(vm, "TDF_ABOVE", 2);
    Constant_1410572A0(vm, "TDF_BELOW", 4);
    Constant_1410572A0(vm, "TDF_AHEAD", 8);
    Constant_1410572A0(vm, "TDF_BEHIND", 16);
    Constant_1410572A0(vm, "TDF_FLANK", 32);
    Constant_1410572A0(vm, "TDF_SURROUND", 64);
    Constant_1410572A0(vm, "TDF_ADVANCE", 1024);
    Constant_1410572A0(vm, "TDF_WITHDRAW", 2048);
    Constant_1410572A0(vm, "TDF_CHASE", 4096);
    Constant_1410572A0(vm, "TDF_STATIC", 8192);
    Constant_1410572A0(vm, "TDZ_INVALID", 0);
}
