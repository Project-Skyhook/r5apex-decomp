// Server CVariantSaveDataOps restore handler.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};

struct Variant
{
    union
    {
        Vector vector;
        int integer;
        void* pointer;
    };
    int handle;
    int type;

    Variant() : integer(0), handle(-1), type(0) {}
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

struct Restore
{
    struct Methods
    {
        void* pad[3];
        void (*ReadFields)(Restore*, const char*, void*, void*, FieldDesc*, int);
        void* reserved[10];
        int (*ReadInt)(Restore*);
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

// @decomp va=0x140d0fb40 symbol=VariantSaveDataOps_Restore_140D0FB40 status=cleaned name=CVariantSaveDataOps::Restore subsys=server_and_world
extern "C" DECOMP_NOINLINE void VariantSaveDataOps_Restore_140D0FB40(void*, const FieldInfo& info, Restore* restore)
{
    Variant* value = info.field;
    *value = Variant();
    value->type = restore->methods->ReadInt(restore);

    switch (value->type)
    {
    case 6:
        restore->methods->ReadFields(restore, info.desc->name, value, nullptr, g_SaveBool_141727960, 1);
        break;
    case 5:
        restore->methods->ReadFields(restore, info.desc->name, value, nullptr, g_SaveInt_141727CA0, 1);
        break;
    case 1:
        restore->methods->ReadFields(restore, info.desc->name, value, nullptr, g_SaveFloat_141727230, 1);
        break;
    case 13:
        restore->methods->ReadFields(restore, info.desc->name, value, nullptr, g_SaveHandle_141727B70, 1);
        break;
    case 2:
        restore->methods->ReadFields(restore, info.desc->name, value, nullptr, g_SaveString_141727510, 1);
        break;
    case 9:
        restore->methods->ReadFields(restore, info.desc->name, value, nullptr, g_SaveColor_141727830, 1);
        break;
    case 3:
    {
        Vector temp;
        restore->methods->ReadFields(restore, info.desc->name, &temp, nullptr, g_SaveVector_141727360, 1);
        value->vector.x = temp.x;
        value->vector.y = temp.y;
        value->vector.z = temp.z;
        _WriteBarrier();
        value->type = 3;
        break;
    }
    case 15:
    {
        Vector temp;
        restore->methods->ReadFields(restore, info.desc->name, &temp, nullptr, g_SavePosition_1417276C0, 1);
        value->vector.x = temp.x;
        value->vector.y = temp.y;
        value->vector.z = temp.z;
        _WriteBarrier();
        value->type = 15;
        break;
    }
    }
}
