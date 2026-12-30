#include "tier0/platform.h"

namespace
{
struct Property;
struct Table
{
    byte reserved[0x40];
    void (*resize)(void*, int, int);
};
struct Property
{
    byte reserved[0x38];
    Table* table;
    int field;
    int index;
    void* pad;
    void* object;
};
}

// @decomp va=0x140217f30 symbol=ArrayProperty_TypeName_140217F30 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE const char* ArrayProperty_TypeName_140217F30()
{
    return "DPT_Array";
}

// @decomp va=0x140217f40 symbol=ArrayProperty_Clear_140217F40 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ArrayProperty_Clear_140217F40(Property* prop)
{
    auto resize = prop->table->resize;
    if (resize)
        resize(prop->object, prop->index, 0);
}
