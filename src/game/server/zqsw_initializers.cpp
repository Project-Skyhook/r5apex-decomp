// Server: small entity/subsystem initialization helpers.
#include "tier0/platform.h"

namespace ServerInit
{
#pragma pack(push, 4)
extern const void* g_vtable_1415653B0[];
struct Object_140DB7CD0
{
    const void** vtable;
    u64 field_8;
    u64 field_10;
    u64 field_18;
    u32 field_20;
    u64 field_24;
    u64 field_2c;
    u64 field_34;
    u64 field_3c;
    u64 field_44;
    u64 field_4c;
    u64 field_54;
};
extern const void* g_vtable_141547B70[];
struct Object_140DB7BF0
{
    const void** vtable;
    u32 field_8;
    u64 field_c;
    byte pad_14[8];
    u64 field_1c;
    u64 field_24;
    u64 field_2c;
    u64 field_34;
    u64 field_3c;
    u64 field_44;
    u64 field_4c;
    u64 field_54;
    u32 field_5c;
};
extern const void* g_vtable_14153CE50[];
struct Object_140DB7C30
{
    const void** vtable;
    u32 field_8;
    u64 field_c;
    byte pad_14[60];
    u64 field_50;
    u64 field_58;
    u32 field_60;
    u64 field_64;
    byte pad_6c[4];
    u64 field_70;
    u32 field_78;
};
extern const void* g_vtable_141540168[];
struct Object_140DB7D70
{
    const void** vtable;
    u32 field_8;
    u32 field_c;
    u64 field_10;
    u64 field_18;
    u32 field_20;
};
#pragma pack(pop)
}
using namespace ServerInit;

// @decomp va=0x140db7cd0 symbol=Init_140DB7CD0 status=cleaned name=Init_DB7CD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Object_140DB7CD0* Init_140DB7CD0(Object_140DB7CD0* self)
{
    self->vtable = g_vtable_1415653B0;
    self->field_8 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_24 = 0;
    self->field_20 = 0;
    self->field_2c = 0;
    self->field_34 = 0;
    self->field_3c = 0;
    self->field_44 = 0;
    self->field_4c = 0;
    self->field_54 = 0;
    return self;
}

// @decomp va=0x140db7bf0 symbol=Init_140DB7BF0 status=cleaned name=Init_DB7BF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Object_140DB7BF0* Init_140DB7BF0(Object_140DB7BF0* self)
{
    self->vtable = g_vtable_141547B70;
    self->field_c = 0;
    self->field_8 = 0;
    self->field_1c = 0;
    self->field_24 = 0;
    self->field_2c = 0;
    self->field_34 = 0;
    self->field_3c = 0;
    self->field_44 = 0;
    self->field_4c = 0;
    self->field_54 = 0;
    self->field_5c = 0;
    return self;
}

// @decomp va=0x140db7c30 symbol=Init_140DB7C30 status=cleaned name=Init_DB7C30 subsys=server_and_world
extern "C" DECOMP_NOINLINE volatile Object_140DB7C30* Init_140DB7C30(volatile Object_140DB7C30* self)
{
    self->vtable = g_vtable_14153CE50;
    self->field_c = 0;
    self->field_8 = 0;
    self->field_50 = 0;
    self->field_58 = 0;
    self->field_60 = 0;
    self->field_64 = -1;
    self->field_70 = 0;
    self->field_78 = 0;
    return self;
}

// @decomp va=0x140db7d70 symbol=Init_140DB7D70 status=cleaned name=Init_DB7D70 subsys=server_and_world
extern "C" DECOMP_NOINLINE volatile Object_140DB7D70* Init_140DB7D70(volatile Object_140DB7D70* self)
{
    self->vtable = g_vtable_141540168;
    self->field_8 = -1;
    self->field_10 = 0;
    self->field_c = 0;
    self->field_18 = 0;
    self->field_20 = 0;
    return self;
}

