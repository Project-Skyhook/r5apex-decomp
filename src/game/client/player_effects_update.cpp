#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Player
{
    byte reserved[0x2240];
    byte* settings;
};

extern "C" void Begin_140864950(Player*);
extern "C" void End_140864830(Player*);
extern "C" void CPlayer_PreState_140804C10(Player*, const char*, const char*);
extern "C" void SetStringPair_14084C130(Player*, const char*, const char*);
extern "C" void CPlayer_TransitionStateA_1408647B0(Player*, const char*, const char*);
extern "C" void CPlayer_TransitionStateB_1408647F0(Player*, const char*, const char*);

extern "C" unsigned g_PrimaryEnabled_1423883C8;
extern "C" unsigned g_PrimaryStartB_142386968;
extern "C" unsigned g_PrimaryStartA_142387B40;
extern "C" unsigned g_PrimaryLoopB_1423876D8;
extern "C" unsigned g_PrimaryLoopA_142386C08;
extern "C" unsigned g_PrimaryEndB_142387450;
extern "C" unsigned g_PrimaryEndA_142386710;
extern "C" unsigned g_SecondaryEnabled_142385700;
extern "C" unsigned g_SecondaryStartB_142386560;
extern "C" unsigned g_SecondaryStartA_142386388;
extern "C" unsigned g_SecondaryLoopB_1423854D8;
extern "C" unsigned g_SecondaryLoopA_142386040;
extern "C" unsigned g_SecondaryEndB_142385598;
extern "C" unsigned g_SecondaryEndA_142385AC0;
extern "C" unsigned g_HighEnabled_142385970;
extern "C" unsigned g_HighStartB_1423864E8;
extern "C" unsigned g_HighStartA_142385568;
extern "C" unsigned g_HighLoopB_142385868;
extern "C" unsigned g_HighLoopA_142385808;
extern "C" unsigned g_LowStartB_142386010;
extern "C" unsigned g_LowStartA_142385E60;
extern "C" unsigned g_LowLoopB_142385D58;
extern "C" unsigned g_LowLoopA_1423857F0;
extern "C" unsigned g_HighEndB_1423857D8;
extern "C" unsigned g_HighEndA_1423862B0;
extern "C" unsigned g_LowEndB_142385C20;
extern "C" unsigned g_LowEndA_142385CB0;
extern "C" unsigned g_AlternateEnabled_142387A80;
extern "C" unsigned g_AlternateStartB_1423865D8;
extern "C" unsigned g_AlternateStartA_1423861F0;
extern "C" unsigned g_AlternateLoopB_142385E30;
extern "C" unsigned g_AlternateLoopA_142385E00;
extern "C" unsigned g_AlternateEndB_142385AF0;
extern "C" unsigned g_AlternateEndA_142385B50;
extern "C" unsigned g_ExtraEnabled_142387FA8;
extern "C" unsigned g_ExtraStartB_142385508;
extern "C" unsigned g_ExtraStartA_1423857C0;
extern "C" unsigned g_ExtraLoopB_1423865A8;
extern "C" unsigned g_ExtraLoopA_142385898;
extern "C" unsigned g_ExtraEndB_142386638;
extern "C" unsigned g_ExtraEndA_142385FB0;

static FORCEINLINE const char* Setting(byte* data, unsigned offset)
{
    return *reinterpret_cast<const char**>(data + offset);
}
}

// @decomp va=0x140863cc0 symbol=UpdatePlayerEffects_140863CC0 status=cleaned name=UpdatePlayerEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePlayerEffects_140863CC0(Player* self, const bool* previous, const bool* current)
{
    union { byte* data; u64 addressBits; };
    data = self->settings;
    if (data[g_PrimaryEnabled_1423883C8])
    {
        if (!previous[0])
        {
            if (current[0])
            {
                Begin_140864950(self);
                CPlayer_PreState_140804C10(self, Setting(data, g_PrimaryStartA_142387B40), Setting(data, g_PrimaryStartB_142386968));
                const char* b = Setting(data, g_PrimaryLoopB_1423876D8);
                const char* a = Setting(data, g_PrimaryLoopA_142386C08);
                CPlayer_PreState_140804C10(self, a, b);
                SetStringPair_14084C130(self, a, b);
            }
        }
        else if (!current[0])
        {
            CPlayer_TransitionStateB_1408647F0(self, Setting(data, g_PrimaryEndA_142386710), Setting(data, g_PrimaryEndB_142387450));
            End_140864830(self);
        }
    }
    if (data[g_SecondaryEnabled_142385700])
    {
        if (!previous[3])
        {
            if (current[3])
            {
                Begin_140864950(self);
                CPlayer_PreState_140804C10(self, Setting(data, g_SecondaryStartA_142386388), Setting(data, g_SecondaryStartB_142386560));
                const char* b = Setting(data, g_SecondaryLoopB_1423854D8);
                const char* a = Setting(data, g_SecondaryLoopA_142386040);
                CPlayer_PreState_140804C10(self, a, b);
                SetStringPair_14084C130(self, a, b);
            }
        }
        else if (!current[3])
        {
            CPlayer_TransitionStateB_1408647F0(self, Setting(data, g_SecondaryEndA_142385AC0), Setting(data, g_SecondaryEndB_142385598));
            End_140864830(self);
        }
    }
    if (data[g_HighEnabled_142385970])
    {
        if (current[2])
        {
            if (!previous[2])
            {
                Begin_140864950(self);
                CPlayer_PreState_140804C10(self, Setting(data, g_HighStartA_142385568), Setting(data, g_HighStartB_1423864E8));
                const char* b = Setting(data, g_HighLoopB_142385868);
                const char* a = Setting(data, g_HighLoopA_142385808);
                CPlayer_PreState_140804C10(self, a, b);
                SetStringPair_14084C130(self, a, b);
            }
        }
        else if (current[1])
        {
            if (!previous[1] || previous[2])
            {
                Begin_140864950(self);
                CPlayer_PreState_140804C10(self, Setting(data, g_LowStartA_142385E60), Setting(data, g_LowStartB_142386010));
                CPlayer_TransitionStateA_1408647B0(self, Setting(data, g_LowLoopA_1423857F0), Setting(data, g_LowLoopB_142385D58));
            }
        }
        else if (previous[2])
        {
            CPlayer_TransitionStateB_1408647F0(self, Setting(data, g_HighEndA_1423862B0), Setting(data, g_HighEndB_1423857D8));
            End_140864830(self);
        }
        else if (previous[1])
        {
            CPlayer_TransitionStateB_1408647F0(self, Setting(data, g_LowEndA_142385CB0), Setting(data, g_LowEndB_142385C20));
            End_140864830(self);
        }
    }
    if (data[g_AlternateEnabled_142387A80])
    {
        if (!previous[5])
        {
            if (current[5])
            {
                Begin_140864950(self);
                CPlayer_PreState_140804C10(self, Setting(data, g_AlternateStartA_1423861F0), Setting(data, g_AlternateStartB_1423865D8));
                const char* b = Setting(data, g_AlternateLoopB_142385E30);
                const char* a = Setting(data, g_AlternateLoopA_142385E00);
                CPlayer_PreState_140804C10(self, a, b);
                SetStringPair_14084C130(self, a, b);
            }
        }
        else if (!current[5])
        {
            CPlayer_TransitionStateB_1408647F0(self, Setting(data, g_AlternateEndA_142385B50), Setting(data, g_AlternateEndB_142385AF0));
            End_140864830(self);
        }
    }
    if (self->settings[g_ExtraEnabled_142387FA8])
    {
        if (!previous[4])
        {
            if (current[4])
            {
                Begin_140864950(self);
                CPlayer_PreState_140804C10(self, Setting(data, g_ExtraStartA_1423857C0), Setting(data, g_ExtraStartB_142385508));
                const char* b = Setting(data, g_ExtraLoopB_1423865A8);
                const char* a = Setting(data, g_ExtraLoopA_142385898);
                CPlayer_PreState_140804C10(self, a, b);
                SetStringPair_14084C130(self, a, b);
            }
        }
        else if (!current[4])
        {
            CPlayer_TransitionStateB_1408647F0(self, Setting(data, g_ExtraEndA_142385FB0), Setting(data, g_ExtraEndB_142386638));
            End_140864830(self);
        }
    }
}
