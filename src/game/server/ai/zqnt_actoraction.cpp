// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Actor;
struct ActionChoice
{
    uint64 callback;
    int schedule;
    int flags;
};
struct ActionRow
{
    byte beforeCount[0x18];
    int count;
    byte tail[0x28 - 0x1c];
};
struct ActionTable
{
    byte base[0x10];
    ActionRow rows[8];
};
struct ActionReservations
{
    byte base[0x100];
    struct Slot
    {
        int mode;
        float expires;
    } slots[2];
};
struct Actor
{
    struct Methods
    {
        void* beforeOpponent[0x3f8 / 8];
        Actor* (*Opponent)(Actor*);
    }* methods;
    byte beforeFlags[0x5a38 - 8];
    volatile unsigned flags;
    byte beforePreferred[0x5a6c - 0x5a3c];
    int preferred;
    int unused;
    int active;
    float lastChange;
    byte beforeReservations[0x5dd0 - 0x5a7c];
    ActionReservations* reservations;
    void* reserved;
    int reservedMode;
};
struct GlobalTime
{
    byte base[0x10];
    float current;
};
}

extern "C" GlobalTime* g_actionTime_14D4EC368;
extern "C" ActionChoice* SelectActionFromRow_140EDCF60(Actor*, ActionChoice*, const ActionRow*);
extern "C" bool CanReserveActionMode_140EDD150(Actor*, int, int);
extern "C" void ReleaseActionMode_140EDD280(Actor*);
extern "C" bool PrioritizeActorMovement_140EDC920(Actor*, Actor*);
extern "C" bool CheckMovementAdvantage_140EDCB30(Actor*, Actor*);

// @decomp va=0x140edcd10 symbol=SelectActorAction status=cleaned name=SelectActorAction subsys=ai_and_nav
extern "C" DECOMP_NOINLINE ActionChoice* SelectActorAction(Actor* actor, ActionChoice* result, const ActionTable* table)
{
    ActionChoice temporary;
    *result = *SelectActionFromRow_140EDCF60(actor, &temporary, &table->rows[0]);
    if (result->schedule != 0)
        goto done;

    {
        int mode = actor->preferred;
        if (mode == 3)
        {
            auto* opponent = actor->methods->Opponent(actor);
            const int active = actor->active;
            if (static_cast<unsigned>(active - 4) <= 2 && g_actionTime_14D4EC368->current - actor->lastChange < 3.0f)
            {
                mode = active;
            }
            else if (opponent)
            {
                if (table->rows[6].count > 0)
                {
                    bool reserved = false;
                    const int reservedMode = actor->reservedMode;
                    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(reservedMode)) == 7 && active == 6)
                    {
                        reserved = actor->lastChange + 20.0f > g_actionTime_14D4EC368->current;
                    }
                    else
                    {
                        byte allowed;
                        _addcarry_u8(0, byte(actor->flags >> 1), 0, &allowed);
                        if (!(allowed & 1) || !CanReserveActionMode_140EDD150(actor, 7, 7))
                            goto modeReady;
                        auto* reservations = actor->reservations;
                        if (reservations)
                        {
                            const auto* time = g_actionTime_14D4EC368;
                            int freeSlot = 0;
                            for (; freeSlot < 2; ++freeSlot)
                            {
                                if (time->current > reservations->slots[freeSlot].expires)
                                {
                                    reservations->slots[freeSlot].mode = 7;
                                    reservations->slots[freeSlot].expires = time->current + 20.0f;
                                    break;
                                }
                            }
                        }
                        reserved = true;
                    }
                modeReady:
                    if (reservedMode == 7 && !reserved)
                        ReleaseActionMode_140EDD280(actor);
                    else if (reserved)
                    {
                        mode = 6;
                        goto finishMode;
                    }
                }
                if (table->rows[5].count > 0 && PrioritizeActorMovement_140EDC920(actor, opponent))
                    mode = 5;
                else if (table->rows[4].count > 0 && CheckMovementAdvantage_140EDCB30(actor, opponent))
                    mode = 4;
            finishMode:;
            }
        }
        if (actor->active != mode)
        {
            actor->lastChange = g_actionTime_14D4EC368->current;
            actor->active = mode;
        }
        *result = *SelectActionFromRow_140EDCF60(actor, &temporary, &table->rows[mode]);
        if (result->schedule == 0)
        {
            result->schedule = 77;
            result->callback = 0;
        }
    }
done:
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(result), &address);
    return reinterpret_cast<ActionChoice*>(address);
}
