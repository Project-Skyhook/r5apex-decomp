#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

#include "tier0/thread_epoch.h"

#include "game/shared/entity_key.h"
namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    struct Methods
    {
        void* slots[3];
        void (*SetValue)(IConVar*, const char*);
    }* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x24];
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    FORCEINLINE void Init(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct ExposureSetting
{
    struct Methods
    {
        void* slots[14];
        void (*SetValue)(ExposureSetting*, const char*);
    }* methods;

    FORCEINLINE void Set(const char* value)
    {
        methods->SetValue(this, value);
    }
};
struct ExposureData
{
    const char* source;
    void* reserved;
    void* result;
};
extern "C" ExposureSetting* g_Compensation_1422D9238;
extern "C" ExposureSetting* g_Min_1422E2BA8;
extern "C" ExposureSetting* g_Max_1422E1368;
extern "C" ExposureSetting* g_Speed_1422DBCA8;
extern "C" bool g_ExposureLoaded_14D415272;
}

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void GuardHeader_14117F8E4(volatile int*);
extern "C" void GuardFooter_14117F884(volatile int*);

// @decomp va=0x140759020 symbol=ReadExposure_140759020 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* ReadExposure_140759020(ExposureData* data)
{
    static int guard;
    static ConVarRef force;
    if (guard > _Init_thread_epoch)
    {
        GuardHeader_14117F8E4(&guard);
        if (guard == -1)
        {
            force.Init("mat_autoexposure_force_value");
            GuardFooter_14117F884(&guard);
        }
    }
    char value[2048];
    char token[2048];
    if (EntityKey::GetKey(data->source, "auto_compensation", value, token))
        g_Compensation_1422D9238->Set(value);
    if (EntityKey::GetKey(data->source, "auto_force_value", value, token))
        force.object->methods->SetValue(force.object, value);
    if (EntityKey::GetKey(data->source, "auto_min", value, token))
        g_Min_1422E2BA8->Set(value);
    if (EntityKey::GetKey(data->source, "auto_max", value, token))
        g_Max_1422E1368->Set(value);
    if (EntityKey::GetKey(data->source, "auto_speed", value, token))
        g_Speed_1422DBCA8->Set(value);
    void* result = data->result;
    g_ExposureLoaded_14D415272 = true;
    return result;
}
