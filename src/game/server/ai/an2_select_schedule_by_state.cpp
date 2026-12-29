// Server AI select by state.
#include "tier0/platform.h"

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[0x8c8 / 8];
        bool (*CanStartSpecialSchedule)(NPC*, const float*);
        void* beforeDisable[(0xc18 - 0x8d0) / 8];
        void (*DisableBehavior)(NPC*, bool);
    }* methods;
    byte base[0x3c4 - 8];
    unsigned target;
    byte targetState[0x499 - 0x3c8];
    byte state;
    byte motionState[0x5b8 - 0x49a];
    float motion;
    byte behaviorState[0xdc0 - 0x5bc];
    bool specialBehavior;
    byte conditionState[0x5a38 - 0xdc1];
    unsigned conditions;
    byte modeState[0x5a6c - 0x5a3c];
    int mode;
    byte selectionState[0x5ad0 - 0x5a70];
    byte selectionData[0x48];
    int selectionFlags;
    byte shutdownState[0x5dfd - 0x5b1c];
    bool shuttingDown;
    byte goalState[0x65fc - 0x5dfe];
    bool goalReady;
};
struct EntityInfo
{
    void* entity;
    unsigned serial;
    byte pad[0x24];
};
}
extern "C" EntityInfo g_AI_EntityList[];
extern "C" const float g_zero_167215060[3];
extern "C" int SelectSchedule_Idle_140EDBEB0(NPC*);
extern "C" int SelectSchedule_Alert_140EDBF10(NPC*);
extern "C" void ResetMotion_140BCF0E0(NPC*, int);
extern "C" int CBaseAnimating_SelectWeightedSeq(byte*, int, void*, int);
extern "C" bool CheckSequence_140B4C790(NPC*, int, unsigned);
extern "C" void InitializeSpecialSchedule_140CD8070(NPC*, int);

static FORCEINLINE bool HasTarget(unsigned handle)
{
    if (handle == 0xffffffffu)
        return false;
    const unsigned index = static_cast<unsigned short>(handle);
    const unsigned serial = handle >> 16;
    const EntityInfo& entry = g_AI_EntityList[index];
    return entry.serial == serial && entry.entity;
}

// @decomp va=0x140edc5b0 symbol=SelectByState_140EDC5B0 status=cleaned name=SelectByState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectByState_140EDC5B0(NPC* self)
{
    if (static_cast<byte>(self->conditions >> 26) & 1)
    {
        const int mode = self->mode;
        if (mode != 7)
        {
            if (mode == 6)
            {
                if (!self->specialBehavior)
                    goto resetMotion;
            }
            else if (mode != 4)
            {
                goto resetMotion;
            }
        }
    }

    switch (self->mode)
    {
    case 1:
        return SelectSchedule_Idle_140EDBEB0(self);
    case 2:
        return SelectSchedule_Alert_140EDBF10(self);
    case 4:
        return 112;
    case 5:
        if (HasTarget(self->target))
        {
            self->goalReady = false;
            return 76;
        }
        return 75;
    case 7:
        {
            const int sequence = CBaseAnimating_SelectWeightedSeq(reinterpret_cast<byte*>(self), 147, self->selectionData, self->selectionFlags);
            if ((sequence == -1 || !CheckSequence_140B4C790(self, sequence, 64))
                && self->methods->CanStartSpecialSchedule(self, g_zero_167215060))
            {
                InitializeSpecialSchedule_140CD8070(self, 0);
                if (!self->shuttingDown)
                    self->methods->DisableBehavior(self, false);
                return 62;
            }
            if (self->state == 2)
                return 0;
            if (!self->shuttingDown)
                self->methods->DisableBehavior(self, false);
            return 61;
        }
    case 6:
        return !self->specialBehavior ? 1 : 63;
    default:
        return 77;
    }

resetMotion:
    self->motion = 1.0f;
    ResetMotion_140BCF0E0(self, 0);
    return 75;
}



