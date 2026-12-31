#pragma once
#include "tier0/platform.h"

struct SQVM_WSB;

extern "C" void* ClientWeapon_GetOwnerViewModel_140A39320(u8* weapon);
extern "C" void* ClientWeapon_GetViewmodelScript_140A393C0(void* weapon);
extern "C" s32 SQ_WeaponGetViewmodel_140A64C50(SQVM_WSB* vm);
