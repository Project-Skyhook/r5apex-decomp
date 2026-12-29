#include <string.h>
#include "tier0/platform.h"

namespace
{
struct PropertyDescriptor
{
    const char* name;
    byte reserved[0x20];
    void* (*GetTarget)(void*);
};
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
}

// @decomp va=0x1404cee10 symbol=StringProperty_SetData_1404CEE10 status=matched name=CStringProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void StringProperty_SetData_1404CEE10(void*, void* object, void* data, PropertyDescriptor* property)
{
    auto target = static_cast<char*>(property->GetTarget(object));
    const char* text = GetString_140474AE0(data, property->name, "");
    strcpy(target, text);
}
