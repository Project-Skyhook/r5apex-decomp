// Script mover movement/train queries, EntFire wrappers, event dispatchers,
// and UI image/table precache helpers.
#include "tier0/platform.h"

namespace AgS2CScriptMoverAndEvents
{
struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 reserved[0x24];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

struct CHandle
{
    u32 m_Index;

    FORCEINLINE u8* Get() const;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" u8* g_pUIImage_14D4EC4B8;
extern "C" u8* g_pUITable_14D4EC398;

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void* GetEntityName_140B61E30(u8* self);
extern "C" float GetTrainDistA_140C26D60(u8* self);
extern "C" float GetTrainDistB_140C24EB0(u8* self);
extern "C" void DoEntFire_140C46310(const char* target, const char* action, const char* value, float delay, u8* activator, u8* caller, bool now);
extern "C" void DoEntFireByHandle_140C46660(u32 handle, const char* action, const char* value, float delay, u8* activator, u8* caller, bool now);
extern "C" void DispatchEntEvent_140E06BD0(u32 mask, const void* a2, s32 a3, float a4, u8* a5, s32 a6, u8* a7);

FORCEINLINE u8* CHandle::Get() const
{
    if (m_Index != 0xffffffffu)
    {
        const u32 idx = m_Index;
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16) && info->m_pEntity != nullptr)
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgS2CScriptMoverAndEvents

// @decomp va=0x140c1f2f0 symbol=ScriptMoverLightweight_IsMovingA_140C1F2F0 status=cleaned name=ScriptMoverLightweight::vfunc_310 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ScriptMoverLightweight_IsMovingA_140C1F2F0(u8* self)
{
    if (!self[0x15e0])
        return false;
    if (self[0x14d8])
        return false;
    if (self[0x15cc])
        return false;
    return static_cast<u32>(*reinterpret_cast<s32*>(self + 0x14dc) - 1) <= 4u;
}

// @decomp va=0x140c1f320 symbol=ScriptMoverLightweight_IsMovingB_140C1F320 status=cleaned name=ScriptMoverLightweight::vfunc_311 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ScriptMoverLightweight_IsMovingB_140C1F320(u8* self)
{
    if (!self[0x15e0])
        return false;
    if (self[0x14d8])
        return false;
    if (self[0x15cc])
        return false;
    return static_cast<u32>(*reinterpret_cast<s32*>(self + 0x158c) - 1) <= 3u;
}

// @decomp va=0x140c1fa20 symbol=ScriptMover_GetDataPtr_140C1FA20 status=cleaned name=sub_140c1fa20 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* ScriptMover_GetDataPtr_140C1FA20(u8* self)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    return self + 0x13d8;
}

// @decomp va=0x140c1faa0 symbol=ScriptMover_SetMode3Z_140C1FAA0 status=cleaned name=sub_140c1faa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_SetMode3Z_140C1FAA0(u8* self, float z)
{
    if (!self[0x15cc])
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    *reinterpret_cast<s32*>(self + 0x13c0) = 3;
    *reinterpret_cast<float*>(self + 0x13d0) = z;
}

// @decomp va=0x140c1fe90 symbol=ScriptMover_SetMode1_140C1FE90 status=cleaned name=sub_140c1fe90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_SetMode1_140C1FE90(u8* self, float a, float b)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    *reinterpret_cast<float*>(self + 0x1400) = a;
    *reinterpret_cast<float*>(self + 0x1404) = b;
    self[0x13f9] = 1;
}

// @decomp va=0x140c1fef0 symbol=ScriptMover_SetMode2_140C1FEF0 status=cleaned name=sub_140c1fef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_SetMode2_140C1FEF0(u8* self, float a, float b)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    *reinterpret_cast<float*>(self + 0x1400) = a;
    *reinterpret_cast<float*>(self + 0x1404) = b;
    self[0x13f9] = 2;
}

// @decomp va=0x140c1ff50 symbol=ScriptMover_ClearMode_140C1FF50 status=cleaned name=sub_140c1ff50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_ClearMode_140C1FF50(u8* self)
{
    if (!self[0x15cc])
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    self[0x13f9] = 0;
}

// @decomp va=0x140c24d90 symbol=ScriptMover_GetTrainNodeTime_140C24D90 status=cleaned name=sub_140c24d90 subsys=server_and_world
extern "C" DECOMP_NOINLINE float ScriptMover_GetTrainNodeTime_140C24D90(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x14dc) != 4)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s is not moving to a train node\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    if (!reinterpret_cast<AgS2CScriptMoverAndEvents::CHandle*>(self + 0x1530)->Get())
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s has no train node to move to anymore\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    return *reinterpret_cast<float*>(self + 0x153c);
}

// @decomp va=0x140c25080 symbol=ScriptMover_GetTrainParamA_140C25080 status=cleaned name=sub_140c25080 subsys=server_and_world
extern "C" DECOMP_NOINLINE float ScriptMover_GetTrainParamA_140C25080(u8* self)
{
    s32 state = *reinterpret_cast<s32*>(self + 0x14dc);
    if (state == 4)
        return AgS2CScriptMoverAndEvents::GetTrainDistA_140C26D60(self);
    if (state != 0)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    return *reinterpret_cast<float*>(self + 0x1548);
}

// @decomp va=0x140c250d0 symbol=ScriptMover_GetTrainParamB_140C250D0 status=cleaned name=sub_140c250d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE float ScriptMover_GetTrainParamB_140C250D0(u8* self)
{
    s32 state = *reinterpret_cast<s32*>(self + 0x14dc);
    if (state == 4)
        return AgS2CScriptMoverAndEvents::GetTrainDistB_140C24EB0(self);
    if (state != 0)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Mover %s is not stopped or moving to a train node\n", AgS2CScriptMoverAndEvents::GetEntityName_140B61E30(self));
        return 0.0f;
    }
    return *reinterpret_cast<float*>(self + 0x154c);
}

// @decomp va=0x140c45ff0 symbol=PrecacheImage_140C45FF0 status=cleaned name=sub_140c45ff0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheImage_140C45FF0(const char* name)
{
    if (!name || !*name)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Empty image name.\n");
        return;
    }
    (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CScriptMoverAndEvents::g_pUIImage_14D4EC4B8) + 0x40))(
        AgS2CScriptMoverAndEvents::g_pUIImage_14D4EC4B8, true, name, -1, 0);
}

// @decomp va=0x140c46070 symbol=PrecacheTable_140C46070 status=cleaned name=sub_140c46070 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 PrecacheTable_140C46070(const char* name)
{
    if (!name || !*name)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Empty table name.\n");
        return -1;
    }
    return (*reinterpret_cast<s32 (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398) + 0x40))(
        AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398, true, name, -1, 0);
}

// @decomp va=0x140c460c0 symbol=LookupTable_140C460C0 status=cleaned name=sub_140c460c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 LookupTable_140C460C0(const char* name)
{
    if (!name || !*name)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("Empty table name.\n");
        return -1;
    }
    return (*reinterpret_cast<s32 (**)(u8*, const char*)>(*reinterpret_cast<u8**>(AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398) + 0x48))(
        AgS2CScriptMoverAndEvents::g_pUITable_14D4EC398, name);
}

// @decomp va=0x140c465d0 symbol=DoEntFireDelayed_140C465D0 status=cleaned name=sub_140c465d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DoEntFireDelayed_140C465D0(const char* target, const char* action, const char* value, float delay, u8* activator, u8* caller)
{
    if (!action || !*action)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("DoEntFire was sent a null or empty action!");
        return;
    }
    AgS2CScriptMoverAndEvents::DoEntFire_140C46310(target, action, value, delay, activator, caller, false);
}

// @decomp va=0x140c46620 symbol=DoEntFireNow_140C46620 status=cleaned name=sub_140c46620 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DoEntFireNow_140C46620(const char* target, const char* action, const char* value, u8* activator, u8* caller)
{
    if (!action || !*action)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("DoEntFireNow was sent a null or empty action!");
        return;
    }
    AgS2CScriptMoverAndEvents::DoEntFire_140C46310(target, action, value, 0.0f, activator, caller, true);
}

// @decomp va=0x140c46c50 symbol=DoEntFireByInstanceHandleNow_140C46C50 status=cleaned name=sub_140c46c50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DoEntFireByInstanceHandleNow_140C46C50(u32 handle, const char* action, const char* value, u8* activator, u8* caller)
{
    if (!action || !*action)
    {
        AgS2CScriptMoverAndEvents::Warning_1408DDB70("DoEntFireByInstanceHandleNow was sent a null or empty action!");
        return;
    }
    AgS2CScriptMoverAndEvents::DoEntFireByHandle_140C46660(handle, action, value, 0.0f, activator, caller, true);
}

// @decomp va=0x140c46e90 symbol=DispatchEventSimple_140C46E90 status=cleaned name=sub_140c46e90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEventSimple_140C46E90(u32 a, u32 b, const void* c, float d, float e)
{
    AgS2CScriptMoverAndEvents::DispatchEntEvent_140E06BD0(a | b, c, static_cast<s32>(d), e, nullptr, 0, nullptr);
}

// @decomp va=0x140c46ed0 symbol=DispatchEventWithA5_140C46ED0 status=cleaned name=sub_140c46ed0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEventWithA5_140C46ED0(u8* a5, u32 a, u32 b, const void* c, float d, float e)
{
    AgS2CScriptMoverAndEvents::DispatchEntEvent_140E06BD0(a | b, c, static_cast<s32>(d), e, a5, 0, nullptr);
}

// @decomp va=0x140c46f10 symbol=DispatchEventWithA7_140C46F10 status=cleaned name=sub_140c46f10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEventWithA7_140C46F10(u8* a7, u32 a, u32 b, const void* c, float d, float e)
{
    AgS2CScriptMoverAndEvents::DispatchEntEvent_140E06BD0(a | b, c, static_cast<s32>(d), e, nullptr, 0, a7);
}
