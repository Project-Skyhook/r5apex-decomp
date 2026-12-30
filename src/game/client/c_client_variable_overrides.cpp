#include "tier0/platform.h"

namespace
{
struct Variable;
struct Value
{
    struct Methods
    {
        void* reserved[3];
        void (*SetString)(Value*, const char*);
    }* methods;
};
struct Variable
{
    struct Methods
    {
        void* reserved[15];
        void (*SetFloat)(Variable*, float);
        void (*SetInt)(Variable*, int);
    }* methods;
    byte reserved[0x38];
    Value value;
    void* pad;
    const char* defaultValue;
    byte gap[0x14];
    int current;

    void Reset() { value.methods->SetString(&value, defaultValue); }
};
struct Engine
{
    struct Methods
    {
        void* reserved[0x6b8 / 8];
        void (*Notify)(Engine*, int);
    }* methods;
};
extern "C" bool g_Enabled_141720779;
extern "C" bool g_Active_14D41277F;
extern "C" Variable* g_Lock_1418845D8;
extern "C" Variable* g_First_141884538;
extern "C" Variable* g_Second_1418843F8;
extern "C" Variable* g_Interval_141884498;
extern "C" Engine* g_Engine_14D415040;
}

// @decomp va=0x140772d20 symbol=ApplyClientSettings_140772D20 status=cleaned name=ApplyClientSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyClientSettings_140772D20(bool enable)
{
    g_Enabled_141720779 = enable;
    if (enable)
    {
        if (!g_Lock_1418845D8->current)
        {
            g_First_141884538->methods->SetInt(g_First_141884538, 30000);
            g_Second_1418843F8->methods->SetInt(g_Second_1418843F8, 33000);
            g_Interval_141884498->methods->SetFloat(g_Interval_141884498, 0.8f);
        }
    }
    else
    {
        g_First_141884538->Reset();
        g_Second_1418843F8->Reset();
        g_Interval_141884498->Reset();
    }
    g_Active_14D41277F = enable;
    g_Engine_14D415040->methods->Notify(g_Engine_14D415040, 0);
}
