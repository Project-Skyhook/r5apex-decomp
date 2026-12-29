// Server CVariantSaveDataOps save handler.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};

extern "C" Vector g_Zero_167215060;

struct Variant
{
    Vector vector;
    u8 pad[8];
    int type;

    FORCEINLINE void GetVector(Vector& dest) const
    {
        if (type == 3 || type == 15)
        {
            dest.x = vector.x;
            dest.y = vector.y;
            dest.z = vector.z;
        }
        else
        {
            dest.x = g_Zero_167215060.x;
            dest.y = g_Zero_167215060.y;
            dest.z = g_Zero_167215060.z;
        }
    }
};

struct FieldDesc
{
    u8 pad[8];
    const char* name;
};

struct FieldInfo
{
    Variant* field;
    void* owner;
    FieldDesc* desc;
};

struct Save
{
    struct Methods
    {
        void* pad[5];
        void (*WriteFields)(Save*, const char*, void*, void*, FieldDesc*, int);
        void* reserved[6];
        void (*WriteInt)(Save*, int*, int);
    }* methods;
};

extern "C" FieldDesc g_SaveBool_141727960[];
extern "C" FieldDesc g_SaveInt_141727CA0[];
extern "C" FieldDesc g_SaveFloat_141727230[];
extern "C" FieldDesc g_SaveHandle_141727B70[];
extern "C" FieldDesc g_SaveString_141727510[];
extern "C" FieldDesc g_SaveColor_141727830[];
extern "C" FieldDesc g_SaveVector_141727360[];
extern "C" FieldDesc g_SavePosition_1417276C0[];
}

// @decomp va=0x140d0f970 symbol=VariantSaveDataOps_Save_140D0F970 status=cleaned name=CVariantSaveDataOps::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void VariantSaveDataOps_Save_140D0F970(void*, const FieldInfo& info, Save* save)
{
    Variant* value = info.field;
    int type = value->type;
    save->methods->WriteInt(save, &type, 1);

    switch (value->type)
    {
    case 6:
        save->methods->WriteFields(save, info.desc->name, value, nullptr, g_SaveBool_141727960, 1);
        break;
    case 5:
        save->methods->WriteFields(save, info.desc->name, value, nullptr, g_SaveInt_141727CA0, 1);
        break;
    case 1:
        save->methods->WriteFields(save, info.desc->name, value, nullptr, g_SaveFloat_141727230, 1);
        break;
    case 13:
        save->methods->WriteFields(save, info.desc->name, value, nullptr, g_SaveHandle_141727B70, 1);
        break;
    case 2:
        save->methods->WriteFields(save, info.desc->name, value, nullptr, g_SaveString_141727510, 1);
        break;
    case 9:
        save->methods->WriteFields(save, info.desc->name, value, nullptr, g_SaveColor_141727830, 1);
        break;
    case 3:
    {
        Vector temp;
        value->GetVector(temp);
        save->methods->WriteFields(save, info.desc->name, &temp, nullptr, g_SaveVector_141727360, 1);
        break;
    }
    case 15:
    {
        Vector temp;
        value->GetVector(temp);
        save->methods->WriteFields(save, info.desc->name, &temp, nullptr, g_SavePosition_1417276C0, 1);
        break;
    }
    }
}
