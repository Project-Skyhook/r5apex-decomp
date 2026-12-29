#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD field accessors: placement helper, point push, and panel state fields.
// ---------------------------------------------------------------------------

namespace
{
template<class T>
FORCEINLINE T& Field(void* self, int offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(self) + offset);
}

template<class T>
FORCEINLINE const T& Field(const void* self, int offset)
{
    return *reinterpret_cast<const T*>(static_cast<const byte*>(self) + offset);
}
}

extern byte g_Field_1417237F0[];
extern byte g_Field_14187E458[];
extern byte g_Field_14187E638[];
extern byte g_Field_141884238[];
extern byte g_Field_142336BB0[];

// @decomp va=0x140940940 symbol=Hud_GetName_140940940 status=cleaned name=Hud_GetName_140940940 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* Hud_GetName_140940940(void*)
{
    return "Panel_PassNavigationToParent";
}

// @decomp va=0x140944780 symbol=Hud_GetName_140944780 status=cleaned name=Hud_GetName_140944780 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* Hud_GetName_140944780(void*)
{
    return "SliderControl";
}

// @decomp va=0x140951140 symbol=C_InfoPlacementHelper_Address_140951140 status=cleaned name=C_InfoPlacementHelper::vfunc_3 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* C_InfoPlacementHelper_Address_140951140(void*)
{
    return g_Field_14187E458;
}

// @decomp va=0x140951860 symbol=C_Portal_PointPush_Address_140951860 status=cleaned name=C_Portal_PointPush::vfunc_3 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* C_Portal_PointPush_Address_140951860(void*)
{
    return g_Field_14187E638;
}

// @decomp va=0x14095bf20 symbol=Hud_GetName_14095bf20 status=cleaned name=Hud_GetName_14095bf20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* Hud_GetName_14095bf20(void*)
{
    return "CNestedPanel";
}

// @decomp va=0x14095bf30 symbol=Hud_Set_14095bf30 status=cleaned name=Hud_Set_14095bf30 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_Set_14095bf30(void* self, u8 value)
{
    Field<u8>(self, 0x11d) = value;
}

// @decomp va=0x140967c00 symbol=Hud_Read_140967c00 status=cleaned name=Hud_Read_140967c00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8 Hud_Read_140967c00(const void* self)
{
    return Field<u8>(self, 0x1370);
}

// @decomp va=0x140968100 symbol=CockpitScreenRegenerator_Increment_140968100 status=cleaned name=CockpitScreenRegenerator::vfunc_5 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CockpitScreenRegenerator_Increment_140968100(void* self)
{
    ++Field<u32>(self, 8);
}

// @decomp va=0x140969ae0 symbol=C_Titan_Cockpit_Address_140969ae0 status=cleaned name=C_Titan_Cockpit::vfunc_3 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* C_Titan_Cockpit_Address_140969ae0(void*)
{
    return g_Field_141884238;
}

// @decomp va=0x140969b90 symbol=C_Titan_Cockpit_Address_140969b90 status=cleaned name=C_Titan_Cockpit::vfunc_16 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* C_Titan_Cockpit_Address_140969b90(void*)
{
    return g_Field_142336BB0;
}

// @decomp va=0x14096b240 symbol=C_Titan_Cockpit_Address_14096b240 status=cleaned name=C_Titan_Cockpit::vfunc_12 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* C_Titan_Cockpit_Address_14096b240(void*)
{
    return g_Field_1417237F0;
}

// @decomp va=0x14096bfb0 symbol=Hud_Set_14096bfb0 status=cleaned name=Hud_Set_14096bfb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_Set_14096bfb0(void* self, u8 value)
{
    Field<u8>(self, 0x1370) = value;
}

// @decomp va=0x14096c140 symbol=Hud_Set_14096c140 status=cleaned name=Hud_Set_14096c140 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_Set_14096c140(void* self, u8 value)
{
    Field<u8>(self, 0x1380) = value;
}

// @decomp va=0x140979a90 symbol=Hud_GetName_140979a90 status=cleaned name=Hud_GetName_140979a90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* Hud_GetName_140979a90(void*)
{
    return "CMouseMovementCapturePanel";
}

// @decomp va=0x140979c80 symbol=CMouseMovementCapturePanel_Set_140979c80 status=cleaned name=CMouseMovementCapturePanel::vfunc_102 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CMouseMovementCapturePanel_Set_140979c80(void* self)
{
    Field<u8>(self, 0x284) = 0;
}

// @decomp va=0x14097de60 symbol=Hud_Set_14097de60 status=cleaned name=Hud_Set_14097de60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_Set_14097de60(void* self, u32 value)
{
    Field<u32>(self, 0xa4) = value;
}

// @decomp va=0x14097deb0 symbol=Hud_Read_14097deb0 status=cleaned name=Hud_Read_14097deb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u32 Hud_Read_14097deb0(const void* self)
{
    return Field<u32>(self, 0xa4);
}

// @decomp va=0x140980c00 symbol=Hud_Set_140980c00 status=cleaned name=Hud_Set_140980c00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_Set_140980c00(void* self, u8 value)
{
    Field<u8>(self, 0xbc) = value;
}

// @decomp va=0x140981310 symbol=Hud_Read_140981310 status=cleaned name=Hud_Read_140981310 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8 Hud_Read_140981310(const void* self)
{
    return Field<u8>(self, 0xbd);
}

// @decomp va=0x1409820c0 symbol=Hud_Read_1409820c0 status=cleaned name=Hud_Read_1409820c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8 Hud_Read_1409820c0(const void* self)
{
    return Field<u8>(self, 0x137);
}

// @decomp va=0x14099f390 symbol=Hud_GetName_14099f390 status=cleaned name=Hud_GetName_14099f390 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* Hud_GetName_14099f390(void*)
{
    return "KeyboardBindingsPanel";
}

// @decomp va=0x1409a9c50 symbol=Hud_GetName_1409a9c50 status=cleaned name=Hud_GetName_1409a9c50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* Hud_GetName_1409a9c50(void*)
{
    return "VideoOptionsPanel";
}

// @decomp va=0x1409af730 symbol=VideoOptionsPanel_Read_1409af730 status=cleaned name=VideoOptionsPanel::vfunc_264 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8 VideoOptionsPanel_Read_1409af730(const void* self)
{
    return Field<u8>(self, 0x7a4);
}
