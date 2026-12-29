#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity operations: state transitions, settings access, trace filter, and activity remap.
// ---------------------------------------------------------------------------

namespace ClientEntityOps
{
struct Player
{
    u8 reserved[0x2240];
    u8* settings;
};

struct StringPool
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual s32 FindOrAddString(const char*) = 0;
};

extern u32 settingsOffset_142385DB8;
extern StringPool* strings_14D413E20;
extern int modKey_1685ACB64, modKey_16859E474, modKey_1685ACB60;
extern void PreTransition_140804C10(void*, void*, void*);
extern void PostTransition_14084C130(void*, void*, void*);
extern void PostTransition_14084C1B0(void*, void*, void*);
extern void Update_14088A9C0(void*);
extern void PostUpdate_140621D70(void*);
extern void QueryFactor_14089D7C0(void*, int, float*, float*, u8);
extern bool CheckTrace_1408ADFF0(void*, void*, void*, int, int);
extern void Init_1408B3D10(void*, void*, void*, void*);
extern void RunStep_1408AD630(void*);
extern void* GetActiveWeapon_1407D0870(u8*);
}
using namespace ClientEntityOps;

// @decomp va=0x1408647b0 symbol=ClientPlayer_TransitionState_1408647B0 status=cleaned name=ClientPlayer_TransitionState_1408647B0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientPlayer_TransitionState_1408647B0(void* self, void* pA, void* pB)
{
    PreTransition_140804C10(self, pA, pB);
    PostTransition_14084C130(self, pA, pB);
}

// @decomp va=0x1408647f0 symbol=ClientPlayer_TransitionState_1408647F0 status=cleaned name=ClientPlayer_TransitionState_1408647F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientPlayer_TransitionState_1408647F0(void* self, void* pA, void* pB)
{
    PreTransition_140804C10(self, pA, pB);
    PostTransition_14084C1B0(self, pA, pB);
}

// @decomp va=0x140867c90 symbol=ClientPlayer_GetSettingsPointer_140867C90 status=cleaned name=ClientPlayer_GetSettingsPointer subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientPlayer_GetSettingsPointer_140867C90(Player* self)
{
    return *reinterpret_cast<void**>(self->settings + settingsOffset_142385DB8);
}

// @decomp va=0x14088ac20 symbol=ClientEntity_Update_14088AC20 status=cleaned name=ClientEntity_Update subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEntity_Update_14088AC20(void* pThis)
{
    Update_14088A9C0(pThis);
    PostUpdate_140621D70(pThis);
}

// @decomp va=0x1408a0580 symbol=ClientEntity_GetScaledFactor_1408A0580 status=cleaned name=ClientEntity_GetScaledFactor_1408A0580 subsys=client_entities
extern "C" DECOMP_NOINLINE f32 ClientEntity_GetScaledFactor_1408A0580(void* self)
{
    f32 valA = 0.0f;
    f32 valB = 0.0f;
    QueryFactor_14089D7C0(self, modKey_1685ACB64, &valA, &valB, 0);
    valB = 0.0f;
    f32 tmpB = 0.0f;
    QueryFactor_14089D7C0(self, modKey_1685ACB60, &valB, &tmpB, 0);
    return (1.0f - valB) * valA;
}

// @decomp va=0x1408a0600 symbol=ClientEntity_GetScaledFactor_1408A0600 status=cleaned name=ClientEntity_GetScaledFactor_1408A0600 subsys=client_entities
extern "C" DECOMP_NOINLINE f32 ClientEntity_GetScaledFactor_1408A0600(void* self)
{
    f32 valA = 0.0f;
    f32 valB = 0.0f;
    QueryFactor_14089D7C0(self, modKey_16859E474, &valA, &valB, 0);
    valB = 0.0f;
    f32 tmpB = 0.0f;
    QueryFactor_14089D7C0(self, modKey_1685ACB60, &valB, &tmpB, 0);
    return (1.0f - valB) * valA;
}

// @decomp va=0x1408ae1a0 symbol=ClientTraceFilterSkipTwoEntities_ShouldHit status=cleaned name=C_TraceFilterSkipTwoEntities::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientTraceFilterSkipTwoEntities_ShouldHit(u8* self, void* ray, s32 mask)
{
    if (!CheckTrace_1408ADFF0(ray, *(void**)(self + 0x28), *(void**)(self + 0x18), mask, *(s32*)(self + 0x20)))
        return false;
    return CheckTrace_1408ADFF0(ray, *(void**)(self + 0x10), *(void**)(self + 0x18), mask, *(s32*)(self + 0x20));
}

// @decomp va=0x1408b27a0 symbol=Client_LookupPooledString status=cleaned name=Client_LookupPooledString subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Client_LookupPooledString(const char* str)
{
    if (!str || str[0] == '\0')
        return -1;
    return strings_14D413E20->FindOrAddString(str);
}

// @decomp va=0x1408b40b0 symbol=ClientEntity_InitWithNullContext status=cleaned name=ClientEntity_InitWithNullContext subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEntity_InitWithNullContext(void* self, void* param1, void* param2)
{
    Init_1408B3D10(self, param1, NULL, param2);
    return self;
}

// @decomp va=0x1408b7a40 symbol=ClientEntity_RunStep_1408B7A40 status=cleaned name=ClientEntity_RunStep subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientEntity_RunStep_1408B7A40(void* pActor)
{
    RunStep_1408AD630(pActor);
    return 1;
}

// @decomp va=0x14091fd40 symbol=ClientAnimState_RemapActivity_14091FD40 status=cleaned name=ClientAnimState_RemapActivity subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientAnimState_RemapActivity_14091FD40(u8* self, s32 nAct) {
    u8* pEnt = *(u8**)(self + 0x1c0);
    if (pEnt && GetActiveWeapon_1407D0870(pEnt)) {
        if (((nAct - 0x2c) & ~2) == 0) {
            nAct = 0xf0;
        }
    }
    return nAct;
}
