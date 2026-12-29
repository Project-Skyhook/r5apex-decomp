// Registers server script class descriptors for CShieldProp.
#include "game/shared/script_class_registration.h"

using namespace ScriptClasses;

extern "C" Descriptor g_Descriptor_1427BC280;
extern "C" Descriptor g_Descriptor_1427BC780;
extern "C" bool g_Initialized_16A34E280;
extern "C" u8 g_ServerContext_1423A31D8[];
extern "C" int SQ_EntityInt_140E68F50(ScriptNumeric::VM* vm);

// @decomp va=0x140dfc090 symbol=RegisterScriptClass_140DFC090 status=cleaned name=RegisterScriptClass subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterScriptClass_140DFC090()
{
    RegisterClass<true>(g_Initialized_16A34E280, g_Descriptor_1427BC780, g_Descriptor_1427BC280,
                        "CShieldProp", "Shield Prop", "GetImpactEffectColorID", "",
                        SQ_EntityInt_140E68F50, 5, g_ServerContext_1423A31D8);
}
